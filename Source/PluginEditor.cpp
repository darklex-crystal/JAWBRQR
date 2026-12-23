/*
    JAWBRQR — LEX EDITION
    PluginEditor.cpp — interface complète 960 × 640 (redimensionnable).
    Onglets : SYNTH / MOD / FX / ARP-SEQ.
*/

#include "PluginEditor.h"
#include "ui/NeonWidgets.h"
#include "ui/MascotComponent.h"
#include "dsp/JawbrqrPresets.h"

using namespace juce;
using namespace jwui;

//==================================================================
// Page de base : registre d'accents
//==================================================================
class NeonPage : public Component
{
public:
    explicit NeonPage (Colour c) : accent (c) {}

    void setAccent (Colour c)
    {
        accent = c;
        for (auto* k : knobs)   k->setAccent (c);
        for (auto* ch : choices) ch->setAccent (c);
        for (auto* p : panels)  p->setAccent (c);
        for (auto* t : toggles) t->setAccent (c);
        accentChanged();
        repaint();
    }

    Colour getAccent() const { return accent; }

protected:
    virtual void accentChanged() {}

    NeonKnob* addKnob (AudioProcessorValueTreeState& s, int idx, const String& label,
                       int x, int y, int w = 54, int h = 64, int size = 54)
    {
        auto* k = new NeonKnob (s, idx, label, accent, size);
        addAndMakeVisible (*k);
        k->setBounds (x, y, w, h);
        knobs.add (k);
        return k;
    }

    NeonChoice* addChoice (AudioProcessorValueTreeState& s, int idx, const String& label,
                           int x, int y, int w, int h = 30)
    {
        auto* c = new NeonChoice (s, idx, label, accent);
        addAndMakeVisible (*c);
        c->setBounds (x, y, w, h);
        choices.add (c);
        return c;
    }

    NeonToggle* addToggle (AudioProcessorValueTreeState& s, int idx, const String& label,
                           int x, int y, int w, int h = 18)
    {
        auto* t = new NeonToggle (s, idx, label, accent);
        addAndMakeVisible (*t);
        t->setBounds (x, y, w, h);
        toggles.add (t);
        return t;
    }

    NeonPanel* addPanel (const String& title, int x, int y, int w, int h, int headerH = 20)
    {
        auto* p = new NeonPanel (title, accent, headerH);
        addAndMakeVisible (*p);
        p->setBounds (x, y, w, h);
        panels.add (p);
        return p;
    }

    Colour accent;
    OwnedArray<NeonKnob> knobs;
    OwnedArray<NeonChoice> choices;
    OwnedArray<NeonToggle> toggles;
    OwnedArray<NeonPanel> panels;
};

