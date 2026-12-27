/*
    JAWBRQR — LEX EDITION
    Fichier : JawbrqrEngine.h
    Rôle    : moteur complet (voix, matrice de modulation, ARP/SEQ,
              JAWBREAKER, effets, sidechain, modes de qualité).
*/

#pragma once

#include "JawbrqrDSP.h"
#include "JawbrqrFX.h"

namespace jw
{

enum ModDest
{
    MD_FILTA_CUT = 0, MD_FILTB_CUT, MD_FILTA_RES, MD_PITCH, MD_OSC1, MD_OSC2, MD_SUB,
    MD_PW, MD_LFO1RATE, MD_JAW, MD_JAWFOLD, MD_DIST, MD_DELAYMIX, MD_REVERBMIX,
    MD_VOLUME, MD_CHORUS, MD_PHASER, MD_UNIDETUNE, MD_GLIDE, MD_PAN, MD_COUNT
};

enum ModSrc
{
    MS_LFO1 = 0, MS_LFO2, MS_MODENV, MS_AMPENV, MS_VELOCITY, MS_MODWHEEL,
    MS_AFTERTOUCH, MS_PITCHBEND, MS_KEYTRACK, MS_RANDOM, MS_MACRO1,
    MS_MACRO2, MS_MACRO3, MS_MACRO4, MS_ACCENT, MS_XYY, MS_XYX, MS_COUNT
};

// Valeurs globales calculées une fois par bloc
struct Work
{
    float fltACut = 400.0f, fltBCut = 900.0f, fltARes = 0.2f, pitchSemis = 0.0f;
    float oscLevel[3] { 1.0f, 1.0f, 1.0f }, subLevel = 0.0f, oscPw[3] { 0.5f, 0.5f, 0.5f };
    float jawAmount = 0.0f, jawFold = 0.3f, jawTone = 0.5f, jawFb = 0.2f, jawMix = 1.0f;
    float distDrive = 0.3f, delayMix = 0.0f, reverbMix = 0.0f, chorusDepth = 0.4f;
    float phaserDepth = 0.5f, volume = 1.0f, uniDetune = 0.3f, glideSec = 0.02f, pan = 0.0f;
    float lfo1Rate = 1.0f, lfo2Rate = 4.0f;
};

//------------------------------------------------------------------
// VOIX
//------------------------------------------------------------------
struct Voice
{
    bool  active = false;
    int   note = 60;
    float velocity = 1.0f;
    double freq = 440.0, targetFreq = 440.0;
    float  glideCoef = 0.0f;

    PolyBlepOsc osc[3][kMaxUnison];
    PolyBlepOsc subOsc[kMaxUnison];
    Adsr amp, fenv, menv;
    SVF  fltA[2], fltB[2], fltA2[2], fltB2[2];
    Rng  rng;
    float punchEnv = 0.0f, punchPhase = 0.0f;
    float noiseL = 0.0f, noiseR = 0.0f, noiseState = 0.0f;
    int   uniCount = 1;

    float lastOutL = 0.0f, lastOutR = 0.0f;

    void prepare (float sr)
    {
        amp.setSampleRate (sr); fenv.setSampleRate (sr); menv.setSampleRate (sr);
        active = false;
    }

    void resetOsc()
    {
        for (int o = 0; o < 3; ++o)
            for (int u = 0; u < kMaxUnison; ++u)
                osc[o][u].reset ((double) (0.13f * (u + 1) + 0.07f * o));
        for (int u = 0; u < kMaxUnison; ++u) subOsc[u].reset (0.0);
    }

    void configureEnvelopes (const Params& p)
    {
        auto set = [&p](Adsr& env, int i) {
            env.a = p[i]; env.d = p[i+1]; env.s = p[i+2]; env.r = p[i+3];
        };
        set (amp, P_AMP_A); set (fenv, P_FENV_A); set (menv, P_MENV_A);
    }

    void start (int midiNote, float vel, int uni, float uniDetune, float spread, bool legato, float glideSec, float sr)
    {
        const bool wasActive = active && amp.isActive();
        note = midiNote;
        velocity = vel;
        targetFreq = (double) noteToHz ((float) midiNote);

        if (! wasActive)
        {
            freq = targetFreq;
            amp.hardReset(); fenv.hardReset(); menv.hardReset();
            for (int c = 0; c < 2; ++c) { fltA[c].reset(); fltB[c].reset(); fltA2[c].reset(); fltB2[c].reset(); }
            resetOsc();
        }
        else if (glideSec <= 0.0005f)
        {
            // v2.1 : avant, freq restait inchangée dans tous les cas (le
            // paramètre GLIDE LEGATO ne servait à rien). Sans legato on
            // repart de la nouvelle note ; avec legato on glisse depuis
            // la précédente (comportement du bloc else-if d'origine).
            freq = targetFreq;
        }

        glideCoef = (glideSec <= 0.0005f) ? 1.0f
                                          : 1.0f - std::exp (-1.0f / (glideSec * sr));

        if (!legato || !wasActive) { amp.noteOn(); fenv.noteOn(); menv.noteOn(); punchPhase = 0.0f; }
        active = true;
        punchEnv = 1.0f;

        uniCount = std::max (1, std::min (uni, kMaxUnison));
        (void) uniDetune; (void) spread;
    }

    void release()
    {
        amp.noteOff(); fenv.noteOff(); menv.noteOff();
    }

    inline bool isFinished() const { return ! amp.isActive(); }

