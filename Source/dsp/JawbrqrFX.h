/*
    JAWBRQR — LEX EDITION
    Fichier : JawbrqrFX.h
    Rôle    : les neuf effets de la section FX, SUB PROTECT et SIDECHAIN.
              Tous les buffers sont alloués hors du thread audio.
*/

#pragma once

#include "JawbrqrDSP.h"
#include <vector>

namespace jw
{

//------------------------------------------------------------------
// DISTORTION — saturation multi-courbes avec oversampling ciblé
//------------------------------------------------------------------
struct DistortionFx
{
    float sr = 44100.0f;
    SVF tone, toneR;
    float dcX = 0.0f, dcY = 0.0f, dcXR = 0.0f, dcYR = 0.0f;

    void prepare (float sampleRate)
    {
        sr = sampleRate;
        tone.set (8000.0f, 0.2f, sr);
        toneR.set (8000.0f,0.2f,sr);
        tone.reset(); toneR.reset();
        dcX = dcY = dcXR = dcYR = 0.0f;
    }

    inline float shape (float x, float drive, int curve) noexcept
    {
        const float g = 1.0f + drive * 12.0f;
        float s = x * g;
        switch (curve)
        {
            case 1:  s = clampf (s, -1.0f, 1.0f) - 0.15f * s * s;         break; // clip dur asymétrique
            case 2:  s = (s >= 0.0f) ? (1.0f - std::exp (-s)) : (-1.0f + std::exp (s)); break; // exponentiel
            case 3:  s = std::fmod (s + 1.0f, 2.0f) - 1.0f;              break; // repli
            default: s = fastTanh (s);                                   break; // doux
        }
        return s / (1.0f + drive * 2.5f);
    }

    inline void process (float& l, float& r, float drive, float toneHz, float mix, int curve, int oversample)
    {
        const float inL = l, inR = r;
        float oL = shape (l, drive, curve);
        float oR = shape (r, drive, curve);
        if (oversample >= 2) { oL = 0.5f * (oL + shape (oL, drive * 0.5f, curve)); oR = 0.5f * (oR + shape (oR, drive * 0.5f, curve)); }

        tone.set (400.0f + toneHz * 15000.0f, 0.2f, sr);
        toneR.set (400.0f + toneHz * 15000.0f, 0.2f, sr);
        oL = fastTanh (tone.process (oL, 0) * 1.3f);
        oR = fastTanh (toneR.process (oR, 0) * 1.3f);

        dcY = oL - dcX + 0.999f * dcY; dcX = oL;
        dcYR = oR - dcXR + 0.999f * dcYR; dcXR = oR;

        l = lerpf (inL, dcY, mix);
        r = lerpf (inR, dcYR, mix);
    }
};

//------------------------------------------------------------------
// BITCRUSHER
//------------------------------------------------------------------
struct BitcrusherFx
{
    float holdL = 0.0f, holdR = 0.0f;
    float phase = 0.0f;

    inline void process (float& l, float& r, float bits, float downsample, float mix, float sr)
    {
        const float levels = std::pow (2.0f, clampf (bits, 1.0f, 16.0f)) - 1.0f;
        const float step = 1.0f / std::max (1.0f, levels);
        phase += 1.0f / std::max (1.0f, downsample);
        if (phase >= 1.0f)
        {
            phase -= 1.0f;
            holdL = std::round (clampf (l, -1.0f, 1.0f) / step) * step;
            holdR = std::round (clampf (r, -1.0f, 1.0f) / step) * step;
        }
        (void) sr;
        l = lerpf (l, holdL, mix);
        r = lerpf (r, holdR, mix);
    }

    void reset() { holdL = holdR = 0.0f; phase = 0.0f; }
};

//------------------------------------------------------------------
// CHORUS (delay modulé stéréo)
//------------------------------------------------------------------
struct ChorusFx
{
    std::vector<float> bufL, bufR;
    int   size = 0, writePos = 0;
    float phase = 0.0f, sr = 44100.0f;

    void prepare (float sampleRate)
    {
        sr = sampleRate;
        size = (int) (sampleRate * 0.06f) + 4;
        bufL.assign ((size_t) size, 0.0f);
        bufR.assign ((size_t) size, 0.0f);
        writePos = 0; phase = 0.0f;
    }

    inline float read (const std::vector<float>& b, float delaySamples) noexcept
    {
        float rp = (float) writePos - delaySamples;
        while (rp < 0.0f) rp += (float) size;
        const int i0 = (int) rp;
        const float frac = rp - (float) i0;
        const int i1 = (i0 + 1) % size;
        return b[(size_t) i0] * (1.0f - frac) + b[(size_t) i1] * frac;
    }