//==================================================================
// PAGE SYNTH
//==================================================================
class SynthPage : public NeonPage
{
public:
    SynthPage (JawbrqrProcessor& p, Colour c) : NeonPage (c), proc (p)
    {
        auto& s = p.apvts;

        //--- OSCILLATEURS ------------------------------------------
        // v2.1 : sélecteur de waveform VISIBLE (label + combo pleine hauteur),
        // et toutes les imperfections des panneaux complétées :
        // OSC1_PW, OSC2_OCT, OSC3_DETUNE/PW avaient aucun contrôle.
        addPanel ("OSC 1", 8, 4, 148, 150);
        addChoice (s, jw::P_OSC1_WAVE, "WAVE", 16, 26, 62, 42);
        addKnob (s, jw::P_OSC1_LEVEL, "LEVEL", 80, 24, 64, 68, 54);
        addKnob (s, jw::P_OSC1_DETUNE, "DETUNE", 16, 98, 42, 52, 32);
        addKnob (s, jw::P_OSC1_OCT, "OCT", 60, 98, 42, 52, 32);
        addKnob (s, jw::P_OSC1_PW, "PW", 104, 98, 42, 52, 32);

        addPanel ("OSC 2", 160, 4, 148, 150);
        addChoice (s, jw::P_OSC2_WAVE, "WAVE", 168, 26, 62, 42);
        addKnob (s, jw::P_OSC2_LEVEL, "LEVEL", 232, 24, 64, 68, 54);
        addKnob (s, jw::P_OSC2_DETUNE, "DETUNE", 168, 98, 42, 52, 32);
        addKnob (s, jw::P_OSC2_OCT, "OCT", 212, 98, 42, 52, 32);
        addKnob (s, jw::P_OSC2_PW, "PW", 256, 98, 42, 52, 32);

        addPanel ("OSC 3", 312, 4, 148, 150);
        addChoice (s, jw::P_OSC3_WAVE, "WAVE", 320, 26, 62, 42);
        addKnob (s, jw::P_OSC3_LEVEL, "LEVEL", 384, 24, 64, 68, 54);
        addKnob (s, jw::P_OSC3_DETUNE, "DET", 320, 98, 31, 52, 24);
        addKnob (s, jw::P_OSC3_OCT, "OCT", 353, 98, 31, 52, 24);
        addKnob (s, jw::P_OSC3_PW, "PW", 386, 98, 31, 52, 24);
        addKnob (s, jw::P_FM_AMOUNT, "FM", 419, 98, 31, 52, 24);

        // SUB / NOISE : WAVE du sub + COLOR du bruit enfin exposés.
        // ROUTING a déménagé dans FILTER A (voir plus bas).
        addPanel ("SUB  /  NOISE", 464, 4, 216, 150);
        addKnob (s, jw::P_SUB_LEVEL, "SUB LVL", 472, 26, 48, 62, 40);
        addKnob (s, jw::P_SUB_OCT, "SUB OCT", 472, 94, 48, 54, 36);
        addChoice (s, jw::P_SUB_WAVE, "WAVE", 522, 32, 48, 52);
        addKnob (s, jw::P_NOISE_COLOR, "COLOR", 522, 94, 48, 54, 36);
        addKnob (s, jw::P_NOISE_LEVEL, "NOISE", 572, 26, 48, 62, 40);
        addKnob (s, jw::P_RING_AMOUNT, "RING", 572, 94, 48, 54, 36);
        auto* routingHint = new Label ({}, String::fromUTF8 ("ROUTING\n-> FILTER A"));
        routingHint->setFont (Font (FontOptions (8.0f).withStyle ("Bold")));
        routingHint->setColour (Label::textColourId, textFaint());
        routingHint->setJustificationType (Justification::centred);
        addAndMakeVisible (routingHint);
        routingHint->setBounds (622, 44, 48, 72);

        //--- FILTRES ----------------------------------------------
        // v2.1 : ROUTING vit ici maintenant ; FILTER B gagne DRIVE + KEY
        // (absents avant) ; les mini-knobs KEY de 30px de haut — dont le
        // rotatif faisait ~5px — sont remplacés par de vrais contrôles.
        addPanel ("FILTER A", 8, 160, 292, 168);
        addChoice (s, jw::P_FLTA_TYPE, "TYPE", 18, 182, 84, 42);
        addChoice (s, jw::P_ROUTING, "ROUTING", 108, 182, 92, 42);
        addKnob (s, jw::P_FLTA_KEY, "KEY", 206, 178, 56, 62, 44);
        addKnob (s, jw::P_FLTA_CUTOFF, "CUTOFF", 18, 244, 72, 80, 58);
        addKnob (s, jw::P_FLTA_RES, "RES", 96, 244, 56, 80, 48);
        addKnob (s, jw::P_FLTA_DRIVE, "DRIVE", 158, 244, 56, 80, 48);
        addKnob (s, jw::P_FLTA_ENV, "ENV", 220, 244, 52, 80, 44);

        addPanel ("FILTER B", 308, 160, 292, 168);
        addChoice (s, jw::P_FLTB_TYPE, "TYPE", 318, 182, 92, 42);
        addKnob (s, jw::P_FLTB_DRIVE, "DRIVE", 416, 178, 58, 62, 44);
        addKnob (s, jw::P_FLTB_KEY, "KEY", 480, 178, 58, 62, 44);
        addKnob (s, jw::P_FLTB_CUTOFF, "CUTOFF", 318, 244, 72, 80, 58);
        addKnob (s, jw::P_FLTB_RES, "RES", 396, 244, 58, 80, 48);
        addKnob (s, jw::P_FLTB_MIX, "MIX", 460, 244, 58, 80, 48);
        addKnob (s, jw::P_FLTB_ENV, "ENV", 524, 244, 52, 80, 44);

        //--- ENVELOPPES -------------------------------------------
        addPanel ("AMP ENV", 8, 336, 176, 134);
        addKnob (s, jw::P_AMP_A, "A", 12, 362, 44, 60, 40);
        addKnob (s, jw::P_AMP_D, "D", 56, 362, 44, 60, 40);
        addKnob (s, jw::P_AMP_S, "S", 100, 362, 44, 60, 40);
        addKnob (s, jw::P_AMP_R, "R", 144, 362, 44, 60, 40);
        addKnob (s, jw::P_PUNCH_AMOUNT, "PUNCH", 12, 424, 52, 44, 32);
        addKnob (s, jw::P_PUNCH_TONE, "TONE", 68, 424, 52, 44, 32);
        addKnob (s, jw::P_PITCH_ENV, "P.ENV", 124, 424, 52, 44, 32);

        // v2.1 : l'enveloppe de modulation (MENV) n'avait AUCUN contrôle
        // malgré le titre du panneau « VOICE / MOD ENV ». Elle vit ici,
        // dans la colonne des enveloppes, rangée du bas (MA/MD/MS/MR).
        addPanel ("FILTER ENV + MOD ENV", 192, 336, 176, 134);
        addKnob (s, jw::P_FENV_A, "A", 196, 360, 44, 56, 38);
        addKnob (s, jw::P_FENV_D, "D", 240, 360, 44, 56, 38);
        addKnob (s, jw::P_FENV_S, "S", 284, 360, 44, 56, 38);
        addKnob (s, jw::P_FENV_R, "R", 328, 360, 44, 56, 38);
        addKnob (s, jw::P_MENV_A, "MA", 196, 420, 44, 48, 30);
        addKnob (s, jw::P_MENV_D, "MD", 240, 420, 44, 48, 30);
        addKnob (s, jw::P_MENV_S, "MS", 284, 420, 44, 48, 30);
        addKnob (s, jw::P_MENV_R, "MR", 328, 420, 44, 48, 30);

        // VOICE : MODE + GLIDE LEGATO + UNISON/DETUNE/SPREAD/POLY.
        // (SPREAD et POLY n'avaient aucun contrôle avant ; PITCH_ENV
        // a déménagé dans AMP ENV ci-dessus.)
        addPanel ("VOICE", 376, 336, 184, 134);
        addChoice (s, jw::P_VOICE_MODE, "MODE", 386, 354, 102, 42);
        addKnob (s, jw::P_GLIDE, "GLIDE", 492, 352, 60, 64, 46);
        addToggle (s, jw::P_GLIDE_LEGATO, "GLIDE LEGATO", 386, 400, 104, 16);
        addKnob (s, jw::P_UNISON, "UNISON", 386, 420, 42, 48, 30);
        addKnob (s, jw::P_UNI_DETUNE, "DETUNE", 430, 420, 42, 48, 30);
        addKnob (s, jw::P_UNI_SPREAD, "SPREAD", 474, 420, 42, 48, 30);
        addKnob (s, jw::P_POLY, "POLY", 518, 420, 42, 48, 30);

        //--- JAWBREAKER -------------------------------------------
        addPanel ("JAWBREAKER", 568, 4, 384, 214);
        sameKnob = addKnob (s, jw::P_JAW_AMOUNT, "JAWBREAKER", 578, 30, 140, 178, 128);
        addKnob (s, jw::P_JAW_FOLD, "FOLD", 718, 40, 62, 70, 52);
        addKnob (s, jw::P_JAW_TONE, "TONE", 782, 40, 62, 70, 52);
        addKnob (s, jw::P_JAW_FEEDBACK, "FEEDBACK", 846, 40, 62, 70, 52);
        addKnob (s, jw::P_JAW_MIX, "MIX", 750, 126, 62, 70, 52);
        addKnob (s, jw::P_PUNCH_DECAY, "PUNCH DEC", 820, 126, 76, 70, 52);

        //--- ANALYSEUR --------------------------------------------
        addPanel ("ANALYSER", 568, 224, 384, 246);
        spectrum = std::make_unique<SpectrumView>();
        spectrum->setAccent (c);
        spectrum->setSourceSpectrum ([this] (float* dest, int n) { proc.copySpectrum (dest, n); });
        spectrum->setSourceScope ([this] (float* l, float* r, int n) { proc.copyScope (l, r, n); });
        addAndMakeVisible (*spectrum);
        spectrum->setBounds (576, 250, 368, 190);

        analyserMode = std::make_unique<ComboBox>();
        analyserMode->addItemList ({ "SPECTRUM", "SCOPE", "STEREO" }, 1);
        analyserMode->setSelectedId (1, dontSendNotification);
        analyserMode->onChange = [this] { spectrum->setMode (analyserMode->getSelectedId() - 1); };
        analyserMode->setColour (ComboBox::backgroundColourId, Colour (0xff11151f));
        analyserMode->setColour (ComboBox::textColourId, Colour (0xffdfe6f2));
        addAndMakeVisible (*analyserMode);
        analyserMode->setBounds (782, 228, 96, 22);
    }

    NeonKnob* sameKnob = nullptr;
    std::unique_ptr<SpectrumView> spectrum;
    std::unique_ptr<ComboBox> analyserMode;

private:
    JawbrqrProcessor& proc;
};