    // Rend un échantillon stéréo
    inline void render (float& outL, float& outR, const Params& p, const Work& w, float sr, float bendSemis, float aftertouch)
    {
        if (! active) { outL = outR = 0.0f; return; }

        freq += (targetFreq - freq) * glideCoef;
        if (std::fabs (targetFreq - freq) < 1.0e-4) freq = targetFreq;

        const float ampEnv = amp.tick();
        const float fEnv   = fenv.tick();
        const float mEnv   = menv.tick();

        if (isFinished()) { active = false; outL = outR = 0.0f; return; }

        //--- pitch -----------------------------------------------------
        const float pitchSemis = bendSemis + w.pitchSemis;
        const double baseFreq = freq * std::pow (2.0, (double) pitchSemis / 12.0)
                                     * std::pow (2.0, (double) (p[P_PITCH_ENV] * mEnv) / 12.0);

        const int   routing = p.i (P_ROUTING);
        const int   fltAType = p.i (P_FLTA_TYPE);
        const int   fltBType = p.i (P_FLTB_TYPE);

        //--- cutoff -----------------------------------------------------
        const float keyTrack = ((float) note - 60.0f) / 12.0f;
        const float fmodA = w.fltACut;
        const float fmodB = w.fltBCut;

        float cutA = p[P_FLTA_CUTOFF] * std::pow (2.0f, fmodA + p[P_FLTA_ENV] * fEnv * 4.0f
                                                        + p[P_FLTA_KEY] * keyTrack);
        float cutB = p[P_FLTB_CUTOFF] * std::pow (2.0f, fmodB + p[P_FLTB_ENV] * fEnv * 4.0f
                                                        + p[P_FLTB_KEY] * keyTrack);
        cutA = clampf (cutA, 20.0f, sr * 0.45f);
        cutB = clampf (cutB, 20.0f, sr * 0.45f);

        const float resA = clampf (p[P_FLTA_RES] + w.fltARes, 0.0f, 1.0f);
        const float resB = clampf (p[P_FLTB_RES], 0.0f, 1.0f);
        const float driveA = p[P_FLTA_DRIVE];
        const float driveB = p[P_FLTB_DRIVE];

        fltA[0].set (cutA, resA, sr); fltA[1].set (cutA, resA, sr);
        fltB[0].set (cutB, resB, sr); fltB[1].set (cutB, resB, sr);

        //--- oscillateurs ----------------------------------------------
        const float fmAmt   = p[P_FM_AMOUNT];
        const float ringAmt = p[P_RING_AMOUNT];
        const float noiseAmt = p[P_NOISE_LEVEL];

        float sumL = 0.0f, sumR = 0.0f;

        for (int u = 0; u < uniCount; ++u)
        {
            const float spreadPos = uniCount > 1 ? (float)u / (uniCount - 1) - 0.5f : 0.0f;
            const float uFreq = (float) baseFreq * std::pow (2.0f, spreadPos * w.uniDetune / 12.0f);

            float phMod = 0.0f;
            if (fmAmt > 0.001f)
                phMod = fmAmt * 0.5f; // modulation de phase réelle appliquée ci-dessous

            float o1 = 0.0f, o2 = 0.0f, o3 = 0.0f;
            for (int o = 0; o < 3; ++o)
            {
                const int wave = p.i (P_OSC1_WAVE + o * 5);
                const float oct = p[P_OSC1_OCT + o * 5];
                const float det = p[P_OSC1_DETUNE + o * 5];
                // v2.1 : largeur modulable (MD_PW) réellement appliquée
                const float pw  = clampf (w.oscPw[o], 0.05f, 0.95f);

                PolyBlepOsc& osc_ = osc[o][u];
                double f = (double) (uFreq * std::pow (2.0f, oct + det / 1200.0f));
                if (o == 0 && fmAmt > 0.001f)
                {
                    // FM : déviation ponctuelle de fréquence (avant, on
                    // multipliait osc_.inc après setFreq — fragile).
                    const double mod = (double) (phMod * 3.0f * std::sin ((double) osc[1][u].phase * 6.283185307179586));
                    f *= std::max (0.2, 1.0 + mod);
                }
                osc_.setFreq (f, (double) sr);

                float v = 0.0f;
                switch (wave)
                {
                    case W_PULSE: v = osc_.pulse (pw);     break;
                    case W_TRI:   v = osc_.tri();          break;
                    case W_SINE:  v = osc_.sine();         break;
                    case W_NOISE: v = rng.bi(); osc_.phase += osc_.inc; if(osc_.phase>=1.0) osc_.phase-=1.0; break;
                    default:      v = osc_.saw();          break;
                }
                if (o == 0) o1 = v; else if (o == 1) o2 = v; else o3 = v;
            }

            // SUB (une ou deux octaves sous la fondamentale)
            float subV = 0.0f;
            if (w.subLevel > 0.001f)
            {
                const double sf = (double) baseFreq / std::pow (2.0, (double) p[P_SUB_OCT]);
                subOsc[u].setFreq (sf, (double) sr);
                const int sw = p.i (P_SUB_WAVE);
                subV = (sw == 1) ? subOsc[u].pulse (0.5f) : (sw == 2 ? subOsc[u].tri() : subOsc[u].sine());
            }

            const float fmPart = o1 + fmAmt * o2 * o1;
            const float ringPart = ringAmt * o1 * o2;

            const float nz = rng.bi();
            noiseState += (nz - noiseState) * (0.02f + p[P_NOISE_COLOR] * 0.9f);

            float s = fmPart * w.oscLevel[0] * p[P_OSC1_LEVEL]
                    + o2 * w.oscLevel[1] * p[P_OSC2_LEVEL]
                    + o3 * w.oscLevel[2] * p[P_OSC3_LEVEL]
                    + ringPart
                    + subV * w.subLevel
                    + noiseState * noiseAmt;

            const float angle=(clampf(spreadPos*2*p[P_UNI_SPREAD],-1,1)+1)*.25f*kPi;
            sumL += s * std::cos(angle);
            sumR += s * std::sin(angle);
        }

        const float uniNorm = 1.0f / std::sqrt ((float) uniCount);
        sumL *= uniNorm; sumR *= uniNorm;

        //--- filtres ----------------------------------------------------
        auto filterChannel = [&] (float in, int c) -> float
        {
            float a = 0.0f;
            auto applyFilter = [&] (SVF& f, SVF& f2, int type, float input, float cutoff, float res, float drive) -> float
            {
                const int svfType = type <= 1 ? 0 : type - 1;
                float v = f.process (input, svfType);
                if (type == 0) { f2.set (cutoff, res, sr); v = f2.process (v, 0); }
                return drive > 0.0001f ? fastTanh (v * (1.0f + drive * 2.0f)) / (1.0f + drive) : v;
            };
            auto A = [&](float x) { return applyFilter (fltA[c], fltA2[c], fltAType, x, cutA, resA, driveA); };
            auto B = [&](float x) { return applyFilter (fltB[c], fltB2[c], fltBType, x, cutB, resB, driveB); };
            const float mix = p[P_FLTB_MIX];
            if (routing == 2) return A (lerpf (in, B(in), mix));
            a = A(in);
            if (routing == 1) return lerpf (a, B(in), mix * 0.5f);
            return lerpf (a, B(a), mix);

        };

        float l = filterChannel (sumL, 0);
        float r = filterChannel (sumR, 1);

        //--- PUNCH ENGINE (transitoire) --------------------------------
        if (p[P_PUNCH_AMOUNT] > 0.001f)
        {
            punchPhase += 1.0f / (p[P_PUNCH_DECAY] * sr);
            if (punchPhase < 1.0f)
            {
                const float e = std::exp (-punchPhase * 6.0f);
                const float click = rng.bi() * (1.0f - p[P_PUNCH_TONE]) * e;
                const float thump = std::sin (punchPhase * kTwoPi * 2.0f) * p[P_PUNCH_TONE] * e;
                const float punch = (click * 0.5f + thump) * p[P_PUNCH_AMOUNT] * 1.2f;
                l += punch; r += punch;
            }
        }

        //--- VCA --------------------------------------------------------
        (void) aftertouch;
        const float vca = ampEnv * velocity;
        l *= vca; r *= vca;

        lastOutL = l; lastOutR = r;
        outL = l; outR = r;
    }
};

//------------------------------------------------------------------
// MOTEUR
//------------------------------------------------------------------
struct Engine
{
    Params params;
    Work   work;

