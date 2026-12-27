// Vérifie les factory presets hors-ligne : niveau, silence, NaN.
// Option --demo : produit une démonstration audio de 12 presets.

#include "../Source/dsp/JawbrqrEngine.h"
#include "../Source/dsp/JawbrqrPresets.h"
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
        const short a = (short) std::lround (std::max (-1.0f, std::min (1.0f, l[(size_t) i])) * 32767.0f);
        const short b = (short) std::lround (std::max (-1.0f, std::min (1.0f, r[(size_t) i])) * 32767.0f);
        std::fwrite (&a, 2, 1, f); std::fwrite (&b, 2, 1, f);
    }
    std::fclose (f);
}

struct Stat { float peak, rms; bool nan; };

static Stat renderPreset (int index, std::vector<float>* outL, std::vector<float>* outR,
                          float seconds, int note, bool arpTest)
{
    jw::Params p;
    jw::applyPreset (index, p);
    if (arpTest) { p[jw::P_ARP_MODE] = 2.0f; }   // force le séquenceur pour tester les patterns

    jw::Engine eng;
    eng.params = p;
    eng.prepare (44100.0, 256);

    const int total = (int) (44100 * seconds);
    std::vector<float> bl (256), br (256);
    float peak = 0.0f; double sum = 0.0; bool nan = false;

    eng.noteOn (note, 0.95f);

    int written = 0;
    while (written < total)
    {
        const int n = std::min (256, total - written);
        eng.process (bl.data(), br.data(), n, 128.0f, 0.0, false, nullptr, nullptr);
        for (int i = 0; i < n; ++i)
        {
            if (! std::isfinite (bl[(size_t) i]) || ! std::isfinite (br[(size_t) i])) nan = true;
            peak = std::max (peak, std::fabs (bl[(size_t) i]));
            sum += (double) bl[(size_t) i] * bl[(size_t) i];
            if (outL) { outL->push_back (bl[(size_t) i]); outR->push_back (br[(size_t) i]); }
        }
        written += n;
        if (written >= 20000 && written-n < 20000) eng.noteOff (note);   // relâchement en milieu de note
    }

    const float rms = (float) std::sqrt (sum / (double) std::max (1, total));
    return { peak, rms, nan };
}

int main (int argc, char** argv)
{
    const bool demo = (argc > 1 && std::string (argv[1]) == "--demo");

    int silent = 0, nanCount = 0, quiet = 0;
    float globalPeak = 0.0f;

    if (! demo)
    {
        std::printf ("=== VERIFICATION DES FACTORY PRESETS ===\n\n");
        for (int i = 0; i < jw::numPresets(); ++i)
        {
            const int note = 36;   // kicks joués plus haut
            const Stat s = renderPreset (i, nullptr, nullptr, 0.9f, note, false);
            globalPeak = std::max (globalPeak, s.peak);
            const char* flag = "";
            if (s.nan) { flag = "  <-- NaN"; ++nanCount; }
            else if (s.peak < 0.002f) { flag = "  <-- SILENCIEUX"; ++silent; }
            else if (s.rms < 0.005f) { flag = "  <-- tres faible"; ++quiet; }

            std::printf ("%03d %-18s %-14s pic=%.3f rms=%.3f%s\n", i + 1,
                         jw::presetName (i), jw::presetCategory (i), s.peak, s.rms, flag);
        }
        std::printf ("\nSilencieux : %d | NaN : %d | tres faibles : %d | pic global : %.3f\n",
                     silent, nanCount, quiet, globalPeak);
    }
    else
    {
        // Démonstration : 12 presets représentatifs
        const int tour[12] = { 0, 1, 2, 4, 5, 8, 9, 10, 12, 14, 16, 18 };
        std::vector<float> L, R;
        const float secPer = 2.4f;

        for (int t = 0; t < 12; ++t)
        {
            std::vector<float> segL, segR;
            renderPreset (tour[t], &segL, &segR, secPer, 33, false);
            L.insert (L.end(), segL.begin(), segL.end());
            R.insert (R.end(), segR.begin(), segR.end());
        }

        // petit fond musical : accord court après chaque preset pour lier
        writeWav ("/tmp/jawbrqr_demo.wav", L, R, 44100);
        std::printf ("Demo ecrite : /tmp/jawbrqr_demo.wav  (%.1f s)\n", (double) L.size() / 44100.0);
    }
    return (silent || nanCount || quiet || globalPeak > 1.0f) ? 1 : 0;
}