//==================================================================
// PAGE MOD
//==================================================================
class ModPage : public NeonPage
{
public:
    ModPage (JawbrqrProcessor& p, Colour c) : NeonPage (c), proc (p)
    {
        auto& s = p.apvts;

        addPanel ("LFO 1", 8, 4, 292, 150);
        addChoice (s, jw::P_LFO1_SHAPE, "SHAPE", 18, 28, 92, 24);
        addKnob (s, jw::P_LFO1_RATE, "RATE", 18, 62, 66, 80, 56);
        addKnob (s, jw::P_LFO1_DEPTH, "DEPTH", 92, 62, 66, 80, 56);
        addToggle (s, jw::P_LFO1_SYNC, "SYNC", 176, 70, 90, 20);
        addChoice (s, jw::P_LFO1_DIV, "DIVISION", 176, 96, 90, 24);

        addPanel ("LFO 2", 308, 4, 292, 150);
        addChoice (s, jw::P_LFO2_SHAPE, "SHAPE", 318, 28, 92, 24);
        addKnob (s, jw::P_LFO2_RATE, "RATE", 318, 62, 66, 80, 56);
        addKnob (s, jw::P_LFO2_DEPTH, "DEPTH", 392, 62, 66, 80, 56);
        addToggle (s, jw::P_LFO2_SYNC, "SYNC", 476, 70, 90, 20);
        addChoice (s, jw::P_LFO2_DIV, "DIVISION", 476, 96, 90, 24);

        addPanel ("XY PAD", 608, 4, 180, 150);
        xyPad = std::make_unique<XyPad> (s, c);
        addAndMakeVisible (*xyPad);
        xyPad->setBounds (614, 24, 168, 124);

        addPanel ("MACROS", 796, 4, 156, 150);
        addKnob (s, jw::P_MACRO1, "M1", 800, 28, 72, 74, 50);
        addKnob (s, jw::P_MACRO2, "M2", 872, 28, 72, 74, 50);
        addKnob (s, jw::P_MACRO3, "M3", 800, 96, 72, 50, 38);
        addKnob (s, jw::P_MACRO4, "M4", 872, 96, 72, 50, 38);

        //--- MATRICE DE MODULATION --------------------------------
        addPanel ("MODULATION MATRIX — 8 SLOTS", 8, 162, 944, 286);
        for (int i = 0; i < 8; ++i)
        {
            const int col = i / 4;
            const int row = i % 4;
            const int x = 22 + col * 466;
            const int y = 190 + row * 62;

            auto* lbl = new Label ({}, "SLOT " + String (i + 1));
            lbl->setFont (Font (FontOptions (9.5f).withStyle ("Bold")));
            lbl->setColour (Label::textColourId, textDim());
            addAndMakeVisible (lbl);
            lbl->setBounds (x, y + 8, 46, 16);

            addChoice (s, jw::P_MOD1_SRC + i * 3, "SOURCE", x + 48, y + 2, 118, 26);
            addChoice (s, jw::P_MOD1_DST + i * 3, "DESTINATION", x + 172, y + 2, 132, 26);
            addKnob (s, jw::P_MOD1_AMT + i * 3, "AMOUNT", x + 312, y - 8, 68, 52, 40);
        }

    }

    void accentChanged() override
    {
        if (xyPad) xyPad->setAccent (accent);
    }

    std::unique_ptr<XyPad> xyPad;

private:
    JawbrqrProcessor& proc;
};

//==================================================================
// PAGE FX
//==================================================================
class FxPage : public NeonPage
{
public:
    FxPage (JawbrqrProcessor& p, Colour c) : NeonPage (c)
    {
        auto& s = p.apvts;

        //--- bandeau haut : SUB PROTECT / SIDECHAIN -----------------
        addPanel ("SUB PROTECT  /  SIDECHAIN", 8, 4, 944, 60);
        addToggle (s, jw::P_SUB_PROTECT, "SUB PROTECT", 20, 30, 110, 18);
        addKnob (s, jw::P_SUB_CUT, "FREQ", 136, 12, 66, 48, 32);
        addChoice (s, jw::P_SC_MODE, "SIDECHAIN", 214, 26, 108, 24);
        addKnob (s, jw::P_SC_AMOUNT, "SC AMT", 336, 12, 70, 48, 34);
        addKnob (s, jw::P_SC_RELEASE, "SC REL", 410, 12, 70, 48, 34);
        addToggle (s, jw::P_BYPASS_FX, "BYPASS ALL FX", 830, 30, 110, 18);
        addToggle (s, jw::P_EQ_ON, "EQ", 500, 30, 60, 18);
        addToggle (s, jw::P_COMP_ON, "COMP", 560, 30, 70, 18);

        //--- grille 3 x 3 ------------------------------------------
        struct FxDef
        {
            const char* title; int toggleParam; int p[6]; const char* names[6]; int count;
        };

        const FxDef defs[9] =
        {
            { "DISTORTION", jw::P_DIST_ON,    { jw::P_DIST_DRIVE, jw::P_DIST_TONE, jw::P_DIST_MIX }, { "DRIVE", "TONE", "MIX" }, 3 },
            { "BITCRUSHER", jw::P_BIT_ON,     { jw::P_BIT_BITS, jw::P_BIT_DOWN, jw::P_BIT_MIX }, { "BITS", "DOWN", "MIX" }, 3 },
            { "CHORUS",     jw::P_CHORUS_ON,  { jw::P_CHORUS_RATE, jw::P_CHORUS_DEPTH, jw::P_CHORUS_MIX }, { "RATE", "DEPTH", "MIX" }, 3 },
            { "PHASER",     jw::P_PHASER_ON,  { jw::P_PHASER_RATE, jw::P_PHASER_DEPTH, jw::P_PHASER_FB, jw::P_PHASER_MIX }, { "RATE", "DEPTH", "FB", "MIX" }, 4 },
            { "EQUALIZER",  jw::P_EQ_ON,      { jw::P_EQ_LOW, jw::P_EQ_MID, jw::P_EQ_MIDFREQ, jw::P_EQ_HIGH }, { "LOW", "MID", "FREQ", "HIGH" }, 4 },
            { "COMPRESSOR", jw::P_COMP_ON,    { jw::P_COMP_THRESH, jw::P_COMP_RATIO, jw::P_COMP_ATT, jw::P_COMP_REL, jw::P_COMP_MAKEUP }, { "THRESH", "RATIO", "ATT", "REL", "GAIN" }, 5 },
            { "DELAY",      jw::P_DELAY_ON,   { jw::P_DELAY_TIME, jw::P_DELAY_FB, jw::P_DELAY_TONE, jw::P_DELAY_MIX }, { "TIME", "FB", "TONE", "MIX" }, 4 },
            { "REVERB",     jw::P_REVERB_ON,  { jw::P_REVERB_SIZE, jw::P_REVERB_DECAY, jw::P_REVERB_DAMP, jw::P_REVERB_WIDTH, jw::P_REVERB_MIX }, { "SIZE", "DECAY", "DAMP", "WIDTH", "MIX" }, 5 },
            { "LIMITER",    -1,               {}, {}, 0 }
        };

        for (int i = 0; i < 9; ++i)
        {
            const int col = i % 3;
            const int row = i / 3;
            const int x = 8 + col * 317;
            const int y = 70 + row * 136;

            addPanel (defs[i].title, x, y, 310, 130);
            if (defs[i].toggleParam >= 0)
                addToggle (s, defs[i].toggleParam, "ON", x + 224, y + 2, 70, 16);

            const int n = defs[i].count;
            const int kw = n > 0 ? jmin (58, (310 - 16) / jmax (1, n)) : 58;
            for (int k = 0; k < n; ++k)
            {
                addKnob (s, defs[i].p[k], defs[i].names[k],
                         x + 8 + k * kw, y + 28, kw, 84, jmin (48, kw - 6));
            }

            if (i == 6) // DELAY : sync + division + ping-pong
            {
                addToggle (s, jw::P_DELAY_SYNC, "SYNC", x + 8, y + 106, 70, 16);
                addChoice (s, jw::P_DELAY_DIV, "", x + 84, y + 104, 66, 22);
                addToggle (s, jw::P_DELAY_PINGPONG, "PING", x + 158, y + 106, 80, 16);
            }
            if (i == 8) // LIMITER : pas de paramètre, affichage seul
            {
                addKnob (s, jw::P_OUT_VOLUME, "OUT", x + 10, y + 30, 66, 84, 48);
                addKnob (s, jw::P_OUT_PAN, "PAN", x + 82, y + 30, 66, 84, 48);
                // v2.1 : l'ancien 3e knob MACRO4 en double (déjà dans MOD)
                // est remplacé par un rappel : le limiteur est toujours actif.
                auto* limLabel = new Label ({}, String::fromUTF8 ("LIMITER\nTOUJOURS ACTIF"));
                limLabel->setFont (Font (FontOptions (9.0f).withStyle ("Bold")));
                limLabel->setColour (Label::textColourId, textDim());
                limLabel->setJustificationType (Justification::centred);
                addAndMakeVisible (limLabel);
                limLabel->setBounds (x + 154, y + 44, 140, 36);
            }
        }
    }
};