    Voice voices[kMaxVoices];
    Lfo   lfo1, lfo2;
    Jawbreaker jaw, jawR;
    DistortionFx dist;
    BitcrusherFx bit;
    ChorusFx chorus;
    PhaserFx phaser;
    EqFx eq;
    CompressorFx comp;
    DelayFx delay;
    ReverbFx reverb;
    LimiterFx limiter;
    SubProtect subProt;
    Sidechain sc;
    Rng rng { 0xbeef1234u };

    // ARP / SEQ
    Pattern patterns[kNumPatterns];
    int  currentPattern = 0;
    float stepPhase = 0.0f;
    int   stepIndex = 0;
    bool  stepGateOpen = false;
    float stepGateTime = 0.0f;
    int ratchetsLeft = 0, ratchetNote = 0;
    float ratchetVelocity = 0, ratchetInterval = 0, ratchetCountdown = 0, ratchetGate = 0;
    double lastStepBeats = 0.0;
    bool  hostSynced = false;

    float heldNotes[16] {};
    float heldVels[16] {};
    int heldOwners[16] {};
    int   numHeld = 0;
    bool sustain = false;
    bool sustainedOff[128] {};
    void setSustain(bool pressed)
    {
        sustain=pressed;
        if (!pressed) for (int n=0;n<128;++n)
            if (sustainedOff[n]) { sustainedOff[n]=false; noteOff(n); }
    }
    int   arpCursor = 0;
    int   arpDirection = 1;
    float currentRoot = 60.0f;
    float accentValue = 0.0f;
    int   lastTriggeredNote = -1;
    // v2.1 : état ARP/SEQ autonome
    int   playheadStep = -1;      // pas dans le pattern (-1 = arrêté), pour l'UI
    int   chainLoopCount = 0;     // boucles complétées (mode CHAIN)
    int   lastChainBase = -1;
    int   prevStepInPattern = -1;
    double lastHostPpq = -1.0;

    // état global
    float sr = 44100.0f;
    double internalBeats = 0.0;
    int   blockSizeHint = 512;
    float peakL = 0.0f, peakR = 0.0f;
    float cpuLoad = 0.0f;
    int   activeVoiceCount = 0;
    int   activeOscCount = 0;
    float bendSemis = 0.0f;
    float modWheel = 0.0f;
    float aftertouch = 0.0f;
    int   silentSamples = 0;
    bool  sleeping = false;

    float modOffset[MD_COUNT] {};
    float globalModValue[MS_COUNT] {};

    void prepare (double sampleRate, int /*maxBlock*/)
    {
        sr = (float) sampleRate;
        for (int i = 0; i < kMaxVoices; ++i) voices[i].prepare (sr);
        lfo1.setSampleRate (sr); lfo2.setSampleRate (sr);
        jaw.setSampleRate (sr); jawR.setSampleRate (sr);
        dist.prepare (sr); chorus.prepare (sr); phaser.prepare (sr); eq.prepare (sr);
        comp.prepare (sr); delay.prepare (sr); reverb.prepare (sr); limiter.prepare (sr);
        subProt.prepare (sr); sc.prepare (sr);
        bit.reset();
        initDefaultPatterns();
        reset();
    }

    void reset()
    {
        for (int i = 0; i < kMaxVoices; ++i) { voices[i].active = false; voices[i].amp.hardReset(); }
        lfo1.reset(); lfo2.reset(); jaw.reset(); jawR.reset(); delay.prepare (sr); reverb.prepare (sr);
        comp.prepare (sr); limiter.prepare (sr); subProt.reset(); bit.reset();
        numHeld = 0; stepIndex = -1000000; stepPhase = 0.0f; silentSamples = 0; sleeping = false;
        stepGateOpen = false; ratchetsLeft = 0;
    }

