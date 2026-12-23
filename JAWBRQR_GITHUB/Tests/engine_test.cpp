// Test hors-ligne du moteur JAWBRQR (sans JUCE).
// Compile : g++ -std=c++17 -O2 -o engine_test engine_test.cpp
// Rendu de plusieurs configurations + statistiques + fichier WAV.

#include "../Source/dsp/JawbrqrEngine.h"
#include <cstdio>
#include <vector>
#include <cmath>
#include <string>

static void writeWav (const std::string& path, const std::vector<float>& l, const std::vector<float>& r, int sr)
{
    FILE* f = std::fopen (path.c_str(), "wb");
    if (! f) return;
    const int n = (int) l.size();
    const int dataBytes = n * 2 * 2;
    auto w32 = [&] (uint32_t v) { std::fwrite (&v, 4, 1, f); };
    auto w16 = [&] (uint16_t v) { std::fwrite (&v, 2, 1, f); };
    std::fwrite ("RIFF", 1, 4, f); w32 (36 + (uint32_t) dataBytes); std::fwrite ("WAVE", 1, 4, f);
    std::fwrite ("fmt ", 1, 4, f); w32 (16); w16 (1); w16 (2); w32 ((uint32_t) sr); w32 ((uint32_t) (sr * 4));
    w16 (4); w16 (16); std::fwrite ("data", 1, 4, f); w32 ((uint32_t) dataBytes);
    for (int i = 0; i < n; ++i)
    {
        const short sl = (short) std::lround (std::max (-1.0f, std::min (1.0f, l[i])) * 32767.0f);
        const short sr2 = (short) std::lround (std::max (-1.0f, std::min (1.0f, r[i])) * 32767.0f);
        std::fwrite (&sl, 2, 1, f); std::fwrite (&sr2, 2, 1, f);
    }
    std::fclose (f);
}

struct TestResult { float peak; float rms; bool nan; };

static TestResult runTest (const char* name, jw::Params params, int note, float seconds, bool writeFile, const std::string& outPath)
{
    jw::Engine eng;
    eng.params = params;
    eng.prepare (44100.0, 512);

    const int total = (int) (44100 * seconds);
    std::vector<float> L ((size_t) total, 0.0f), R ((size_t) total, 0.0f);

    eng.noteOn (note, 0.9f);

    const int block = 128;
    std::vector<float> bl ((size_t) block), br ((size_t) block);
    float peak = 0.0f; double sum = 0.0; bool nan = false;
    int written = 0;
    while (written < total)
    {
        const int n = std::min (block, total - written);
        eng.process (bl.data(), br.data(), n, 128.0f, 0.0, false, nullptr, nullptr);
        for (int i = 0; i < n; ++i)
        {
            const float v = bl[(size_t) i];
            if (! std::isfinite (v) || ! std::isfinite (br[(size_t) i])) nan = true;
            peak = std::max (peak, std::fabs (v));
            sum += (double) v * v;
            L[(size_t) (written + i)] = bl[(size_t) i];
            R[(size_t) (written + i)] = br[(size_t) i];
        }
        written += n;
    }

    const float rms = (float) std::sqrt (sum / (double) total);
    std::printf ("%-26s pic=%.3f rms=%.3f  %s\n", name, peak, rms,
                 nan ? "!!! NaN/Inf !!!" : (peak < 0.0005f ? "!! SILENCE !!" : "ok"));
    if (writeFile) writeWav (outPath, L, R, 44100);
    return { peak, rms, nan };
}