//==================================================================
// PAGE ARP / SEQ
//==================================================================
class SeqPage : public NeonPage, public StepGrid::Listener
{
public:
    SeqPage (JawbrqrProcessor& p, Colour c) : NeonPage (c), proc (p)
    {
        auto& s = p.apvts;

        addPanel ("ARP / SEQ ENGINE", 8, 4, 296, 470);
        addChoice (s, jw::P_ARP_MODE, "MODE", 20, 26, 124, 40);
        addChoice (s, jw::P_ARP_RATE, "RATE", 152, 26, 84, 40);
        patternChoice = addChoice (s, jw::P_SEQ_PATTERN, "PATTERN", 20, 72, 90, 40);
        // v2.1 : la combo PATTERN et les boutons A-D et le moteur partagent
        // maintenant UNE source (le paramètre seq_pattern) — avant, les
        // boutons changeaient l'affichage pendant que le moteur jouait
        // toujours l'ancien pattern.
        patternChoice->onChoiceChanged = [this] (int idx) { switchPattern (idx); };
        addKnob (s, jw::P_SEQ_LENGTH, "LENGTH", 238, 66, 56, 56, 40);
        addKnob (s, jw::P_ARP_GATE, "GATE", 24, 118, 62, 68, 48);
        addKnob (s, jw::P_ARP_SWING, "SWING", 92, 118, 62, 68, 48);
        addKnob (s, jw::P_ARP_OCTAVES, "OCTAVES", 160, 118, 62, 68, 48);
        addToggle (s, jw::P_ARP_LATCH, "LATCH", 20, 194, 110, 18);
        addToggle (s, jw::P_ACID_MODE, "ACID MODE", 140, 194, 130, 18);
        addToggle (s, jw::P_CHORD_ON, "CHORD MEMORY", 20, 218, 130, 18);
        addChoice (s, jw::P_CHORD_TYPE, "CHORD", 152, 212, 90, 40);
        // v2.1 : TRANSPORT INTERNE — le SEQ joue sans note tenue et sans
        // transport hôte. ROOT = note de base quand aucune touche n'est tenue.
        addToggle (s, jw::P_SEQ_PLAY, "SEQ PLAY", 20, 260, 110, 18);
        addToggle (s, jw::P_SEQ_CHAIN, "CHAIN A-B-C-D", 140, 260, 130, 18);
        addKnob (s, jw::P_SEQ_ROOT, "ROOT", 238, 246, 56, 56, 40);

        addPanel ("GENERATE  /  MUTATE", 20, 310, 270, 96);
        auto makeBtn = [this] (const String& text, int x, int y, int w, int h, std::function<void()> fn)
        {
            auto* b = new TextButton (text);
            b->onClick = std::move (fn);
            addAndMakeVisible (b);
            b->setBounds (x, y, w, h);
            buttons.add (b);
            return b;
        };
        makeBtn ("GENERATE", 30, 336, 120, 28, [this] { generate(); });
        makeBtn ("MUTATE", 160, 336, 120, 28, [this] { mutate(); });
        makeBtn ("CLEAR", 30, 370, 74, 26, [this] { clearPattern(); });
        freezeBtn = makeBtn ("FREEZE", 112, 370, 74, 26, [this]
        {
            proc.engine.seqFreeze = ! proc.engine.seqFreeze;
            if (freezeBtn) freezeBtn->setToggleState (proc.engine.seqFreeze, dontSendNotification);
            repaint();
        });
        makeBtn ("RANDOM FX", 194, 370, 86, 26, [this] { randomiseFx(); });

        auto* seqHelp = new Label ({}, String::fromUTF8 (
            "SEQ : SEQUENCEUR — joue ses pas meme sans note tenue\n"
            "      (transport hote, ou SEQ PLAY pour l'horloge interne).\n"
            "ARP : tiens des notes au clavier, l'arp les decompose.\n"
            "ROOT : note de base du SEQ quand rien n'est tenu."));
        seqHelp->setFont (Font (FontOptions (9.0f)));
        seqHelp->setColour (Label::textColourId, textDim());
        seqHelp->setJustificationType (Justification::topLeft);
        addAndMakeVisible (seqHelp);
        seqHelp->setBounds (24, 414, 264, 52);

        //--- grille -------------------------------------------------
        addPanel ("PATTERN EDITOR — 64 STEPS", 312, 4, 640, 336);
        grid = std::make_unique<StepGrid>();
        grid->setAccent (c);
        activePatternIdx = jlimit (0, 3, (int) std::lround (proc.apvts.getRawParameterValue ("seq_pattern")->load()));
        proc.engine.currentPattern = activePatternIdx;
        grid->setPattern (&proc.engine.patterns[activePatternIdx]);
        grid->setLength ((int) std::lround (proc.apvts.getRawParameterValue ("seq_length")->load()));
        grid->setListener (this);
        addAndMakeVisible (*grid);
        grid->setBounds (318, 26, 628, 300);

        //--- commandes de pas ---------------------------------------
        addPanel ("STEP DATA", 312, 346, 640, 128);
        auto mkEdit = [this] (const String& t, int x, int w, std::function<void()> fn)
        {
            auto* b = new TextButton (t);
            b->onClick = std::move (fn);
            addAndMakeVisible (b);
            b->setBounds (x, 372, w, 26);
            buttons.add (b);
            return b;
        };
        auto* modeNote = mkEdit ("NOTE", 324, 74, [this] { grid->setEditMode (0); });
        auto* modeVel  = mkEdit ("VELOCITY", 402, 90, [this] { grid->setEditMode (1); });
        auto* modeGate = mkEdit ("GATE", 496, 74, [this] { grid->setEditMode (2); });
        for (auto* mb : { modeNote, modeVel, modeGate })
        {
            mb->setClickingTogglesState (true);
            mb->setRadioGroupId (78);
        }
        modeNote->setToggleState (true, dontSendNotification);

        accBtn = mkEdit ("ACCENT", 324, 84, [this]
        {
            if (auto* st = selectedStepPtr())
            {
                st->accent = ! st->accent;
                if (accBtn) accBtn->setToggleState (st->accent, dontSendNotification);
                updateStepLabel(); grid->repaint();
            }
        });
        slideBtn = mkEdit ("SLIDE", 412, 84, [this]
        {
            if (auto* st = selectedStepPtr())
            {
                st->slide = ! st->slide;
                if (slideBtn) slideBtn->setToggleState (st->slide, dontSendNotification);
                updateStepLabel(); grid->repaint();
            }
        });
        // déplacer la 2e rangée sous les boutons de mode
        accBtn->setBounds (324, 404, 84, 26);
        slideBtn->setBounds (412, 404, 84, 26);
        mkEdit ("RAT -", 500, 64, [this] { cycleRatchet (-1); });
        buttons[buttons.size() - 1]->setBounds (500, 404, 64, 26);
        mkEdit ("RAT +", 568, 64, [this] { cycleRatchet (+1); });
        buttons[buttons.size() - 1]->setBounds (568, 404, 64, 26);

        stepLabel = new Label ({}, "Clique un pas pour l'editer.");
        stepLabel->setFont (Font (FontOptions (9.5f)));
        stepLabel->setColour (Label::textColourId, textDim());
        addAndMakeVisible (stepLabel);
        stepLabel->setBounds (640, 402, 304, 28);

        for (int b = 0; b < 4; ++b)
        {
            auto* btn = new TextButton ("PATTERN " + String (char ('A' + b)));
            btn->setClickingTogglesState (true);
            btn->setRadioGroupId (77);
            patternBtns[b] = btn;
            btn->setToggleState (b == activePatternIdx, dontSendNotification);
            btn->onClick = [this, b] { switchPattern (b); };
            addAndMakeVisible (btn);
            btn->setBounds (324 + b * 108, 438, 100, 26);
            buttons.add (btn);
        }

        patternLabel = new Label ({}, "PATTERN EDITOR");
        patternLabel->setVisible (false);
        addAndMakeVisible (patternLabel);
    }