    void initDefaultPatterns()
    {
        static const int acidSeq[16] = { 0, 0, 12, 0, 3, 0, 7, 3, 0, 0, 12, 10, 3, 0, 7, 0 };
        for (int p = 0; p < kNumPatterns; ++p)
        {
            patterns[p].length = 16;
            for (int s = 0; s < kNumSteps; ++s)
            {
                Step& st = patterns[p].steps[s];
                st.on = (s % 2 == 0);
                st.note = (float) acidSeq[s % 16];
                st.vel = (s % 4 == 0) ? 1.0f : 0.72f;
                st.gate = 0.55f;
                st.accent = (s % 4 == 0);
                st.slide = (s == 7 || s == 11);
                st.ratchet = 1;
                if (p == 1) { st.on = (s % 4 == 0); st.note = 0.0f; }
                if (p == 2) { st.on = true; st.note = (float) ((s / 4) % 3 == 0 ? 0 : 7); }
                if (p == 3) { st.on = (s % 3 != 2); st.note = (float) ((s * 5) % 12); }
            }
        }
    }

    //--------------------------------------------------------------
    // MIDI interne
    //--------------------------------------------------------------
    int qualityLimitVoices() const
    {
        switch (params.i (P_QUALITY_MODE))
        {
            case 0: return 2;
            case 2: return 8;
            case 3: return 16;
            default: return 4;
        }
    }

    int qualityLimitUnison() const
    {
        switch (params.i (P_QUALITY_MODE))
        {
            case 0: return 2;
            case 2: return 6;
            case 3: return 8;
            default: return 4;
        }
    }

    int oversampleFactor() const
    {
        const int q = params.i (P_QUALITY_MODE);
        return (q == 0) ? 1 : (q >= 3 ? 4 : 2);
    }

    void triggerNote (int note, float vel, bool legato = false)
    {
        const int mode = params.i (P_VOICE_MODE);
        const int maxVoices = std::min (qualityLimitVoices(), (int) params[P_POLY]);
        const int uni = std::min (qualityLimitUnison(), (int) params[P_UNISON]);
        const float glide = clampf (params[P_GLIDE] + modOffset[MD_GLIDE], 0.0f, 2.0f);
        currentRoot = (float) note;
        lastTriggeredNote = note;

        if (mode != 2) // BASS MONO / LEGATO
        {
            Voice& v = voices[0];
            // v2.1 : le glide legato respecte maintenant GLIDE LEGATO
            const bool useLegato = legato && mode == 1;
            v.configureEnvelopes (params);
            v.start (note, vel, uni, params[P_UNI_DETUNE], params[P_UNI_SPREAD], useLegato, (params[P_GLIDE_LEGATO] < 0.5f || legato) ? glide : 0.0f, sr);
            for (int i = 1; i < kMaxVoices; ++i) { voices[i].active = false; voices[i].amp.hardReset(); }
            return;
        }

        // POLY : réutilise la voix la plus ancienne / libérée
        int idx = -1;
        for (int i = 0; i < maxVoices; ++i)
            if (! voices[i].active) { idx = i; break; }
        if (idx < 0)
        {
            float quietest = 1.0e9f;
            for (int i = 0; i < maxVoices; ++i)
            {
                const float lvl = voices[i].amp.level;
                if (lvl < quietest) { quietest = lvl; idx = i; }
            }
        }
        if (idx < 0) idx = 0;
        voices[idx].configureEnvelopes (params);
        voices[idx].start (note, vel, uni, params[P_UNI_DETUNE], params[P_UNI_SPREAD], legato, glide, sr);
    }

    void noteOn (int note, float vel)
    {
        if (note >= 0 && note < 128) sustainedOff[note] = false;
        const int mode = params.i (P_VOICE_MODE);
        const bool anyHeld = numHeld > 0;

        // CHORD MEMORY
        int chordNotes[8] {}; int chordCount = 0;
        if (params[P_CHORD_ON] > 0.5f && params.i (P_CHORD_TYPE) > 0)
        {
            static const int chordTable[8][5] =
            {
                { 0, 0, 0, 0, 0 },                 // OFF
                { 0, 3, 7, 0, 0 },                 // MINOR
                { 0, 4, 7, 0, 0 },                 // MAJOR
                { 0, 3, 7, 10, 0 },                // MIN7
                { 0, 4, 7, 11, 0 },                // MAJ7
                { 0, 5, 7, 0, 0 },                 // SUS4
                { 0, 12, 24, 0, 0 },               // OCTAVE
                { 0, 7, 12, 0, 0 }                 // FIFTH
            };
            const int type = std::min (7, params.i (P_CHORD_TYPE));
            chordNotes[chordCount++] = note;
            for (int i = 1; i < 5; ++i)
                if (chordTable[type][i] != 0 || i == 1) chordNotes[chordCount++] = note + chordTable[type][i];
        }
        else
        {
            chordNotes[chordCount++] = note;
        }

        for (int c = 0; c < chordCount; ++c)
        {
            bool exists=false;
            for(int h=0;h<numHeld;++h) if(heldOwners[h]==note && (int)heldNotes[h]==chordNotes[c]) exists=true;
            if (!exists && numHeld < 16)
            {
                heldNotes[numHeld] = (float) chordNotes[c];
                heldVels[numHeld] = vel; heldOwners[numHeld] = note;
                ++numHeld;
            }
        }

        if (params.i (P_ARP_MODE) == 0)
        {
            if (mode == 2) for (int c = 0; c < chordCount; ++c) triggerNote (chordNotes[c], vel);
            else triggerNote (note, vel, anyHeld);
        }
        // sinon : l'ARP/SEQ déclenchera les notes

        if (params.i(P_SC_MODE) == 1) sc.trigger();
        accentValue = 1.0f;
    }

