/*
    JAWBRQR — LEX EDITION
    Fichier : JawbrqrDSP.h
    Rôle    : moteur de synthèse complet, pur C++17, sans dépendance JUCE.
              Aucune allocation mémoire dans le chemin audio.
*/

#pragma once

#include <cmath>
#include <cstring>
#include <algorithm>
#include <cstdint>
#include "JawbrqrParams.h"

namespace jw
{

constexpr int   kMaxVoices   = 16;
constexpr int   kMaxUnison   = 8;
constexpr int   kNumSteps    = 64;
constexpr int   kNumPatterns = 4;
constexpr float kPi          = 3.14159265358979323846f;
constexpr float kTwoPi       = 6.28318530717958647692f;

//------------------------------------------------------------------
// Utilitaires
//------------------------------------------------------------------
inline float clampf (float v, float lo, float hi) noexcept { return v < lo ? lo : (v > hi ? hi : v); }
inline float lerpf  (float a, float b, float t) noexcept { return a + (b - a) * t; }
inline float dbToGain (float db) noexcept { return std::pow (10.0f, db * 0.05f); }
inline float noteToHz (float note) noexcept { return 440.0f * std::pow (2.0f, (note - 69.0f) / 12.0f); }

inline float fastTanh (float x) noexcept
{
    // Approximation rationnelle, précise à ~0.1 % sur [-3, 3]
    const float x2 = x * x;
    if (x2 > 25.0f) return x > 0.0f ? 1.0f : -1.0f;
    return x * (27.0f + x2) / (27.0f + 9.0f * x2);
}

// Bruit blanc rapide (xorshift) sans allocation
struct Rng
{
    uint32_t s = 0x8f3ac21u;
    explicit Rng (uint32_t seed = 0x8f3ac21u) : s (seed ? seed : 0x8f3ac21u) {}
    inline uint32_t next() noexcept { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    inline float uni() noexcept { return (float) (next() >> 8) * (1.0f / 16777216.0f); }        // [0,1)
    inline float bi()  noexcept { return uni() * 2.0f - 1.0f; }                                   // [-1,1)
};

//------------------------------------------------------------------
// Oscillateur PolyBLEP (anti-aliasing sur les formes discontinues)
//------------------------------------------------------------------
enum OscWave { W_SAW = 0, W_PULSE, W_TRI, W_SINE, W_NOISE };

// Types de filtre (index du paramètre FLTA_TYPE / FLTB_TYPE)
enum FiltType { F_LP24 = 0, F_LP12, F_BP12, F_HP12, F_NOTCH, F_PEAK };

struct PolyBlepOsc
{
    double phase = 0.0;
    double inc   = 0.0;
    float  lastPw = 0.5f;

    inline void reset (double p = 0.0) noexcept { phase = p - std::floor(p); triState=0; }

    inline void setFreq (double hz, double sr) noexcept
    {
        if (sr <= 0.0) sr = 44100.0;
        const double nyq = sr * 0.47;
        if (hz < 0.0) hz = 0.0;
        if (hz > nyq) hz = nyq;
        inc = hz / sr;
    }

    static inline float blep (double t, double dt) noexcept
    {
        if (dt <= 0.0) return 0.0f;
        if (t < dt)             { const double x = t / dt;        return (float) (x + x - x * x - 1.0); }
        if (t > 1.0 - dt)       { const double x = (t - 1.0) / dt; return (float) (x * x + x + x + 1.0); }
        return 0.0f;
    }

    inline float saw() noexcept
    {
        const float s = (float) (2.0 * phase - 1.0);
        const float b = blep (phase, inc);
        phase += inc; if (phase >= 1.0) phase -= 1.0;
        return s - b;
    }

    inline float pulse (float pw) noexcept
    {
        pw = clampf (pw, 0.03f, 0.97f);
        const double p2 = (double) pw;
        float s = phase < p2 ? 1.0f : -1.0f;
        s += blep (phase, inc);
        double t2 = phase - p2; if (t2 < 0.0) t2 += 1.0;
        s -= blep (t2, inc);
        phase += inc; if (phase >= 1.0) phase -= 1.0;
        lastPw = pw;
        return s * 0.85f;
    }