    void stepEdited (int, int) override { updateStepLabel(); syncStepButtons(); repaint(); }

    // v2.1 : source unique du pattern courant = paramètre seq_pattern.
    void switchPattern (int b)
    {
        b = jlimit (0, 3, b);
        activePatternIdx = b;
        proc.engine.currentPattern = b;
        if (auto* prm = proc.apvts.getParameter ("seq_pattern"))
        {
            const float cur = (float) std::lround (proc.apvts.getRawParameterValue ("seq_pattern")->load());
            if (cur != (float) b)
                prm->setValueNotifyingHost (prm->convertTo0to1 ((float) b));
        }
        if (patternChoice) patternChoice->combo.setSelectedId (b + 1, dontSendNotification);
        if (grid)
        {
            grid->setPattern (&proc.engine.patterns[b]);
            grid->setLength ((int) std::lround (proc.apvts.getRawParameterValue ("seq_length")->load()));
            grid->repaint();
        }
        for (int i = 0; i < 4; ++i)
            if (patternBtns[i]) patternBtns[i]->setToggleState (i == b, dontSendNotification);
        updateStepLabel();
    }

    // Appelé par le timer de la racine : suit les changements de preset/host.
    void syncFromParam()
    {
        const int idx = jlimit (0, 3, (int) std::lround (proc.apvts.getRawParameterValue ("seq_pattern")->load()));
        if (idx != activePatternIdx) switchPattern (idx);
    }

    jw::Step* selectedStepPtr()
    {
        if (! grid) return nullptr;
        const int s = grid->getSelectedStep();
        if (s < 0 || s >= jw::kNumSteps) return nullptr;
        return &proc.engine.patterns[activePatternIdx].steps[s];
    }

    void cycleRatchet (int delta)
    {
        if (auto* st = selectedStepPtr())
        {
            st->ratchet = jlimit (1, 4, st->ratchet + delta);
            updateStepLabel();
            if (grid) grid->repaint();
        }
    }

    void syncStepButtons()
    {
        if (auto* st = selectedStepPtr())
        {
            if (accBtn) accBtn->setToggleState (st->accent, dontSendNotification);
            if (slideBtn) slideBtn->setToggleState (st->slide, dontSendNotification);
        }
    }

    void updateStepLabel()
    {
        if (! stepLabel) return;
        const int s = grid ? grid->getSelectedStep() : -1;
        if (s < 0)
        {
            stepLabel->setText ("Clique un pas pour l'editer.", dontSendNotification);
            return;
        }
        const auto& st = proc.engine.patterns[activePatternIdx].steps[s];
        stepLabel->setText (String::formatted ("STEP %d · %s · %+d st · vel %d%% · gate %d%% · %s%s · ratchet x%d",
                                               s + 1, st.on ? "ON" : "OFF", (int) std::lround (st.note),
                                               (int) std::lround (st.vel * 100.0f),
                                               (int) std::lround (st.gate * 100.0f),
                                               st.accent ? "ACC " : "", st.slide ? "SLD" : "---",
                                               st.ratchet),
                            dontSendNotification);
    }

    void setPlayhead (int index)
    {
        if (grid) grid->setPlayhead (index);
    }

    void setLength (int len)
    {
        if (grid) { grid->setLength (len); grid->repaint(); }
    }

    void accentChanged() override
    {
        if (grid) grid->setAccent (accent);
        for (auto* b : buttons) b->setColour (TextButton::textColourOnId, accent);
    }

    //--- génération musicale --------------------------------------
    void generate()
    {
        clearPattern();
        static const int scales[4][8] =
        {
            { 0, 2, 3, 5, 7, 8, 10, 12 },   // mineur naturel
            { 0, 2, 4, 5, 7, 9, 11, 12 },   // majeur
            { 0, 3, 5, 6, 7, 10, 12, 15 },  // blues
            { 0, 1, 3, 5, 6, 8, 10, 12 }    // phrygien
        };
        const int scale = Random::getSystemRandom().nextInt (4);
        syncFromParam();
        const int len = jlimit (4, 64, (int) proc.apvts.getRawParameterValue ("seq_length")->load());
        auto& pat = proc.engine.patterns[activePatternIdx];

        for (int i = 0; i < len; ++i)
        {
            auto& st = pat.steps[i];
            const float density = (i % 4 == 0) ? 0.95f : 0.55f;
            st.on = Random::getSystemRandom().nextFloat() < density;
            st.note = (float) scales[scale][Random::getSystemRandom().nextInt (8)];
            st.vel = 0.55f + Random::getSystemRandom().nextFloat() * 0.45f;
            st.gate = 0.3f + Random::getSystemRandom().nextFloat() * 0.6f;
            st.accent = (i % 4 == 0);
            st.slide = Random::getSystemRandom().nextFloat() < 0.12f;
            st.ratchet = Random::getSystemRandom().nextFloat() < 0.1f ? 2 : 1;
        }
        if (grid) grid->repaint();
    }