    void noteOff (int note)
    {
        if (sustain && note >= 0 && note < 128) { sustainedOff[note]=true; return; }
        if (params.i (P_ARP_MODE) != 0 && params[P_ARP_LATCH] > 0.5f) return;
        for (int i = 0; i < numHeld; ++i)
        {
            if (heldOwners[i] == note)
            {
                const int releasedNote = (int) heldNotes[i];
                for (int j = i; j < numHeld - 1; ++j) { heldNotes[j] = heldNotes[j + 1]; heldVels[j] = heldVels[j + 1]; heldOwners[j] = heldOwners[j + 1]; }
                if (params.i (P_ARP_MODE) == 0 && params.i (P_VOICE_MODE) == 2)
                    for (auto& v : voices) if (v.active && v.note == releasedNote) v.release();
                --numHeld;
                --i;
            }
        }



        // v2.1 : en mode SEQ/HYBRID avec transport (hôte ou SEQ PLAY),
        // relâcher la dernière touche ne coupe plus le séquenceur :
        // il continue sur SEQ ROOT au pas suivant.
        if (params.i (P_ARP_MODE) == 2 || params.i (P_ARP_MODE) == 3)
        {
            if (numHeld > 0) return;                    // jeu direct/arp toujours possible
            if (params[P_SEQ_PLAY] > 0.5f) return;      // transport interne actif
            // pas de transport : arrêt complet géré par advanceSequencer
        }

        if (params.i (P_ARP_MODE) == 0)
        {
            if (params.i (P_VOICE_MODE) != 2)
            {
                if (numHeld == 0) voices[0].release();
                else if (voices[0].note == note) triggerNote ((int) heldNotes[numHeld-1], heldVels[numHeld-1], true);
            }
            else
            {
                for (int i = 0; i < kMaxVoices; ++i)
                    if (voices[i].active && voices[i].note == note) voices[i].release();
            }
        }
        else if (numHeld == 0)
        {
            for (int i = 0; i < kMaxVoices; ++i)
                if (voices[i].active) voices[i].release();
        }
    }

    void allNotesOff()
    {
        numHeld = 0; sustain=false; std::fill_n(sustainedOff,128,false);
        for (int i = 0; i < kMaxVoices; ++i)
        {
            if (voices[i].active) voices[i].release();
        }
        stepGateOpen = false; ratchetsLeft = 0;
    }

    void panic()
    {
        numHeld = 0; sustain=false; std::fill_n(sustainedOff,128,false);
        for (int i = 0; i < kMaxVoices; ++i) { voices[i].active = false; voices[i].amp.hardReset(); }
        jaw.reset(); jawR.reset(); delay.prepare (sr); reverb.prepare (sr); chorus.prepare (sr); phaser.prepare (sr);
        eq.prepare (sr); comp.prepare (sr); limiter.prepare (sr); bit.reset(); subProt.reset();
        stepGateOpen = false; ratchetsLeft = 0; stepIndex = -1000000; internalBeats = 0; arpCursor = 0; lastHostPpq = -1.0; playheadStep=-1;
    }

    //--------------------------------------------------------------
    // Modulation globale
    //--------------------------------------------------------------
    // correspondance DELAY_DIV (0..6) -> index dans kDivBeats
    static constexpr int kDelayDivIndex[7] = { 7, 6, 5, 3, 2, 1, 0 };
    static constexpr float kDivBeats[10] = { 4.0f, 2.0f, 1.0f, 0.5f, 1.0f / 3.0f, 0.25f,
                                             1.0f / 6.0f, 0.125f, 1.0f / 12.0f, 0.0625f };

    float lfoRateFromDiv (int div, float bpm) const
    {
        const float beats = kDivBeats[std::max (0, std::min (9, div))];
        const float hz = (bpm / 60.0f) / beats;
        return clampf (hz, 0.001f, 40.0f);
    }