int main()
{
    jw::Params base;   // valeurs par défaut = preset d'initialisation

    // 1. Init par défaut
    runTest ("default init", base, 36, 1.5f, true, "/tmp/jw_default.wav");

    // 2. Sub pur
    jw::Params p2 = base;
    p2[jw::P_OSC1_LEVEL] = 0.0f; p2[jw::P_OSC2_LEVEL] = 0.0f;
    p2[jw::P_SUB_LEVEL] = 1.0f; p2[jw::P_SUB_WAVE] = 0.0f;
    p2[jw::P_FLTA_CUTOFF] = 2000.0f;
    runTest ("pure sub", p2, 28, 1.5f, true, "/tmp/jw_sub.wav");

    // 3. Reese unison
    jw::Params p3 = base;
    p3[jw::P_UNISON] = 8.0f; p3[jw::P_UNI_DETUNE] = 0.7f; p3[jw::P_POLY] = 1.0f;
    p3[jw::P_QUALITY_MODE] = 3.0f; p3[jw::P_FLTA_CUTOFF] = 600.0f;
    runTest ("reese unison x8", p3, 33, 1.5f, true, "/tmp/jw_reese.wav");

    // 4. Acid + séquenceur
    jw::Params p4 = base;
    p4[jw::P_ARP_MODE] = 2.0f; p4[jw::P_ARP_RATE] = 5.0f; p4[jw::P_ACID_MODE] = 1.0f;
    p4[jw::P_FLTA_RES] = 0.75f; p4[jw::P_FLTA_ENV] = 0.6f; p4[jw::P_FENV_D] = 0.18f;
    p4[jw::P_SEQ_LENGTH] = 16.0f;
    runTest ("acid sequencer", p4, 36, 2.0f, true, "/tmp/jw_acid.wav");

    // 5. JAWBREAKER à fond
    jw::Params p5 = base;
    p5[jw::P_JAW_AMOUNT] = 0.9f; p5[jw::P_JAW_FOLD] = 0.7f; p5[jw::P_JAW_FEEDBACK] = 0.4f;
    runTest ("jawbreaker 90%", p5, 31, 1.5f, true, "/tmp/jw_jaw.wav");

    // 6. Chaîne FX complète
    jw::Params p6 = base;
    p6[jw::P_DIST_ON] = 1.0f; p6[jw::P_BIT_ON] = 1.0f; p6[jw::P_BIT_BITS] = 8.0f;
    p6[jw::P_CHORUS_ON] = 1.0f; p6[jw::P_PHASER_ON] = 1.0f; p6[jw::P_DELAY_ON] = 1.0f;
    p6[jw::P_REVERB_ON] = 1.0f; p6[jw::P_COMP_ON] = 1.0f; p6[jw::P_EQ_ON] = 1.0f;
    p6[jw::P_REVERB_MIX] = 0.4f; p6[jw::P_DELAY_MIX] = 0.4f;
    runTest ("full fx chain", p6, 40, 2.0f, true, "/tmp/jw_fx.wav");

    // 7. Poly 8 voix, accord
    jw::Params p7 = base;
    p7[jw::P_VOICE_MODE] = 2.0f; p7[jw::P_POLY] = 8.0f; p7[jw::P_QUALITY_MODE] = 2.0f;
    {
        jw::Engine eng; eng.params = p7; eng.prepare (44100.0, 512);
        for (int n : { 36, 43, 48, 55, 60, 64, 67, 72 }) eng.noteOn (n, 0.8f);
        std::vector<float> bl (128), br (128);
        float peak = 0.0f; bool nan = false;
        for (int b = 0; b < 400; ++b)
        {
            eng.process (bl.data(), br.data(), 128, 128.0f, 0.0, false, nullptr, nullptr);
            for (int i = 0; i < 128; ++i) { if (! std::isfinite (bl[i])) nan = true; peak = std::max (peak, std::fabs (bl[i])); }
        }
        std::printf ("%-26s pic=%.3f voices=%d  %s\n", "poly 8 voices", peak, eng.activeVoiceCount, nan ? "NaN!" : "ok");
        if (peak < 0.001f) std::printf ("   !! silence detecte !!\n");
    }

    // 8. Stabilité longue durée + détection de dérive
    {
        jw::Engine eng; eng.params = base; eng.prepare (48000.0, 256);
        std::vector<float> bl (256), br (256);
        bool nan = false; float peak = 0.0f;
        for (int rep = 0; rep < 40; ++rep)
        {
            eng.noteOn (31 + (rep % 12), 0.9f);
            for (int b = 0; b < 200; ++b)
            {
                eng.process (bl.data(), br.data(), 256, 128.0f, 0.0, false, nullptr, nullptr);
                for (int i = 0; i < 256; ++i) { if (! std::isfinite (bl[i])) nan = true; peak = std::max (peak, std::fabs (bl[i])); }
            }
            eng.noteOff (31 + (rep % 12));
        }
        std::printf ("%-26s pic=%.3f  %s\n", "stability 20s @48k", peak, nan ? "NaN!" : "ok");
    }

    std::printf ("\nTests termines.\n");
    return 0;
}