    inline void process (float& l, float& r, float rate, float depth, float mix)
    {
        if (size <= 0) return;
        const float mod = (float) std::sin (phase * kTwoPi);
        const float mod2 = (float) std::sin ((phase + 0.25f) * kTwoPi);
        const float base = sr * 0.012f;
        const float dL = base + mod * depth * sr * 0.008f;
        const float dR = base + mod2 * depth * sr * 0.008f;

        const float outL = read (bufL, dL);
        const float outR = read (bufR, dR);

        bufL[(size_t) writePos] = l + outL * 0.12f;
        bufR[(size_t) writePos] = r + outR * 0.12f;
        writePos = (writePos + 1) % size;

        phase += rate / sr;
        if (phase >= 1.0f) phase -= 1.0f;

        l = lerpf (l, (l + outL) * 0.7f, mix);
        r = lerpf (r, (r + outR) * 0.7f, mix);
    }
};

//------------------------------------------------------------------
// PHASER (4 étages d'allpass)
//------------------------------------------------------------------
struct PhaserFx
{
    float z[4][2] {};
    float phase = 0.0f, sr = 44100.0f, fbL = 0.0f, fbR = 0.0f;

    void prepare (float sampleRate) { sr = sampleRate; std::memset (z, 0, sizeof (z)); fbL = fbR = 0.0f; phase = 0.0f; }

    inline float allpass (float x, float& zz, float a) noexcept
    {
        const float y = -a * x + zz;
        zz = x + a * y;
        return y;
    }

    inline void process (float& l, float& r, float rate, float depth, float fb, float mix)
    {
        const float lfo = 0.5f + 0.5f * (float) std::sin (phase * kTwoPi);
        const float fc  = 120.0f + (200.0f + depth * 5200.0f) * lfo;
        const float w   = (float) std::tan (kPi * clampf (fc, 20.0f, sr * 0.45f) / sr);
        const float a   = (w - 1.0f) / (w + 1.0f);

        float xl = l + fbL * fb * 0.6f;
        float xr = r + fbR * fb * 0.6f;
        for (int i = 0; i < 4; ++i)
        {
            xl = allpass (xl, z[i][0], a);
            xr = allpass (xr, z[i][1], a);
        }
        fbL = fastTanh (xl); fbR = fastTanh (xr);

        phase += rate / sr;
        if (phase >= 1.0f) phase -= 1.0f;

        l = lerpf (l, (l + xl) * 0.6f, mix);
        r = lerpf (r, (r + xr) * 0.6f, mix);
    }
};

//------------------------------------------------------------------
// EQUALIZER 3 bandes
//------------------------------------------------------------------
struct EqFx
{
    float sr = 44100.0f;
    SVF lowShelf, mid, highShelf, lowRFilter, midRFilter, highRFilter;

    void prepare (float sampleRate)
    {
        sr = sampleRate;
        lowShelf.set (110.0f, 0.4f, sr);
        mid.set (650.0f, 0.6f, sr);
        highShelf.set (3500.0f, 0.4f, sr);
        lowShelf.reset(); mid.reset(); highShelf.reset();
        lowRFilter=lowShelf; midRFilter=mid; highRFilter=highShelf;
    }

    inline void process (float& l, float& r, float lowGainDb, float midGainDb, float midFreq, float highGainDb)
    {
        const float gl = dbToGain (lowGainDb);
        const float gm = dbToGain (midGainDb);
        const float gh = dbToGain (highGainDb);

        mid.set (clampf (midFreq, 60.0f, 9000.0f), 0.7f, sr);
        midRFilter.set (clampf (midFreq,60.0f,9000.0f),0.7f,sr);

        const float lowL = lowShelf.process (l, 0);
        const float lowR = lowRFilter.process (r, 0);
        const float midL = mid.process (l, 1);
        const float midR = midRFilter.process (r, 1);
        const float highL = highShelf.process (l, 2);
        const float highR = highRFilter.process (r, 2);

        l += lowL*(gl-1.0f)+midL*(gm-1.0f)+highL*(gh-1.0f);
        r += lowR*(gl-1.0f)+midR*(gm-1.0f)+highR*(gh-1.0f);
    }
};

//------------------------------------------------------------------
// COMPRESSOR (RMS/peak, stéréo lié)
//------------------------------------------------------------------
struct CompressorFx
{
    float env = 0.0f, sr = 44100.0f, reductionDb = 0.0f;

    void prepare (float sampleRate) { sr = sampleRate; env = 0.0f; reductionDb = 0.0f; }