    void updateModulation (float bpm, float dtSeconds)
    {
        (void) dtSeconds;
        const int q = params.i (P_QUALITY_MODE);

        // LFO
        const float r1base = params[P_LFO1_SYNC] > 0.5f ? lfoRateFromDiv (params.i (P_LFO1_DIV), bpm) : params[P_LFO1_RATE];
        const float r1 = clampf (r1base * std::pow (2.0f, modOffset[MD_LFO1RATE] * 4.0f), 0.01f, 40.0f);
        const float r2 = params[P_LFO2_SYNC] > 0.5f ? lfoRateFromDiv (params.i (P_LFO2_DIV), bpm) : params[P_LFO2_RATE];
        lfo1.rateHz = r1; lfo2.rateHz = r2;
        lfo1.incScale = (float) blockSizeHint;
        lfo2.incScale = (float) blockSizeHint;
        const float l1 = lfo1.tick (r1, params.i (P_LFO1_SHAPE)) * params[P_LFO1_DEPTH];
        const float l2 = lfo2.tick (r2, params.i (P_LFO2_SHAPE)) * params[P_LFO2_DEPTH];

        // Sources globales
        globalModValue[MS_LFO1]       = l1;
        globalModValue[MS_LFO2]       = l2;
        globalModValue[MS_MODWHEEL]   = modWheel;
        globalModValue[MS_AFTERTOUCH] = aftertouch;
        globalModValue[MS_PITCHBEND]  = clampf (bendSemis / params[P_BEND_RANGE], -1.0f, 1.0f);
        globalModValue[MS_RANDOM]     = rng.bi();
        globalModValue[MS_MACRO1]     = params[P_MACRO1];
        globalModValue[MS_MACRO2]     = params[P_MACRO2];
        globalModValue[MS_MACRO3]     = params[P_MACRO3];
        globalModValue[MS_MACRO4]     = params[P_MACRO4];
        globalModValue[MS_ACCENT]     = accentValue;
        globalModValue[MS_XYY]        = params[P_XY_Y] * 2.0f - 1.0f;
        globalModValue[MS_XYX]        = params[P_XY_X] * 2.0f - 1.0f;
        const Voice* focus = nullptr;
        for (const auto& voice : voices)
            if (voice.active && (!focus || voice.note == lastTriggeredNote)) focus = &voice;
        globalModValue[MS_MODENV] = focus ? focus->menv.level : 0.0f;
        globalModValue[MS_AMPENV] = focus ? focus->amp.level : 0.0f;
        globalModValue[MS_VELOCITY] = focus ? focus->velocity : 0.0f;
        globalModValue[MS_KEYTRACK] = focus ? clampf ((focus->note - 60.0f) / 60.0f, -1.0f, 1.0f) : 0.0f;
        accentValue *= 0.9992f;

        // Base
        for (int i = 0; i < MD_COUNT; ++i) modOffset[i] = 0.0f;

        // Matrice (8 slots)
        for (int s = 0; s < 8; ++s)
        {
            const int src = params.i (P_MOD1_SRC + s * 3);
            const int dst = params.i (P_MOD1_DST + s * 3);
            const float amt = params[P_MOD1_AMT + s * 3];
            if (std::fabs (amt) < 0.0005f) continue;
            if (dst < 0 || dst >= MD_COUNT) continue;
            const float srcVal = globalModValue[std::max (0, std::min ((int) MS_COUNT - 1, src))];
            modOffset[dst] += srcVal * amt;
        }

        // Valeurs de travail
        work.fltACut  = modOffset[MD_FILTA_CUT] * 4.0f;
        work.fltBCut  = modOffset[MD_FILTB_CUT] * 4.0f;
        work.fltARes  = modOffset[MD_FILTA_RES] * 0.9f;
        work.pitchSemis = modOffset[MD_PITCH] * 24.0f;
        work.oscLevel[0] = clampf (1.0f + modOffset[MD_OSC1], 0.0f, 2.0f);
        work.oscLevel[1] = clampf (1.0f + modOffset[MD_OSC2], 0.0f, 2.0f);
        work.subLevel = clampf (params[P_SUB_LEVEL] + modOffset[MD_SUB], 0.0f, 1.5f);
        work.oscPw[0] = clampf (params[P_OSC1_PW] + modOffset[MD_PW], 0.03f, 0.97f);
        work.oscPw[1] = clampf (params[P_OSC2_PW] + modOffset[MD_PW], 0.03f, 0.97f);
        work.oscPw[2] = clampf (params[P_OSC3_PW] + modOffset[MD_PW], 0.03f, 0.97f);
        work.jawAmount = clampf (params[P_JAW_AMOUNT] + modOffset[MD_JAW], 0.0f, 1.0f);
        work.jawFold   = clampf (params[P_JAW_FOLD] + modOffset[MD_JAWFOLD], 0.0f, 1.0f);
        work.jawTone   = params[P_JAW_TONE];
        work.jawFb     = params[P_JAW_FEEDBACK];
        work.jawMix    = params[P_JAW_MIX];
        work.distDrive = clampf (params[P_DIST_DRIVE] + modOffset[MD_DIST], 0.0f, 1.0f);
        work.delayMix  = clampf (params[P_DELAY_MIX] + modOffset[MD_DELAYMIX], 0.0f, 1.0f);
        work.reverbMix = clampf (params[P_REVERB_MIX] + modOffset[MD_REVERBMIX], 0.0f, 1.0f);
        work.chorusDepth = clampf (params[P_CHORUS_DEPTH] + modOffset[MD_CHORUS], 0.0f, 1.0f);
        work.phaserDepth = clampf (params[P_PHASER_DEPTH] + modOffset[MD_PHASER], 0.0f, 1.0f);
        work.uniDetune   = clampf (params[P_UNI_DETUNE] + modOffset[MD_UNIDETUNE], 0.0f, 1.0f);
        work.glideSec    = clampf (params[P_GLIDE] + modOffset[MD_GLIDE], 0.0f, 2.0f);
        work.pan         = clampf (params[P_OUT_PAN] + modOffset[MD_PAN], -1.0f, 1.0f);
        work.volume      = clampf (1.0f + modOffset[MD_VOLUME], 0.0f, 2.0f);
        work.lfo1Rate    = r1;

        const float volDb = params[P_OUT_VOLUME];
        work.volume *= dbToGain (volDb);

        (void) q;
    }

    //--------------------------------------------------------------
    // ARP / SEQ
    //--------------------------------------------------------------

    // Le SEQ peut-il tourner sans note tenue ?
    bool seqCanRunWithoutHeld (double ppq, bool hostPlaying) const
    {
        (void) ppq;
        const int mode = params.i (P_ARP_MODE);
        if (mode == 2 || mode == 3)
            return hostPlaying || params[P_SEQ_PLAY] > 0.5f;
        return false;   // ARP pur : exige des notes tenues, par définition
    }

