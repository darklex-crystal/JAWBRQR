// Test v2.1 : le séquenceur doit jouer SANS note tenue (SEQ PLAY / transport
// hôte), l'ARP doit décomposer un accord tenu, et le pattern joué doit suivre
// le paramètre seq_pattern (source unique moteur + éditeur).
// Compile : g++ -std=c++17 -O2 -o seq_standalone_test seq_standalone_test.cpp

#include "../Source/dsp/JawbrqrEngine.h"
#include <cstdio>
#include <set>
#include <cmath>
#include <vector>

static float runSeq (jw::Engine& e, int secs, std::set<int>* notes)
{
    float peak = 0.0f;
    const int total = 44100 * secs;
    std::vector<float> L (128), R (128);
    int w = 0;
    while (w < total)
    {
        const int n = std::min (128, total - w);
        e.process (L.data(), R.data(), n, 128.0f, 0.0, false, nullptr, nullptr);
        if (notes && e.lastTriggeredNote >= 0) notes->insert (e.lastTriggeredNote);
        for (int i = 0; i < n; ++i) peak = std::max (peak, std::fabs (L[(size_t) i]));
        w += n;
    }
    return peak;
}

int main()
{
    int fails = 0;
    auto check = [&] (bool ok, const char* label)
    {
        std::printf ("%-55s %s\n", label, ok ? "OK" : "FAIL");
        if (! ok) ++fails;
    };

    // 1. SEQ autonome : SEQ PLAY on, aucune note tenue -> doit sonner
    {
        jw::Engine e;
        e.params[jw::P_ARP_MODE] = 2.0f; e.params[jw::P_SEQ_PLAY] = 1.0f; e.params[jw::P_SEQ_ROOT] = 36.0f;
        e.prepare (44100.0, 128);
        std::set<int> notes;
        const float pk = runSeq (e, 3, &notes);
        char buf[128]; std::snprintf (buf, sizeof (buf), "SEQ autonome sans note tenue (pic=%.3f, %zu notes)", pk, notes.size());
        check (pk > 0.03f && notes.size() >= 2 && e.playheadStep >= 0, buf);
    }
    // 2. SEQ éteint sans note : silence attendu
    {
        jw::Engine e;
        e.params[jw::P_ARP_MODE] = 2.0f; e.params[jw::P_SEQ_PLAY] = 0.0f;
        e.prepare (44100.0, 128);
        const float pk = runSeq (e, 1, nullptr);
        check (pk < 0.001f, "SEQ eteint sans note = silence");
    }
    // 3. ARP : accord tenu -> au moins les 3 notes
    {
        jw::Engine e;
        e.params[jw::P_ARP_MODE] = 1.0f; e.params[jw::P_ARP_RATE] = 5.0f;
        e.prepare (44100.0, 128);
        e.noteOn (36, 0.9f); e.noteOn (40, 0.9f); e.noteOn (43, 0.9f);
        std::set<int> notes;
        const float pk = runSeq (e, 3, &notes);
        char buf[128]; std::snprintf (buf, sizeof (buf), "ARP sur accord 36/40/43 tenu (pic=%.3f, %zu notes)", pk, notes.size());
        check (pk > 0.03f && notes.size() >= 3, buf);
    }
    // 4. Pattern : le moteur suit seq_pattern
    {
        jw::Engine e;
        e.params[jw::P_ARP_MODE] = 2.0f; e.params[jw::P_SEQ_PLAY] = 1.0f; e.params[jw::P_SEQ_PATTERN] = 2.0f;
        e.prepare (44100.0, 128);
        runSeq (e, 1, nullptr);
        check (e.currentPattern == 2, "seq_pattern=2 -> pattern joue = C");
    }

    std::printf (fails == 0 ? "\nTous les tests SEQ passent.\n" : "\n%d echec(s).\n", fails);
    return fails == 0 ? 0 : 1;
}