    void mutate()
    {
        syncFromParam();
        auto& pat = proc.engine.patterns[activePatternIdx];
        const int len = jlimit (4, 64, (int) proc.apvts.getRawParameterValue ("seq_length")->load());
        for (int i = 0; i < len; ++i)
        {
            auto& st = pat.steps[i];
            if (Random::getSystemRandom().nextFloat() < 0.25f)
            {
                st.on = ! st.on;
                if (st.on) st.note = (float) (12 * Random::getSystemRandom().nextInt (2));
                st.vel = 0.5f + Random::getSystemRandom().nextFloat() * 0.5f;
            }
        }
        if (grid) grid->repaint();
    }

    void clearPattern()
    {
        syncFromParam();
        auto& pat = proc.engine.patterns[activePatternIdx];
        for (int i = 0; i < jw::kNumSteps; ++i)
        {
            auto& st = pat.steps[i];
            st.on = false; st.note = 0.0f; st.vel = 0.8f; st.gate = 0.55f;
            st.accent = false; st.slide = false; st.ratchet = 1;
        }
        if (grid) grid->repaint();
    }

    void randomiseFx()
    {
        auto& r = Random::getSystemRandom();
        proc.apvts.getParameter (jw::paramTable()[jw::P_JAW_AMOUNT].id)->setValueNotifyingHost (r.nextFloat());
        proc.apvts.getParameter (jw::paramTable()[jw::P_JAW_FOLD].id)->setValueNotifyingHost (r.nextFloat());
        proc.apvts.getParameter (jw::paramTable()[jw::P_FLTA_CUTOFF].id)->setValueNotifyingHost (r.nextFloat());
        proc.apvts.getParameter (jw::paramTable()[jw::P_FLTA_RES].id)->setValueNotifyingHost (r.nextFloat() * 0.8f);
    }

    std::unique_ptr<StepGrid> grid;

private:
    JawbrqrProcessor& proc;
    OwnedArray<TextButton> buttons;
    Label* patternLabel = nullptr;
    // v2.1
    NeonChoice* patternChoice = nullptr;
    TextButton* patternBtns[4] = { nullptr, nullptr, nullptr, nullptr };
    TextButton* freezeBtn = nullptr;
    TextButton* accBtn = nullptr;
    TextButton* slideBtn = nullptr;
    Label* stepLabel = nullptr;
    int activePatternIdx = 0;
};