    float triState = 0.0f;

    inline float tri() noexcept
    {
        // triangle par intégration d'un carré PolyBLEP, puis asservissement DC
        const float sq = pulse (0.5f);
        triState += 4.0f * (float) inc * sq;
        triState *= 0.99995f;
        // recalage lent pour éviter toute dérive
        static const float leash = 1.0f;
        if (triState >  leash) triState =  leash;
        if (triState < -leash) triState = -leash;
        return triState * 0.8f;
    }

    inline float sine() noexcept
    {
        const float v = (float) std::sin (phase * (double) kTwoPi);
        phase += inc; if (phase >= 1.0) phase -= 1.0;
        return v;
    }
};

//------------------------------------------------------------------
// Filtre à variable d'état (TPT / ZDF) : 12 dB, cascadable en 24 dB
//------------------------------------------------------------------
struct SVF
{
    float ic1 = 0.0f, ic2 = 0.0f;
    float g = 0.0f, k = 1.0f, a1 = 0.0f, a2 = 0.0f, a3 = 0.0f;
    float lastCut = -1.0f, lastRes = -1.0f, lastSr = -1.0f;

    inline void reset() noexcept { ic1 = ic2 = 0.0f; }

    inline void set (float cutoffHz, float resonance, float sr) noexcept
    {
        // cache : évite un tan() par échantillon quand les réglages sont stables
        if (std::fabs (cutoffHz - lastCut) < 0.05f && std::fabs (resonance - lastRes) < 0.0005f
            && std::fabs (sr - lastSr) < 0.5f)
            return;
        lastCut = cutoffHz; lastRes = resonance; lastSr = sr;
        cutoffHz = clampf (cutoffHz, 15.0f, sr * 0.47f);
        const float wd = kTwoPi * cutoffHz;
        const float T  = 1.0f / sr;
        const float wa = (2.0f / T) * std::tan (wd * T * 0.5f);
        g  = wa * T * 0.5f;
        k  = 2.0f - 1.96f * clampf (resonance, 0.0f, 1.0f);
        if (k < 0.06f) k = 0.06f;
        a1 = 1.0f / (1.0f + g * (g + k));
        a2 = g * a1;
        a3 = g * a2;
    }

    // type : 0 LP, 1 BP, 2 HP, 3 NOTCH, 4 PEAK
    inline float process (float v0, int type) noexcept
    {
        const float v3 = v0 - ic2;
        const float v1 = a1 * ic1 + a2 * v3;
        const float v2 = ic2 + a2 * ic1 + a3 * v3;
        ic1 = 2.0f * v1 - ic1;
        ic2 = 2.0f * v2 - ic2;
        switch (type)
        {
            case 1:  return v1;                                   // band
            case 2:  return v0 - k * v1 - v2;                     // high
            case 3:  return v0 - k * v1;                          // notch
            case 4:  return v0 - k * v1 - 2.0f * v2;              // peak-ish
            default: return v2;                                   // low
        }
    }
};

//------------------------------------------------------------------
// Enveloppe ADSR (segments exponentiels)
//------------------------------------------------------------------
enum EnvStage { E_IDLE = 0, E_ATT, E_DEC, E_SUS, E_REL };

struct Adsr
{
    float a = 0.005f, d = 0.3f, s = 0.8f, r = 0.2f;
    float level = 0.0f, target = 0.0f, coef = 0.0f;
    int   stage = E_IDLE;
    float sr = 44100.0f;

    inline void setSampleRate (float s2) noexcept { sr = s2; }

    static inline float coefFor (float timeSec, float sr2, float overshoot) noexcept
    {
        if (timeSec <= 0.0002f) return 1.0f;
        return 1.0f - std::exp (-overshoot / (timeSec * sr2));
    }

    inline void noteOn() noexcept
    {
        stage = E_ATT;
        coef  = coefFor (a, sr, 4.0f);
        target = 1.0f;
    }