    void advanceSequencer (double ppq, float bpm, bool hostPlaying)
    {
        const int mode = params.i (P_ARP_MODE);

        if (mode == 0)
        {
            playheadStep = -1; ratchetsLeft = 0;
            stepPhase = 0.0f;
            return;
        }

        const bool canRunFree = seqCanRunWithoutHeld (ppq, hostPlaying);
        if (numHeld == 0 && ! canRunFree)
        {
            // Rien de tenu et aucun transport : silence + arrêt propre.
            // (Avant v2.1, ce test bloquait AUSSI le SEQ en standalone :
            // sans note tenue en permanence, le séquenceur ne jouait jamais.)
            for (int i = 0; i < kMaxVoices; ++i)
                if (voices[i].active && stepGateOpen) voices[i].release();
            stepGateOpen = false; ratchetsLeft = 0;
            playheadStep = -1; ratchetsLeft = 0;
            stepPhase = 0.0f;
            stepIndex = -1000000; internalBeats = 0.0;
            lastHostPpq = ppq;
            return;
        }

        const int rateDiv = params.i (P_ARP_RATE);
        const float stepBeats = kDivBeats[std::max (0, std::min (9, rateDiv))];
        const float swing = params[P_ARP_SWING];
        const int length = std::max (1, std::min (kNumSteps, params.i (P_SEQ_LENGTH)));

        // Position en beats : hôte si en lecture, sinon horloge interne.
        double beatPos;
        if (hostPlaying)
        {
            beatPos = ppq;
            internalBeats = ppq;
            if (lastHostPpq >= 0.0 && ppq < lastHostPpq - 1.0e-9)
                stepIndex = -1000000;   // boucle DAW : resynchroniser
        }
        else
        {
            internalBeats += (double) blockSizeHint * (double) (bpm / 60.0f) / (double) sr;
            beatPos = internalBeats;
        }
        lastHostPpq = ppq;

        // Swing : les pas impairs (croches/16es off-beat) sont retardés.
        double swungPos = beatPos;
        {
            const int rawIdx = (int) std::floor (beatPos / (double) stepBeats);
            if (rawIdx % 2 != 0)
                swungPos -= (double) (swing * 0.5f * stepBeats);
        }
        const int newIndex = (int) std::floor (swungPos / (double) stepBeats);

        if (newIndex != stepIndex)
        {
            stepIndex = newIndex;

            // Pattern effectif (CHAIN avance A->B->C->D à chaque boucle)
            const int basePattern = ((params.i (P_SEQ_PATTERN) % kNumPatterns) + kNumPatterns) % kNumPatterns;
            if (basePattern != lastChainBase) { lastChainBase = basePattern; chainLoopCount = 0; prevStepInPattern = -1; }
            const int sIdx = ((stepIndex % length) + length) % length;
            if (prevStepInPattern == length - 1 && sIdx == 0 && prevStepInPattern >= 0)
                ++chainLoopCount;
            prevStepInPattern = sIdx;
            const int patternIdx = (params[P_SEQ_CHAIN] > 0.5f)
                ? (basePattern + chainLoopCount) % kNumPatterns
                : basePattern;
            currentPattern = patternIdx;
            playheadStep = sIdx;

            const Step& st = patterns[patternIdx].steps[sIdx];

            for (int i = 0; i < kMaxVoices; ++i)
                if (voices[i].active && ! voices[i].amp.isActive()) voices[i].active = false;

            const bool wantNote = (mode == 2) ? st.on : true;
            if (wantNote)
            {
                // Racine : note tenue la plus grave, sinon SEQ ROOT.
                const float root = (numHeld > 0) ? heldNotes[0]
                                                 : (float) std::lround (params[P_SEQ_ROOT]);
                float note;
                if (mode == 2)            note = root + st.note;                       // SEQ
                else if (mode == 1)       note = root + arpStep (root);                // ARP
                else                      note = root + (numHeld > 0 ? arpStep (root) : st.note)
                                                  + st.note * (numHeld > 0 ? 1.0f : 0.0f); // HYBRID

                const float vel = clampf (st.vel * (st.accent && params[P_ACID_MODE] > 0.5f ? 1.15f : 0.9f),
                                          0.05f, 1.0f);
                if (stepGateOpen)
                    for (int i = 0; i < kMaxVoices; ++i)
                        if (voices[i].active) voices[i].release();

                // Ratchet : redéclenchement franc au même pas (avant, les
                // ratchets se succédaient dans le même bloc avant rendu).
                const int ratchets = mode == 1 ? 1 : std::max (1, std::min (4, st.ratchet));
                ratchetsLeft = ratchets - 1; ratchetNote = (int)std::lround(note);
                ratchetVelocity = vel; ratchetInterval = stepBeats / ratchets; ratchetCountdown = ratchetInterval;
                triggerNote (ratchetNote, vel, st.slide);

                stepGateOpen = true;
                // Gate en beats dans le pas (borné, jamais > 110 % du pas)
                const float gateBeats = stepBeats * clampf (params[P_ARP_GATE] * (0.5f + 0.5f * st.gate), 0.05f, 1.1f);
                ratchetGate = gateBeats / ratchets; stepGateTime = ratchetGate;
                if (st.accent) { accentValue = 1.0f; if (params.i(P_SC_MODE) == 1) sc.trigger(); }
            }
            else
            {
                for (int i = 0; i < kMaxVoices; ++i)
                    if (voices[i].active) voices[i].release();
                stepGateOpen = false; ratchetsLeft = 0;
            }
        }

        if (ratchetsLeft > 0)
        {
            ratchetCountdown -= (float)blockSizeHint * (bpm/60.0f) / sr;
            if (ratchetCountdown <= 0)
            {
                for (auto& v: voices) if(v.active) v.release();
                triggerNote(ratchetNote, ratchetVelocity, false);
                --ratchetsLeft; ratchetCountdown += ratchetInterval;
                stepGateOpen = true; stepGateTime = ratchetGate;
            }
        }
        if (stepGateOpen)
        {
            // v2.1 : décrément par BLOC (avant : valeur d'1 échantillon,
            // le gate durait ~blockSize fois trop longtemps).
            stepGateTime -= (float) blockSizeHint * (bpm / 60.0f) / sr;
            if (stepGateTime <= 0.0f)
            {
                // LATCH on : la note du pas sonne jusqu'au pas suivant.
                if (params[P_ARP_LATCH] < 0.5f)
                {
                    if (params.i (P_VOICE_MODE) != 2) voices[0].release();
                    else for (int i = 0; i < kMaxVoices; ++i)
                        if (voices[i].active) voices[i].release();
                }
                stepGateOpen = false;
            }
        }
    }

    int arpStep (float root)
    {
        if (numHeld == 0) return 0;
        const int octaves = std::max (1, std::min (4, params.i (P_ARP_OCTAVES)));
        const int total = numHeld * octaves;

        if (arpCursor >= total || arpCursor < 0) arpCursor = 0;
        const int noteIdx = arpCursor % numHeld;
        const int oct = arpCursor / numHeld;
        // v2.1 : offset calculé depuis la racine CAPTURÉE au pas courant.
        // (Avant : heldNotes[x] - currentRoot, où currentRoot était écrasée
        // par triggerNote à chaque pas -> dérive selon l'historique.)
        const int result = (int) std::lround (heldNotes[noteIdx] - root) + oct * 12;

        ++arpCursor;
        if (arpCursor >= total) arpCursor = 0;
        return result;
    }