    inline void process (float& l, float& r, float threshDb, float ratio, float attMs, float relMs, float makeupDb)
    {
        const float aAtt = std::exp (-1.0f / (0.001f * clampf (attMs, 0.05f, 500.0f) * sr));
        const float aRel = std::exp (-1.0f / (0.001f * clampf (relMs, 1.0f, 4000.0f) * sr));
        const float level = std::max (std::fabs (l), std::fabs (r));
        env = (level > env) ? aAtt * env + (1.0f - aAtt) * level
                            : aRel * env + (1.0f - aRel) * level;

        const float lvlDb = 20.0f * std::log10 (std::max (env, 1.0e-6f));
        float over = lvlDb - threshDb;
        if (over < 0.0f) over = 0.0f;
        const float targetRed = over * (1.0f - 1.0f / clampf (ratio, 1.0f, 40.0f));
        reductionDb += (targetRed - reductionDb) * 0.25f;

        const float g = dbToGain (-reductionDb + makeupDb);
        l *= g; r *= g;
    }
};

//------------------------------------------------------------------
// DELAY stéréo synchronisable, ping-pong
//------------------------------------------------------------------
struct DelayFx
{
    std::vector<float> bufL, bufR;
    int   size = 0, writePos = 0;
    float sr = 44100.0f, smoothedDelay = 0.0f;
    SVF   toneL, toneR;

    void prepare (float sampleRate)
    {
        sr = sampleRate;
        size = (int) (sampleRate * 2.5f) + 8;
        bufL.assign ((size_t) size, 0.0f);
        bufR.assign ((size_t) size, 0.0f);
        writePos = 0; smoothedDelay = 0.0f;
        toneL.set (6000.0f, 0.2f, sr);
        toneR.set (6000.0f, 0.2f, sr);
    }

    inline float read (const std::vector<float>& b, float d) noexcept
    {
        float rp = (float) writePos - d;
        while (rp < 0.0f) rp += (float) size;
        const int i0 = (int) rp;
        const float frac = rp - (float) i0;
        const int i1 = (i0 + 1) % size;
        return b[(size_t) i0] * (1.0f - frac) + b[(size_t) i1] * frac;
    }

    inline void process (float& l, float& r, float timeSec, float fb, float mix, float toneHz, bool pingpong)
    {
        if (size <= 0) return;
        const float target = clampf (timeSec, 0.005f, 2.4f) * sr;
        smoothedDelay += (target - smoothedDelay) * 0.0008f;
        if (smoothedDelay < 1.0f) smoothedDelay = 1.0f;

        float dl = read (bufL, smoothedDelay);
        float dr = read (bufR, smoothedDelay);
        dl = toneL.process (dl, 0);
        dr = toneR.process (dr, 0);

        if (pingpong)
        {
            bufL[(size_t) writePos] = fastTanh (l + dr * fb);
            bufR[(size_t) writePos] = fastTanh (r + dl * fb);
        }
        else
        {
            bufL[(size_t) writePos] = fastTanh (l + dl * fb);
            bufR[(size_t) writePos] = fastTanh (r + dr * fb);
        }
        writePos = (writePos + 1) % size;

        toneL.set (400.0f + toneHz * 14000.0f, 0.2f, sr);
        toneR.set (400.0f + toneHz * 14000.0f, 0.2f, sr);

        l = lerpf (l, l + dl * 0.65f, mix);
        r = lerpf (r, r + dr * 0.65f, mix);
    }
};

//------------------------------------------------------------------
// REVERB (réseau de combs + allpass, qualité adaptable)
//------------------------------------------------------------------
struct ReverbFx
{
    static constexpr int kCombs = 8;
    static constexpr int kAllpass = 4;

    std::vector<float> combBuf[kCombs][2];
    std::vector<float> apBuf[kAllpass][2];
    int combPos[kCombs] {}, apPos[kAllpass] {}, combLen[kCombs] {}, apLen[kAllpass] {};
    float combStore[kCombs][2] {};
    float damp[kCombs][2] {};
    float sr = 44100.0f;

    void prepare (float sampleRate)
    {
        sr = sampleRate;
        static const int combTune[kCombs]   = { 1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617 };
        static const int apTune[kAllpass]   = { 556, 441, 341, 225 };

        const float scale = sr / 44100.0f;
        for (int i = 0; i < kCombs; ++i)
        {
            combLen[i] = std::max (4, (int) (combTune[i] * scale));
            for (int c = 0; c < 2; ++c)
            {
                combBuf[i][c].assign ((size_t) combLen[i], 0.0f);
                combPos[i] = 0;
                combStore[i][c] = 0.0f;
                damp[i][c] = 0.0f;
            }
        }
        for (int i = 0; i < kAllpass; ++i)
        {
            apLen[i] = std::max (4, (int) (apTune[i] * scale));
            for (int c = 0; c < 2; ++c) apBuf[i][c].assign ((size_t) apLen[i], 0.0f);
            apPos[i] = 0;
        }
    }