    inline void noteOff() noexcept
    {
        if (stage != E_IDLE)
        {
            stage = E_REL;
            coef  = coefFor (r, sr, 5.0f);
            target = 0.0f;
        }
    }

    inline void hardReset() noexcept { stage = E_IDLE; level = 0.0f; target = 0.0f; }

    inline bool isActive() const noexcept { return stage != E_IDLE; }

    inline float tick() noexcept
    {
        switch (stage)
        {
            case E_ATT:
                level += (1.0f - level) * coef;
                if (level >= 0.999f) { level = 1.0f; stage = E_DEC; coef = coefFor (d, sr, 3.0f); }
                break;
            case E_DEC:
                level += (s - level) * coef;
                if (level - s < 0.0005f) { level = s; stage = E_SUS; }
                break;
            case E_SUS:
                level = s;
                break;
            case E_REL:
                level += (0.0f - level) * coef;
                if (level < 0.00008f) { level = 0.0f; stage = E_IDLE; }
                break;
            default:
                level = 0.0f;
                break;
        }
        return level;
    }
};

//------------------------------------------------------------------
// LFO
//------------------------------------------------------------------
enum LfoShape { L_SINE = 0, L_TRI, L_SAW, L_SQR, L_SH, L_RAND };

struct Lfo
{
    double phase = 0.0;
    float  rateHz = 1.0f;
    int    shape = L_SINE;
    float  value = 0.0f;
    float  sr = 44100.0f;
    float  shValue = 0.0f, randTarget = 0.0f;
    float  incScale = 1.0f;   // nombre d'échantillons par appel (tick par bloc)
    Rng    rng { 0x1234567u };

    inline void setSampleRate (float s2) noexcept { sr = s2; }
    inline void reset (float p = 0.0f) noexcept { phase = p; shValue = 0.0f; randTarget = 0.0f; }

    inline float tick (float rate, int shp) noexcept
    {
        rate = clampf (rate, 0.001f, 60.0f);
        const double inc = (double) rate * (double) incScale / (double) sr;

        switch (shp)
        {
            case L_TRI:
                // triangle -1..+1 (l'ancienne formule donnait -3..+1)
                value = (phase < 0.5) ? (float) (-1.0 + 4.0 * phase)
                                      : (float) (3.0 - 4.0 * phase);
                break;
            case L_SAW:
                value = (float) (2.0 * phase - 1.0);
                break;
            case L_SQR:
                value = phase < 0.5 ? 1.0f : -1.0f;
                break;
            case L_SH:
                if (phase + inc >= 1.0) shValue = rng.bi();
                value = shValue;
                break;
            case L_RAND:
                if (phase + inc >= 1.0) randTarget = rng.bi();
                value += (randTarget - value) * 0.02f;
                break;
            default:
                value = (float) std::sin (phase * (double) kTwoPi);
                break;
        }

        phase += inc;
        if (phase >= 1.0) { phase -= 1.0; if (shp == L_SH) shValue = rng.bi(); }
        return value;
    }
};

//------------------------------------------------------------------
// Séquences : un pas
//------------------------------------------------------------------
struct Step
{
    bool  on     = false;
    float note   = 0.0f;   // demi-tons relatifs
    float vel    = 0.8f;
    float gate   = 0.6f;
    bool  accent = false;
    bool  slide  = false;
    int   ratchet = 1;     // 1..4
};

struct Pattern
{
    Step steps[kNumSteps];
    int  length = 16;
};

//------------------------------------------------------------------
// Paramètres du moteur (tableau plat, rempli par la couche JUCE)
//------------------------------------------------------------------
struct Params
{
    float v[P_COUNT];

    Params() { reset(); }

    void reset() noexcept
    {
        const ParamInfo* t = paramTable();
        for (int i = 0; i < P_COUNT; ++i) v[i] = t[i].defaultValue;
    }

    inline float operator[] (int i) const noexcept { return v[i]; }
    inline float& operator[] (int i) noexcept { return v[i]; }