//==================================================================
// RACINE
//==================================================================
class JawbrqrEditor::Root : public Component,
                            private Timer
{
public:
    explicit Root (JawbrqrProcessor& p)
        : proc (p), accent (themes()[0].accent)
    {
        setOpaque (true);

        //--- pages --------------------------------------------------
        synthPage = std::make_unique<SynthPage> (proc, accent);
        modPage   = std::make_unique<ModPage> (proc, accent);
        fxPage    = std::make_unique<FxPage> (proc, accent);
        seqPage   = std::make_unique<SeqPage> (proc, accent);

        for (auto* pg : { (Component*) synthPage.get(), (Component*) modPage.get(),
                          (Component*) fxPage.get(), (Component*) seqPage.get() })
        {
            addAndMakeVisible (*pg);
            pg->setBounds (0, 86, 960, 474);
            pg->setVisible (false);
        }
        synthPage->setVisible (true);

        tabs.onTabChanged = [this] (int index) { showPage (index); };
        addAndMakeVisible (tabs);
        tabs.setBounds (0, 56, 960, 30);

        //--- navigateur de presets ----------------------------------
        prevBtn.setButtonText ("<");
        nextBtn.setButtonText (">");
        prevBtn.onClick = [this] { proc.nextPreset (-1); updatePresetLabel(); };
        nextBtn.onClick = [this] { proc.nextPreset (1);  updatePresetLabel(); };
        addAndMakeVisible (prevBtn); addAndMakeVisible (nextBtn);
        prevBtn.setBounds (204, 12, 24, 22);
        nextBtn.setBounds (452, 12, 24, 22);

        presetLabel.setJustificationType (Justification::centred);
        presetLabel.setFont (Font (FontOptions (14.0f).withStyle ("Bold")));
        presetLabel.setColour (Label::textColourId, textMain());
        presetLabel.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (presetLabel);
        presetLabel.setBounds (230, 8, 220, 20);

        categoryLabel.setJustificationType (Justification::centred);
        categoryLabel.setFont (Font (FontOptions (9.0f).withStyle ("Bold")));
        categoryLabel.setColour (Label::textColourId, textDim());
        addAndMakeVisible (categoryLabel);
        categoryLabel.setBounds (230, 28, 220, 12);

        browseBtn.setButtonText ("BROWSE");
        browseBtn.onClick = [this] { showPresetMenu(); };
        addAndMakeVisible (browseBtn);
        browseBtn.setBounds (482, 12, 74, 24);

        initBtn.setButtonText ("INIT");
        initBtn.onClick = [this] { proc.loadInitPreset(); updatePresetLabel(); };
        addAndMakeVisible (initBtn);
        initBtn.setBounds (562, 12, 54, 24);

        //--- thème --------------------------------------------------
        themeBox.addItemList ({ "CYBER CYAN", "TOXIC GREEN", "ULTRAVIOLET", "BLOOD RED",
                                "REACTOR ORANGE", "HOT PINK", "ELECTRIC BLUE", "ICE WHITE" }, 1);
        themeBox.setSelectedId (1, dontSendNotification);
        themeBox.onChange = [this]
        {
            const int idx = jlimit (0, 7, themeBox.getSelectedId() - 1);
            accent = themes()[(size_t) idx].accent;
            applyAccent();
        };
        addAndMakeVisible (themeBox);
        themeBox.setBounds (622, 12, 106, 24);

        //--- qualité ------------------------------------------------
        qualityBox.addItemList ({ "ECO", "NORMAL", "HIGH", "ULTRA" }, 1);
        qualityBox.setSelectedId (2, dontSendNotification);
        qualityBox.onChange = [this]
        {
            if (auto* param = proc.apvts.getParameter (jw::paramTable()[jw::P_QUALITY_MODE].id))
                param->setValueNotifyingHost (param->convertTo0to1 ((float) (qualityBox.getSelectedId() - 1)));
        };
        if (auto* pv = proc.apvts.getRawParameterValue (jw::paramTable()[jw::P_QUALITY_MODE].id))
            qualityBox.setSelectedId ((int) pv->load() + 1, dontSendNotification);
        addAndMakeVisible (qualityBox);
        qualityBox.setBounds (734, 12, 78, 24);

        //--- panique ------------------------------------------------
        panicBtn.setButtonText ("PANIC");
        panicBtn.onClick = [this] { proc.engine.panic(); };
        addAndMakeVisible (panicBtn);
        panicBtn.setBounds (886, 12, 64, 24);

        //--- molettes ----------------------------------------------
        pitchWheel.setSliderStyle (Slider::LinearVertical);
        pitchWheel.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
        pitchWheel.setRange (-1.0, 1.0, 0.0);
        pitchWheel.setValue (0.0);
        pitchWheel.onValueChange = [this]
        {
            const float bend = (float) pitchWheel.getValue() * proc.engine.params[jw::P_BEND_RANGE];
            proc.engine.bendSemis = bend;
        };
        addAndMakeVisible (pitchWheel);
        pitchWheel.setBounds (10, 566, 20, 66);

        modWheel.setSliderStyle (Slider::LinearVertical);
        modWheel.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
        modWheel.setRange (0.0, 1.0, 0.0);
        modWheel.setValue (0.0);
        modWheel.onValueChange = [this] { proc.engine.modWheel = (float) modWheel.getValue(); };
        addAndMakeVisible (modWheel);
        modWheel.setBounds (36, 566, 20, 66);

        //--- clavier ------------------------------------------------
        keyboard = std::make_unique<MidiKeyboardComponent> (proc.keyboardState, MidiKeyboardComponent::horizontalKeyboard);
        keyboard->setKeyWidth (19.0f);
        keyboard->setLowestVisibleKey (24);
        keyboard->setAvailableRange (12, 96);
        keyboard->setColour (MidiKeyboardComponent::whiteNoteColourId, Colour (0xff141a24));
        keyboard->setColour (MidiKeyboardComponent::blackNoteColourId, Colour (0xff05070b));
        keyboard->setColour (MidiKeyboardComponent::keySeparatorLineColourId, Colour (0xff1e2734));
        keyboard->setColour (MidiKeyboardComponent::mouseOverKeyOverlayColourId, accent.withAlpha (0.25f));
        keyboard->setColour (MidiKeyboardComponent::keyDownOverlayColourId, accent.withAlpha (0.75f));
        keyboard->setColour (MidiKeyboardComponent::textLabelColourId, textFaint());
        keyboard->setColour (MidiKeyboardComponent::shadowColourId, Colours::transparentBlack);
        addAndMakeVisible (*keyboard);
        keyboard->setBounds (64, 562, 754, 72);

        //--- mascotte ----------------------------------------------
        mascot = std::make_unique<MascotComponent>();
        mascot->setAccent (accent);
        addAndMakeVisible (*mascot);
        mascot->setBounds (826, 556, 128, 82);

        //--- boutons d'onglet couleurs -----------------------------
        for (int i = 0; i < 4; ++i)
        {
            tabs.tabs[i]->setColour (TextButton::textColourOnId, tabAccent (i));
            tabs.tabs[i]->setColour (TextButton::textColourOffId, textDim());
        }

        applyAccent();
        updatePresetLabel();
        startTimerHz (24);
    }

    ~Root() override = default;

    void applyAccent()
    {
        synthPage->setAccent (accent);
        modPage->setAccent (accent);
        fxPage->setAccent (accent);
        seqPage->setAccent (accent);
        if (mascot) mascot->setAccent (accent);
        themeBox.setColour (ComboBox::outlineColourId, accent.withAlpha (0.4f));
        qualityBox.setColour (ComboBox::outlineColourId, accent.withAlpha (0.4f));
        repaint();
    }

    void showPage (int index)
    {
        synthPage->setVisible (index == 0);
        modPage->setVisible (index == 1);
        fxPage->setVisible (index == 2);
        seqPage->setVisible (index == 3);
        currentPage = index;
        repaint();
    }

    void updatePresetLabel()
    {
        presetLabel.setText ("  " + String (jw::presetName (proc.getCurrentPreset())) + "  ",
                             dontSendNotification);
        categoryLabel.setText (String::formatted ("%03d  ·  %s", proc.getCurrentPreset() + 1,
                                                 jw::presetCategory (proc.getCurrentPreset())),
                               dontSendNotification);
    }

    void showPresetMenu()
    {
        PopupMenu menu;
        const int current = proc.getCurrentPreset();
        for (int bank = 0; bank < 16; ++bank)
        {
            PopupMenu sub;
            for (int i = 0; i < 8; ++i)
            {
                const int index = bank * 8 + i;
                sub.addItem (index + 1, String::formatted ("%03d  %s", index + 1, jw::presetName (index)),
                             true, index == current);
            }
            menu.addSubMenu (String::formatted ("BANK %02d — %s", bank + 1, jw::presetCategory (bank * 8)), sub);
        }

        menu.showMenuAsync (PopupMenu::Options().withTargetComponent (browseBtn),
                            [this] (int result)
                            {
                                if (result > 0)
                                {
                                    proc.loadPreset (result - 1);
                                    updatePresetLabel();
                                }
                            });
    }

    void mouseDown (const MouseEvent& e) override
    {
        if (presetLabel.getBounds().contains (e.getPosition()))
            showPresetMenu();
    }

    void paint (Graphics& g) override
    {
        // fond
        g.fillAll (bgDeep());

        ColourGradient glow (accent.withAlpha (0.10f), (float) getWidth() * 0.5f, -120.0f,
                             Colours::transparentBlack, (float) getWidth() * 0.5f, 340.0f, true);
        g.setGradientFill (glow);
        g.fillAll();

        // grille technique discrète
        g.setColour (Colour (0xff0e131c).withAlpha (0.9f));
        for (int x = 0; x < getWidth(); x += 32)
            g.drawVerticalLine (x, 56.0f, 640.0f);
        for (int y = 86; y < getHeight(); y += 32)
            g.drawHorizontalLine (y, 0.0f, (float) getWidth());

        // --- bandeau de titre --------------------------------------
        g.setColour (Colour (0xff070a10));
        g.fillRect (0, 0, getWidth(), 56);

        // logo
        {
            const String logo ("JAWBRQR");
            g.setFont (Font (FontOptions (25.0f).withStyle ("Bold")).withExtraKerningFactor (0.18f));
            const auto logoArea = Rectangle<int> (10, 6, 190, 30);

            g.setColour (accent.withAlpha (0.18f));
            g.drawText (logo, logoArea.translated (0, 1), Justification::centredLeft);
            g.setColour (accent.withAlpha (0.55f));
            g.drawText (logo, logoArea.expanded (1), Justification::centredLeft);
            g.setColour (accent);
            g.drawText (logo, logoArea, Justification::centredLeft);

            g.setFont (Font (FontOptions (8.5f).withStyle ("Bold")).withExtraKerningFactor (0.22f));
            g.setColour (textDim());
            g.drawText ("LEX EDITION   ·   ANALOG BRUTAL BASS ENGINE", 12, 34, 300, 12,
                        Justification::centredLeft);
        }

        // séparateurs
        g.setColour (accent.withAlpha (0.22f));
        g.fillRect (0, 55, getWidth(), 1);
        g.fillRect (0, 85, getWidth(), 1);

        // --- indicateurs à droite ----------------------------------
        drawMeters (g);

        // logo mascotte / mono label
        g.setFont (Font (FontOptions (8.0f).withStyle ("Bold")));
        g.setColour (textFaint());
        g.drawText ("V2.0", 10, 620, 40, 12, Justification::bottomLeft);

        // cadre général
        g.setColour (accent.withAlpha (0.15f));
        g.drawRect (getBounds(), 1);
    }

    void drawMeters (Graphics& g)
    {
        // CPU
        const float cpu = jlimit (0.0f, 1.0f, proc.getCpuLoad() * 100.0f / 100.0f);
        auto cpuArea = Rectangle<int> (816, 18, 62, 8);
        g.setColour (Colour (0xff1a2130));
        g.fillRoundedRectangle (cpuArea.toFloat(), 2.0f);
        const auto col = cpu > 0.8f ? Colour (0xffff3b53) : (cpu > 0.55f ? Colour (0xffffb200) : accent);
        g.setColour (col.withAlpha (0.3f));
        g.fillRoundedRectangle (cpuArea.toFloat().withWidth (cpuArea.getWidth() * cpu).expanded (0.0f, 1.5f), 3.0f);
        g.setColour (col);
        g.fillRoundedRectangle (cpuArea.toFloat().withWidth (jmax (1.0f, cpuArea.getWidth() * cpu)), 2.0f);

        g.setFont (Font (FontOptions (7.5f).withStyle ("Bold")));
        g.setColour (textDim());
        g.drawText ("CPU " + String (roundToInt (proc.getCpuLoad() * 100.0f)) + "%",
                    816, 6, 62, 10, Justification::centred);

        // voix / oscillateurs
        g.setColour (textDim());
        g.drawText ("VOICES " + String (proc.getActiveVoices()) + "/" + String ((int) proc.engine.params[jw::P_POLY]),
                    816, 30, 62, 10, Justification::centredLeft);

        // LED MIDI
        const bool midiOn = proc.getActiveVoices() > 0;
        g.setColour (midiOn ? accent : Colour (0xff232b38));
        if (midiOn)
        {
            g.setColour (accent.withAlpha (0.25f));
            g.fillEllipse (886, 40, 10, 10);
            g.setColour (accent);
        }
        g.fillEllipse (888, 42, 6, 6);
        g.setFont (Font (FontOptions (7.0f).withStyle ("Bold")));
        g.setColour (textFaint());
        g.drawText ("MIDI", 896, 40, 26, 10, Justification::centredLeft);

        // section: nom du thème
        g.setColour (textFaint());
        g.setFont (Font (FontOptions (7.5f).withStyle ("Bold")));
        g.drawText ("THEME", 622, 2, 106, 9, Justification::centredLeft);
        g.drawText ("QUALITY", 734, 2, 78, 9, Justification::centredLeft);
    }

    void resized() override
    {
        // mise en page à taille fixe : le parent applique la transformation
    }

    void timerCallback() override
    {
        // rafraîchissement des indicateurs
        repaint (0, 0, 960, 56);
        repaint (826, 556, 128, 82);

        // v2.1 : la mascotte réagit au JAWBREAKER ET au son réel
        // (avant : JAWBREAKER seul — mascotte figée au CHILL dès que
        // le knob JAWBREAKER était à 0, même en pleine performance).
        {
            const float jaw = proc.uiJawMeter.load();
            const float peak = std::min (0.85f, proc.getPeak() * 1.25f);
            mascot->setIntensity (std::max (jaw * 0.92f, peak));
        }
        mascot->setActive (proc.getActiveVoices() > 0);

        if (currentPage == 3)
        {
            seqPage->syncFromParam();
            // uiStepIndex est maintenant le pas DANS le pattern (-1 = arrêté)
            seqPage->setPlayhead (proc.uiStepIndex.load());
        }

        if (currentPage == 3)
        {
            static int lastLen = -1;
            const int len = (int) proc.apvts.getRawParameterValue ("seq_length")->load();
            if (len != lastLen) { lastLen = len; seqPage->setLength (len); }
        }

        if (++presetPollCounter > 40)
        {
            presetPollCounter = 0;
            updatePresetLabel();
        }

        // sync molette de pitch : retour au centre
        if (! pitchWheel.isMouseButtonDown())
        {
            if (std::abs (pitchWheel.getValue()) > 0.001)
            {
                pitchWheel.setValue (0.0, dontSendNotification);
                proc.engine.bendSemis = 0.0f;
            }
        }
    }

    NeonTabBar tabs;

private:
    JawbrqrProcessor& proc;
    std::unique_ptr<SynthPage> synthPage;
    std::unique_ptr<ModPage> modPage;
    std::unique_ptr<FxPage> fxPage;
    std::unique_ptr<SeqPage> seqPage;

    TextButton prevBtn, nextBtn, browseBtn, initBtn, panicBtn;
    Label presetLabel, categoryLabel;
    ComboBox themeBox, qualityBox;
    Slider pitchWheel, modWheel;
    std::unique_ptr<MidiKeyboardComponent> keyboard;
    std::unique_ptr<MascotComponent> mascot;

    Colour accent;
    int currentPage = 0;
    int presetPollCounter = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Root)
};