    inline void process (float& l, float& r, float size, float decay, float dampAmount, float width, float mix)
    {
        if (combLen[0] == 0) return;

        const float in = (l + r) * 0.5f;
        const float feedback = clampf (0.72f + decay * 0.26f, 0.6f, 0.98f);
        const float dampCoef = clampf (dampAmount, 0.0f, 0.95f);
        const float roomScale = clampf (size, 0.05f, 1.0f);
        const float roomFactor = 0.55f + 0.45f * roomScale;   // jamais > 1.0 : bornes du buffer

        float outL = 0.0f, outR = 0.0f;

        for (int i = 0; i < kCombs; ++i)
        {
            for (int c = 0; c < 2; ++c)
            {
                const int len = std::max (4, std::min (combLen[i], (int) (combLen[i] * roomFactor)));
                const int pos = combPos[i] % len;
                const float y = combBuf[i][c][(size_t) pos];
                combStore[i][c] = y * (1.0f - dampCoef) + combStore[i][c] * dampCoef;
                combBuf[i][c][(size_t) pos] = in + combStore[i][c] * feedback;
                if (c == 0) outL += y; else outR += y;
            }
            combPos[i] = (combPos[i] + 1) % std::max (4, std::min (combLen[i], (int) (combLen[i] * roomFactor)));
        }

        outL *= 0.125f; outR *= 0.125f;

        for (int i = 0; i < kAllpass; ++i)
        {
            for (int c = 0; c < 2; ++c)
            {
                float& x = (c == 0 ? outL : outR);
                const float bufOut = apBuf[i][c][(size_t) apPos[i]];
                const float y = -x + bufOut;
                apBuf[i][c][(size_t) apPos[i]] = x + bufOut * 0.5f;
                x = y;
            }
            apPos[i] = (apPos[i] + 1) % apLen[i];
        }

        const float mid = (outL + outR) * 0.5f;
        const float side = (outL - outR) * 0.5f * clampf (width, 0.0f, 1.0f) * 1.6f;
        outL = mid + side; outR = mid - side;

        l = l * (1.0f - mix * 0.35f) + outL * mix;
        r = r * (1.0f - mix * 0.35f) + outR * mix;
    }
};

//------------------------------------------------------------------
// LIMITER (brickwall doux avec enveloppe de sécurité)
//------------------------------------------------------------------
struct LimiterFx
{
    float env = 0.0f, sr = 44100.0f, gain = 1.0f;

    void prepare (float sampleRate) { sr = sampleRate; env = 0.0f; gain = 1.0f; }

    inline void process (float& l, float& r, float threshDb, float releaseMs)
    {
        const float thresh = dbToGain (threshDb);
        const float peak = std::max (std::fabs (l), std::fabs (r));
        const float aRel = std::exp (-1.0f / (0.001f * clampf (releaseMs, 1.0f, 1000.0f) * sr));

        if (peak > env) env = peak;
        else            env = aRel * env + (1.0f - aRel) * peak;

        const float target = (env > thresh) ? thresh / env : 1.0f;
        if (target < gain) gain = target;
        else gain += (target - gain) * 0.0008f;

        l = fastTanh (l * gain * 1.02f);
        r = fastTanh (r * gain * 1.02f);
    }
};

//------------------------------------------------------------------
// SUB PROTECT : séparation du grave, protection contre les FX
//------------------------------------------------------------------
struct SubProtect
{
    SVF lpL, lpR, hpL, hpR;
    float sr = 44100.0f;

    void prepare (float sampleRate)
    {
        sr = sampleRate;
        lpL.set (80.0f, 0.2f, sr); lpR.set (80.0f, 0.2f, sr);
        hpL.set (80.0f, 0.2f, sr); hpR.set (80.0f, 0.2f, sr);
        reset();
    }

    void reset() { lpL.reset(); lpR.reset(); hpL.reset(); hpR.reset(); }

    // outLow = grave conservé sec ; outHigh = signal envoyé aux effets
    inline void split (float inL, float inR, float cutoff, float& lowL, float& lowR, float& highL, float& highR)
    {
        lpL.set (cutoff, 0.2f, sr); lpR.set (cutoff, 0.2f, sr);
        lowL = lpL.process (inL, 0);
        lowR = lpR.process (inR, 0);
        highL = inL - lowL;
        highR = inR - lowR;
    }
};

//------------------------------------------------------------------
// SIDECHAIN : ducking interne (note / pas) et externe (bus)
//------------------------------------------------------------------
struct Sidechain
{
    float env = 0.0f, sr = 44100.0f;

    void prepare (float sampleRate) { sr = sampleRate; env = 0.0f; }
    inline void trigger() noexcept { env = 1.0f; }

    inline float tick (float releaseSec) noexcept
    {
        const float coef = std::exp (-1.0f / (0.001f * std::max (5.0f, releaseSec * 1000.0f) * sr / 1000.0f));
        env *= coef;
        if (env < 1.0e-5f) env = 0.0f;
        return env;
    }
};

} // namespace jw