    //--------------------------------------------------------------
    // Rendu
    //--------------------------------------------------------------
    void process (float* outL, float* outR, int numSamples,
                  float bpm, double ppq, bool hostPlaying,
                  const float* scL, const float* scR)
    {
        if (numSamples <= 0) return;

        blockSizeHint = numSamples;
        updateModulation (bpm, (float) numSamples / sr);
        advanceSequencer (ppq, bpm, hostPlaying);
        for (auto& v : voices) if (v.active) v.configureEnvelopes (params);

        const int os = oversampleFactor();
        const bool fxEnabled = params[P_BYPASS_FX] < 0.5f;

        int active = 0, oscCount = 0;

        for (int n = 0; n < numSamples; ++n)
        {
            float mixL = 0.0f, mixR = 0.0f;

            for (int v = 0; v < kMaxVoices; ++v)
            {
                Voice& vo = voices[v];
                if (! vo.active) continue;
                float l = 0.0f, r = 0.0f;
                vo.render (l, r, params, work, sr, bendSemis, aftertouch);
                mixL += l; mixR += r;
            }

            // niveau de sortie des voix
            mixL *= 0.32f; mixR *= 0.32f;

            //--- JAWBREAKER -------------------------------------------
            if (fxEnabled && work.jawAmount > 0.001f && work.jawMix > 0.001f)
            {
                mixL = lerpf (mixL, jaw.process (mixL, work.jawAmount, work.jawFold, work.jawTone, work.jawFb, os), work.jawMix);
                mixR = lerpf (mixR, jawR.process (mixR, work.jawAmount, work.jawFold, work.jawTone, work.jawFb, os), work.jawMix);
            }

            //--- SIDECHAIN --------------------------------------------
            const int scMode = params.i (P_SC_MODE);
            if (fxEnabled && scMode != 0)
            {
                float scTarget = 0.0f;
                if (scMode == 2 && scL != nullptr && scR != nullptr)
                {
                    scTarget = std::max (std::fabs (scL[n]), std::fabs (scR[n])) * 1.8f;
                    if (scTarget > 1.0f) scTarget = 1.0f;
                    sc.env = std::max (sc.env, scTarget);
                }
                const float amount = params[P_SC_AMOUNT];
                const float duck = 1.0f - amount * sc.tick (params[P_SC_RELEASE]);
                mixL *= duck; mixR *= duck;
            }

            //--- SUB PROTECT + FX -------------------------------------
            if (fxEnabled)
            {
                float lowL = 0.0f, lowR = 0.0f, highL = 0.0f, highR = 0.0f;
                const bool prot = params[P_SUB_PROTECT] > 0.5f;
                if (prot) subProt.split (mixL, mixR, params[P_SUB_CUT], lowL, lowR, highL, highR);
                else { lowL = lowR = 0.0f; highL = mixL; highR = mixR; }

                float fl = highL, fr = highR;

                if (params[P_DIST_ON] > 0.5f)
                    dist.process (fl, fr, work.distDrive, params[P_DIST_TONE], params[P_DIST_MIX], params.i (P_DIST_TONE) % 4, os);

                if (params[P_BIT_ON] > 0.5f)
                    bit.process (fl, fr, params[P_BIT_BITS], params[P_BIT_DOWN], params[P_BIT_MIX], sr);

                if (params[P_CHORUS_ON] > 0.5f)
                    chorus.process (fl, fr, params[P_CHORUS_RATE], work.chorusDepth, params[P_CHORUS_MIX]);

                if (params[P_PHASER_ON] > 0.5f)
                    phaser.process (fl, fr, params[P_PHASER_RATE], work.phaserDepth, params[P_PHASER_FB], params[P_PHASER_MIX]);

                if (params[P_EQ_ON] > 0.5f)
                    eq.process (fl, fr, params[P_EQ_LOW], params[P_EQ_MID], params[P_EQ_MIDFREQ], params[P_EQ_HIGH]);

                if (params[P_COMP_ON] > 0.5f)
                    comp.process (fl, fr, params[P_COMP_THRESH], params[P_COMP_RATIO],
                                  params[P_COMP_ATT], params[P_COMP_REL], params[P_COMP_MAKEUP]);

                if (params[P_DELAY_ON] > 0.5f)
                {
                    const float timeSec = (params[P_DELAY_SYNC] > 0.5f)
                        ? kDivBeats[kDelayDivIndex[std::max (0, std::min (6, params.i (P_DELAY_DIV)))]] * (60.0f / bpm)
                        : params[P_DELAY_TIME];
                    delay.process (fl, fr, timeSec, params[P_DELAY_FB], work.delayMix,
                                   params[P_DELAY_TONE], params[P_DELAY_PINGPONG] > 0.5f);
                }

                if (params[P_REVERB_ON] > 0.5f)
                    reverb.process (fl, fr, params[P_REVERB_SIZE], params[P_REVERB_DECAY],
                                    params[P_REVERB_DAMP], params[P_REVERB_WIDTH], work.reverbMix);

                mixL = (prot ? lowL : 0.0f) + fl;
                mixR = (prot ? lowR : 0.0f) + fr;
            }

            //--- MASTER -----------------------------------------------
            // limiteur de sécurité toujours actif (aucun paramètre utilisateur)


            const float pan = work.pan;
            const float gl = (pan <= 0.0f) ? 1.0f : 1.0f - pan;
            const float gr = (pan >= 0.0f) ? 1.0f : 1.0f + pan;

            mixL *= work.volume * gl;
            mixR *= work.volume * gr;
            limiter.process (mixL, mixR, -0.4f, 60.0f);

            // dénormalisation
            if (std::fabs (mixL) < 1.0e-20f) mixL = 0.0f;
            if (std::fabs (mixR) < 1.0e-20f) mixR = 0.0f;

            outL[n] = mixL;
            outR[n] = mixR;

            peakL = std::max (peakL, std::fabs (mixL));
            peakR = std::max (peakR, std::fabs (mixR));
        }

        for (int v = 0; v < kMaxVoices; ++v)
        {
            if (voices[v].active)
            {
                ++active;
                oscCount += voices[v].uniCount * 4;
            }
        }
        activeVoiceCount = active;
        activeOscCount = oscCount;

        //--- Sleep when silent ---------------------------------------
        if (active == 0 && peaks())
        {
            silentSamples += numSamples;
        }
        else
        {
            silentSamples = 0;
        }
        sleeping = (silentSamples > (int) (sr * 2.0f));
    }

    inline bool peaks() const { return peakL < 1.0e-5f && peakR < 1.0e-5f; }

    void decayMeters()
    {
        peakL *= 0.86f;
        peakR *= 0.86f;
    }
};

} // namespace jw