    inline int   i (int idx) const noexcept { return (int) std::lround (v[idx]); }
    inline float f (int idx) const noexcept { return v[idx]; }
};

//------------------------------------------------------------------
// Traitements non linéaires suréchantillonnés (2x / 4x)
//------------------------------------------------------------------
struct Up2
{
    float b0 = 0.0f, b1 = 0.0f;
    inline void reset() noexcept { b0 = b1 = 0.0f; }
    inline void up (float x, float& a, float& b) noexcept
    {
        // interpolation linéaire + filtrage demi-bande simplifié
        a = 0.5f * (b1 + x);
        b = x;
        b1 = x;
        b0 = a;
    }
    inline float down (float a, float b) noexcept { return 0.5f * (a + b); }
};

//------------------------------------------------------------------
// JAWBREAKER — moteur signature de destruction harmonique
// Enchaînement : pré-accentuation -> repliement ("mâchoire") ->
//                feedback -> formant -> repli -> compensation
//------------------------------------------------------------------
struct Jawbreaker
{
    float sr = 44100.0f;
    float hp = 0.0f, hpPrev = 0.0f, hpCoef = 0.98f;
    float fb1 = 0.0f, fb2 = 0.0f;
    SVF   formant;
    SVF   toneLp;
    float dcX = 0.0f, dcY = 0.0f;
    float env = 0.0f;

    inline void setSampleRate (float s2) noexcept
    {
        sr = s2;
        formant.set (800.0f, 0.6f, sr);
        toneLp.set (6000.0f, 0.2f, sr);
    }

    inline void reset() noexcept
    {
        hp = hpPrev = fb1 = fb2 = dcX = dcY = env = 0.0f;
        formant.reset(); toneLp.reset();
    }

    // amount 0..1, fold 0..1, tone 0..1, feedback 0..1, mix 0..1, oversample 1/2/4
    inline float process (float x, float amount, float fold, float tone, float fbAmt, int os) noexcept
    {
        if (amount < 0.0005f) return x;

        float drive = 1.0f + amount * amount * 26.0f;
        float y = x;

        // pré-accentuation (le grave est préservé, le médium est poussé)
        hp = hpCoef * (hp + y - hpPrev);
        hpPrev = y;
        y = y * (0.65f + 0.7f * amount) + hp * (0.45f * amount);

        // feedback interne (comble les creux du repliement)
        y += fbAmt * 0.7f * fastTanh (fb1 * 2.0f);
        fb1 = y * 0.85f + fb2 * 0.15f;
        fb2 = y;

        const int passes = (os >= 4 ? 2 : (os >= 2 ? 1 : 0));

        for (int p = 0; p <= passes; ++p)
        {
            // repliement asymétrique : la "mâchoire" mord le signal
            const float k = 1.0f + fold * 7.0f;
            float s = y * drive * 0.22f;
            s = s * k;
            if (s > 1.0f || s < -1.0f)
                s = 1.0f - std::abs (std::fmod (std::fmod(s + 1.0f, 4.0f) + 4.0f, 4.0f) - 2.0f);              // repli
            s = fastTanh (s * (1.6f + 2.4f * amount));
            s -= 0.12f * amount * fastTanh (s * 4.0f);                     // asymétrie
            y = s;
        }

        // formant mobile : donne la voix "mâchoire" au timbre
        formant.set (300.0f + tone * 2200.0f, 0.55f + 0.35f * fold, sr);
        y = 0.45f * y + 0.75f * formant.process (y, 1);

        // repli doux final et compensation de niveau
        toneLp.set (600.0f + tone * 14000.0f, 0.15f, sr);
        y = toneLp.process (y, 0);

        env += 0.02f * (std::fabs (y) - env);
        const float comp = 1.0f / (1.0f + amount * 3.4f * std::min (1.0f, env * 1.8f));

        // suppression de la composante continue
        dcY = y - dcX + 0.9985f * dcY;
        dcX = y;

        y = fastTanh (dcY * comp * 1.6f);

        const float mix = amount;
        return lerpf (x, lerpf (x, y, mix), mix * 0.98f + 0.02f * mix);
    }
};

} // namespace jw