//==================================================================
// ÉDITEUR
//==================================================================
JawbrqrEditor::JawbrqrEditor (JawbrqrProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setLookAndFeel (&lnf);
    root = std::make_unique<Root> (proc);
    addAndMakeVisible (*root);

    setSize (960, 640);
    setResizable (true, true);
    getConstrainer()->setFixedAspectRatio (960.0 / 640.0);
    setResizeLimits (768, 512, 1920, 1280);

    tooltip.setLookAndFeel (&lnf);
    startTimerHz (10);
}

JawbrqrEditor::~JawbrqrEditor()
{
    proc.editorOpen = false;
    setLookAndFeel (nullptr);
}

void JawbrqrEditor::paint (Graphics& g)
{
    g.fillAll (bgDeep());
}

void JawbrqrEditor::paintOverChildren (Graphics& g)
{
    // liseré extérieur
    g.setColour (Colour (0xff10151e));
    g.drawRect (getLocalBounds(), 2);
}

void JawbrqrEditor::resized()
{
    const float scale = jmin ((float) getWidth() / 960.0f, (float) getHeight() / 640.0f);
    root->setTransform (AffineTransform::scale (scale));
    root->setBounds (0, 0, 960, 640);

    // centre l'interface dans la fenêtre
    const float offsetX = ((float) getWidth() - 960.0f * scale) * 0.5f;
    const float offsetY = ((float) getHeight() - 640.0f * scale) * 0.5f;
    root->setTopLeftPosition (roundToInt (offsetX), roundToInt (offsetY));
}

void JawbrqrEditor::timerCallback()
{
    // rien : le Root se met à jour lui-même
}

