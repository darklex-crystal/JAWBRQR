/*
    JAWBRQR — LEX EDITION
    Fichier : JawbrqrPresets.h
    Rôle    : banque de 128 presets (16 banques de 8).
              Les noms et les familles proviennent de la liste historique
              récupérée du cahier des charges. Les réglages, eux, sont
              construits par gabarit de banque + variation déterministe,
              afin que chaque preset soit réellement distinct.
*/

#pragma once

#include "JawbrqrEngine.h"

namespace jw
{

struct PresetInfo
{
    const char* name;
    const char* category;
};

inline const PresetInfo* presetTable() noexcept
{
    static const PresetInfo t[128] =
    {
        // BANQUE 01 — SUB BASS
        { "DEEP CORE",      "SUB BASS" },  { "BLACK HOLE",     "SUB BASS" },
        { "EARTHQUAKE",     "SUB BASS" },  { "SUB ZERO",       "SUB BASS" },
        { "VELVET LOW",     "SUB BASS" },  { "PRESSURE",       "SUB BASS" },
        { "ABYSS",          "SUB BASS" },  { "GRAVITY",        "SUB BASS" },
        // BANQUE 02 — ANALOG BASS
        { "OLD VOLTAGE",    "ANALOG BASS" }, { "FAT TRANSISTOR", "ANALOG BASS" },
        { "RUBBER SOUL",    "ANALOG BASS" }, { "BROKEN CIRCUIT", "ANALOG BASS" },
        { "VELVET SAW",     "ANALOG BASS" }, { "SQUARE DADDY",   "ANALOG BASS" },
        { "DIRTY CAPACITOR","ANALOG BASS" }, { "RETRO MACHINE",  "ANALOG BASS" },
        // BANQUE 03 — ACID
        { "ACID INJECTION", "ACID" }, { "CORROSIVE",      "ACID" },
        { "LIQUID METAL",   "ACID" }, { "TOXIC WASTE",    "ACID" },
        { "RADIOACTIVE",    "ACID" }, { "CHEMICAL BURN",  "ACID" },
        { "MELTING POINT",  "ACID" }, { "ACID OVERDOSE",  "ACID" },
        // BANQUE 04 — TECHNO
        { "CONCRETE",       "TECHNO" }, { "UNDERGROUND",   "TECHNO" },
        { "BUNKER",         "TECHNO" }, { "HYPNOTIC LOOP", "TECHNO" },
        { "BERLIN NIGHT",   "TECHNO" }, { "STEEL FLOOR",   "TECHNO" },
        { "RUMBLE CITY",    "TECHNO" }, { "WAREHOUSE",     "TECHNO" },
        // BANQUE 05 — PSYTRANCE
        { "ROLLING STONE",  "PSYTRANCE" }, { "ALIEN DNA",    "PSYTRANCE" },
        { "FOREST SPIRIT",  "PSYTRANCE" }, { "QUANTUM",      "PSYTRANCE" },
        { "GOA SUNRISE",    "PSYTRANCE" }, { "HYPERSPACE",   "PSYTRANCE" },
        { "DARK MATTER",    "PSYTRANCE" }, { "PSYCHEDELIC",  "PSYTRANCE" },
        // BANQUE 06 — REESE
        { "CLASSIC REESE",  "REESE" }, { "MASSIVE CLOUD", "REESE" },
        { "BLACK SMOKE",    "REESE" }, { "RAZOR WIRE",    "REESE" },
        { "MUTANT",         "REESE" }, { "NIGHT CRAWLER", "REESE" },
        { "TURBINE",        "REESE" }, { "REESE MONSTER", "REESE" },
        // BANQUE 07 — NEURO
        { "NEURAL DAMAGE",  "NEURO" }, { "SYNAPSE",       "NEURO" },
        { "CYBORG",         "NEURO" }, { "BRAINWASH",     "NEURO" },
        { "PARASITE",       "NEURO" }, { "BIOHAZARD",     "NEURO" },
        { "ALIEN LANGUAGE", "NEURO" }, { "NEURO SURGERY", "NEURO" },
        // BANQUE 08 — DUBSTEP
        { "WOBBLE KING",    "DUBSTEP" }, { "FILTHY ANIMAL", "DUBSTEP" },
        { "ROBOT VOMIT",    "DUBSTEP" }, { "LASER CANNON",  "DUBSTEP" },
        { "SWAMP THING",    "DUBSTEP" }, { "MECHANICAL JAW","DUBSTEP" },
        { "BASS CANNIBAL",  "DUBSTEP" }, { "DROP THE BEAST","DUBSTEP" },
        // BANQUE 09 — DRUM & BASS
        { "JUNGLE ROOTS",   "DRUM & BASS" }, { "LIQUID DREAM",   "DRUM & BASS" },
        { "JUMP UP",        "DRUM & BASS" }, { "ROLLING THUNDER","DRUM & BASS" },
        { "BAD SIGNAL",     "DRUM & BASS" }, { "SPEED FREAK",    "DRUM & BASS" },
        { "DARK ROLLER",    "DRUM & BASS" }, { "BREAK SCIENCE",  "DRUM & BASS" },
        // BANQUE 10 — INDUSTRIAL
        { "RUSTY ENGINE",   "INDUSTRIAL" }, { "FACTORY RESET",  "INDUSTRIAL" },
        { "SCRAP METAL",    "INDUSTRIAL" }, { "HIGH VOLTAGE",   "INDUSTRIAL" },
        { "OIL LEAK",       "INDUSTRIAL" }, { "CHAINSAW",       "INDUSTRIAL" },
        { "NUCLEAR PLANT",  "INDUSTRIAL" }, { "MACHINE REVOLT", "INDUSTRIAL" },
        // BANQUE 11 — HARDCORE
        { "HARD IMPACT",    "HARDCORE" }, { "GABBER BASS",     "HARDCORE" },
        { "FRENCHCORE",     "HARDCORE" }, { "TERROR DRIVE",    "HARDCORE" },
        { "RAW POWER",      "HARDCORE" }, { "DISTORTION WAR",  "HARDCORE" },
        { "INDUSTRIAL DEMON","HARDCORE" },{ "TOTAL DESTRUCTION","HARDCORE" },
        // BANQUE 12 — TRAP & 808
        { "CLEAN 808",      "TRAP & 808" }, { "DIRTY 808",     "TRAP & 808" },
        { "SLIDING KING",   "TRAP & 808" }, { "TRAP HOUSE",    "TRAP & 808" },
        { "BROKEN SPEAKER", "TRAP & 808" }, { "LOW RIDER",     "TRAP & 808" },
        { "DRILL MACHINE",  "TRAP & 808" }, { "STREET VIOLENCE","TRAP & 808" },
        // BANQUE 13 — ELECTRO
        { "ELECTRIC FUNK",  "ELECTRO" }, { "DISCO VOLT",     "ELECTRO" },
        { "ARCADE BASS",    "ELECTRO" }, { "DIGITAL LOVE",   "ELECTRO" },
        { "SYNTH RIDER",    "ELECTRO" }, { "SPACE INVASION", "ELECTRO" },
        { "FUNKY ROBOT",    "ELECTRO" }, { "ELECTRO SHOCK",  "ELECTRO" },
        // BANQUE 14 — DARK & CINEMATIC
        { "THE VOID",       "DARK & CINEMATIC" }, { "DEAD PLANET",   "DARK & CINEMATIC" },
        { "BLACK SUN",      "DARK & CINEMATIC" }, { "NIGHTMARE",     "DARK & CINEMATIC" },
        { "LOST SIGNAL",    "DARK & CINEMATIC" }, { "APOCALYPSE",    "DARK & CINEMATIC" },
        { "DARK HORIZON",   "DARK & CINEMATIC" }, { "END OF TIME",   "DARK & CINEMATIC" },
        // BANQUE 15 — KICKS & PERCUSSION
        { "DEEP KICK",      "KICKS" }, { "TECHNO HAMMER", "KICKS" },
        { "ACID KICK",      "KICKS" }, { "HARDCORE KICK", "KICKS" },
        { "INDUSTRIAL HIT", "KICKS" }, { "LASER TOM",     "KICKS" },
        { "NOISE SNARE",    "KICKS" }, { "CINEMATIC BOOM","KICKS" },
        // BANQUE 16 — LEX SIGNATURE
        { "JAWBRQR",        "LEX SIGNATURE" }, { "LEX DNA",          "LEX SIGNATURE" },
        { "NO RULES",       "LEX SIGNATURE" }, { "FUCK THE LIMITS",  "LEX SIGNATURE" },
        { "BEAUTIFUL CHAOS","LEX SIGNATURE" }, { "DIGITAL ANARCHY",  "LEX SIGNATURE" },
        { "BRUTAL INSTINCT","LEX SIGNATURE" }, { "THE LAST BOSS",    "LEX SIGNATURE" }
    };
    return t;
}

inline int numPresets() noexcept { return 128; }

//------------------------------------------------------------------
// Construction d'un preset
//------------------------------------------------------------------
inline void applyInitPreset (Params& p)
{
    p.reset();
    // État d'initialisation : une basse analogique simple mais jouable
    p[P_OSC1_WAVE] = (float) W_SAW;
    p[P_OSC1_LEVEL] = 0.75f;
    p[P_OSC2_WAVE] = (float) W_SAW;
    p[P_OSC2_LEVEL] = 0.45f;
    p[P_OSC2_DETUNE] = 9.0f;
    p[P_SUB_LEVEL] = 0.55f;
    p[P_FLTA_TYPE] = (float) F_LP24;
    p[P_FLTA_CUTOFF] = 380.0f;
    p[P_FLTA_RES] = 0.25f;
    p[P_AMP_A] = 0.002f; p[P_AMP_D] = 0.7f; p[P_AMP_S] = 0.85f; p[P_AMP_R] = 0.18f;
    p[P_FENV_D] = 0.35f; p[P_FENV_S] = 0.12f;
    p[P_VOICE_MODE] = 0.0f;
    p[P_GLIDE] = 0.015f;
    p[P_EQ_ON] = 1.0f;
    // macros par défaut
    p[P_MOD5_SRC] = (float) MS_MACRO1; p[P_MOD5_DST] = (float) MD_JAW;      p[P_MOD5_AMT] = 0.0f;
    p[P_MOD6_SRC] = (float) MS_MACRO2; p[P_MOD6_DST] = (float) MD_FILTA_CUT; p[P_MOD6_AMT] = 0.0f;
    p[P_MOD7_SRC] = (float) MS_MACRO3; p[P_MOD7_DST] = (float) MD_DIST;     p[P_MOD7_AMT] = 0.0f;
    p[P_MOD8_SRC] = (float) MS_MACRO4; p[P_MOD8_DST] = (float) MD_REVERBMIX; p[P_MOD8_AMT] = 0.0f;
}

inline void applyPreset (int index, Params& p)
{
    index = ((index % 128) + 128) % 128;
    applyInitPreset (p);

    const int bank = index / 8;
    const int var  = index % 8;
    Rng rng ((uint32_t) (0x9E3779B9u * (uint32_t) (index + 7)));
    auto rv = [&rng] (float lo, float hi) { return lo + (hi - lo) * rng.uni(); };

    //--- gabarits par banque --------------------------------------
    switch (bank)
    {
        case 0: // SUB BASS
            p[P_OSC1_WAVE] = (float) (var == 4 ? W_TRI : W_SINE);
            p[P_OSC1_LEVEL] = 0.55f;
            p[P_OSC2_LEVEL] = 0.0f;
            p[P_OSC3_LEVEL] = 0.0f;
            p[P_SUB_LEVEL] = var == 0 ? 1.0f : 0.85f;
            p[P_SUB_OCT] = 1.0f;
            p[P_FLTA_CUTOFF] = 140.0f + var * 40.0f;
            p[P_FLTA_RES] = 0.12f;
            p[P_FLTA_ENV] = 0.15f;
            p[P_AMP_A] = 0.004f; p[P_AMP_D] = 3.5f; p[P_AMP_S] = 0.9f; p[P_AMP_R] = 0.45f;
            p[P_FENV_D] = 0.5f;
            p[P_GLIDE] = 0.02f + var * 0.015f;
            if (var == 2) { p[P_LFO1_RATE] = 0.6f; p[P_MOD2_SRC] = (float) MS_LFO1; p[P_MOD2_DST] = (float) MD_SUB; p[P_MOD2_AMT] = 0.35f; }
            if (var == 3) { p[P_OSC2_WAVE] = (float) W_PULSE; p[P_OSC2_LEVEL] = 0.0f; p[P_FM_AMOUNT] = 0.25f; }
            if (var == 1) { p[P_PITCH_ENV] = -12.0f; p[P_MENV_D] = 0.9f; }
            if (var == 7) { p[P_SC_MODE] = 1.0f; p[P_SC_AMOUNT] = 0.85f; p[P_SC_RELEASE] = 0.22f; }
            if (var == 5) { p[P_PUNCH_AMOUNT] = 0.45f; p[P_PUNCH_TONE] = 0.3f; p[P_COMP_ON] = 1.0f; }
            break;

        case 1: // ANALOG BASS
            p[P_OSC1_WAVE] = (float) (var == 5 ? W_PULSE : W_SAW);
            p[P_OSC1_LEVEL] = 0.8f;
            p[P_OSC2_WAVE] = (float) (var == 5 ? W_PULSE : W_SAW);
            p[P_OSC2_LEVEL] = 0.6f;
            p[P_OSC2_DETUNE] = 6.0f + var * 3.0f;
            p[P_OSC3_LEVEL] = var >= 5 ? 0.35f : 0.0f;
            p[P_OSC3_OCT] = -1.0f;
            p[P_SUB_LEVEL] = 0.4f;
            p[P_FLTA_CUTOFF] = 260.0f + var * 130.0f;
            p[P_FLTA_RES] = 0.18f + var * 0.05f;
            p[P_FLTA_ENV] = 0.45f;
            p[P_FLTA_DRIVE] = 0.25f + var * 0.05f;
            p[P_FLTB_TYPE] = (float) F_LP12; p[P_FLTB_CUTOFF] = 1800.0f;
            p[P_UNISON] = 1.0f + std::min (3, var / 3) * 2.0f;
            p[P_UNI_DETUNE] = 0.18f;
            p[P_AMP_D] = 0.8f; p[P_AMP_S] = 0.7f; p[P_AMP_R] = 0.25f;
            if (var == 3) { p[P_OSC1_DETUNE] = rv (-30.0f, 30.0f); p[P_OSC2_DETUNE] = rv (-30.0f, 30.0f); p[P_LFO2_RATE] = 0.3f; p[P_MOD1_SRC] = (float) MS_LFO2; p[P_MOD1_DST] = (float) MD_PITCH; p[P_MOD1_AMT] = 0.02f; }
            if (var == 6) { p[P_DIST_ON] = 1.0f; p[P_DIST_DRIVE] = 0.45f; p[P_DIST_MIX] = 0.4f; }
            if (var == 7) { p[P_ARP_MODE] = 1.0f; p[P_ARP_RATE] = 5.0f; p[P_ARP_OCTAVES] = 2.0f; }
            break;

        case 2: // ACID
            p[P_OSC1_WAVE] = (float) W_SAW;
            p[P_OSC1_LEVEL] = 0.9f;
            p[P_OSC2_LEVEL] = 0.0f;
            p[P_OSC3_LEVEL] = 0.0f;
            p[P_SUB_LEVEL] = 0.25f;
            p[P_FLTA_TYPE] = (float) F_LP24;
            p[P_FLTA_CUTOFF] = 180.0f + var * 90.0f;
            p[P_FLTA_RES] = 0.72f + var * 0.03f;
            p[P_FLTA_ENV] = 0.62f;
            p[P_FLTA_DRIVE] = 0.35f;
            p[P_FENV_A] = 0.001f; p[P_FENV_D] = 0.16f + var * 0.03f; p[P_FENV_S] = 0.0f;
            p[P_AMP_A] = 0.001f; p[P_AMP_D] = 0.35f; p[P_AMP_S] = 0.55f; p[P_AMP_R] = 0.08f;
            p[P_GLIDE] = 0.06f;
            p[P_ACID_MODE] = 1.0f;
            p[P_ARP_MODE] = 1.0f; p[P_ARP_RATE] = 5.0f; p[P_ARP_GATE] = 0.45f; p[P_ARP_OCTAVES] = var >= 4 ? 2.0f : 1.0f;
            p[P_JAW_AMOUNT] = 0.12f + var * 0.09f;
            p[P_DIST_ON] = var >= 3 ? 1.0f : 0.0f;
            p[P_DIST_DRIVE] = 0.4f;
            if (var == 3) { p[P_BIT_ON] = 1.0f; p[P_BIT_BITS] = 8.0f; p[P_BIT_DOWN] = 3.0f; }
            if (var == 4) { p[P_LFO2_SYNC] = 1.0f; p[P_LFO2_DIV] = 5.0f; p[P_MOD1_SRC] = (float) MS_LFO2; p[P_MOD1_DST] = (float) MD_FILTA_CUT; p[P_MOD1_AMT] = 0.35f; }
            if (var == 7) { p[P_ARP_MODE] = 2.0f; p[P_SEQ_LENGTH] = 64.0f; }
            if (var == 2) { p[P_GLIDE] = 0.14f; p[P_ARP_MODE] = 2.0f; }
            break;

        case 3: // TECHNO
            p[P_OSC1_WAVE] = (float) W_SAW;
            p[P_OSC2_WAVE] = (float) W_PULSE;
            p[P_OSC1_LEVEL] = 0.7f; p[P_OSC2_LEVEL] = 0.35f;
            p[P_SUB_LEVEL] = 0.6f;
            p[P_FLTA_CUTOFF] = 220.0f + var * 60.0f;
            p[P_FLTA_RES] = 0.3f;
            p[P_FLTA_ENV] = 0.3f;
            p[P_AMP_A] = 0.001f; p[P_AMP_D] = 0.45f; p[P_AMP_S] = 0.6f; p[P_AMP_R] = 0.1f;
            p[P_PUNCH_AMOUNT] = 0.35f;
            p[P_COMP_ON] = 1.0f; p[P_COMP_THRESH] = -16.0f; p[P_COMP_RATIO] = 5.0f;
            p[P_ARP_MODE] = var == 7 ? 2.0f : (var == 3 ? 1.0f : 0.0f);
            p[P_ARP_RATE] = 5.0f;
            p[P_EQ_ON] = 1.0f; p[P_EQ_LOW] = 2.5f;
            if (var == 1) { p[P_LFO2_SYNC] = 1.0f; p[P_LFO2_DIV] = 5.0f; p[P_MOD1_SRC] = (float) MS_LFO2; p[P_MOD1_DST] = (float) MD_FILTA_CUT; p[P_MOD1_AMT] = 0.3f; }
            if (var == 4) { p[P_DELAY_ON] = 1.0f; p[P_DELAY_MIX] = 0.3f; p[P_REVERB_ON] = 1.0f; p[P_REVERB_MIX] = 0.3f; }
            if (var == 5) { p[P_FLTA_DRIVE] = 0.7f; p[P_DIST_ON] = 1.0f; }
            if (var == 6) { p[P_PUNCH_AMOUNT] = 0.75f; p[P_PUNCH_TONE] = 0.8f; }
            if (var == 0) { p[P_SC_MODE] = 1.0f; p[P_SC_AMOUNT] = 0.8f; }
            break;

        case 4: // PSYTRANCE
            p[P_OSC1_WAVE] = (float) W_SAW;
            p[P_OSC1_LEVEL] = 0.85f;
            p[P_OSC2_WAVE] = (float) W_SAW;
            p[P_OSC2_LEVEL] = 0.5f;
            p[P_OSC2_DETUNE] = 12.0f;
            p[P_SUB_LEVEL] = 0.45f;
            p[P_FLTA_CUTOFF] = 320.0f + var * 80.0f;
            p[P_FLTA_RES] = 0.35f;
            p[P_FLTA_ENV] = 0.5f;
            p[P_FENV_D] = 0.2f; p[P_FENV_S] = 0.05f;
            p[P_AMP_A] = 0.001f; p[P_AMP_D] = 0.5f; p[P_AMP_S] = 0.7f; p[P_AMP_R] = 0.12f;
            p[P_ARP_MODE] = 2.0f; p[P_ARP_RATE] = 6.0f; p[P_ARP_GATE] = 0.4f;
            p[P_DELAY_ON] = 1.0f; p[P_DELAY_MIX] = 0.2f;
            p[P_LFO2_SYNC] = 1.0f; p[P_LFO2_DIV] = 5.0f;
            p[P_MOD1_SRC] = (float) MS_LFO2; p[P_MOD1_DST] = (float) MD_FILTA_CUT; p[P_MOD1_AMT] = 0.28f;
            if (var == 1) { p[P_FM_AMOUNT] = 0.35f; p[P_RING_AMOUNT] = 0.2f; }
            if (var == 3) { p[P_PUNCH_AMOUNT] = 0.9f; p[P_PUNCH_DECAY] = 0.03f; }
            if (var == 7) { p[P_ARP_MODE] = 3.0f; p[P_ARP_OCTAVES] = 3.0f; }
            if (var == 6) { p[P_JAW_AMOUNT] = 0.45f; p[P_BIT_ON] = 1.0f; p[P_BIT_BITS] = 10.0f; }
            break;

        case 5: // REESE
            p[P_OSC1_WAVE] = (float) W_SAW;
            p[P_OSC2_WAVE] = (float) W_SAW;
            p[P_OSC1_LEVEL] = 0.7f; p[P_OSC2_LEVEL] = 0.7f;
            p[P_OSC1_DETUNE] = -18.0f; p[P_OSC2_DETUNE] = 18.0f;
            p[P_UNISON] = 2.0f + (float) (var % 4);
            p[P_UNI_DETUNE] = 0.35f + var * 0.05f;
            p[P_UNI_SPREAD] = 0.7f;
            p[P_SUB_LEVEL] = 0.5f;
            p[P_FLTA_TYPE] = (float) F_LP24;
            p[P_FLTA_CUTOFF] = 480.0f + var * 120.0f;
            p[P_FLTA_RES] = 0.25f;
            p[P_FLTB_TYPE] = (float) F_LP12;
            p[P_FLTB_CUTOFF] = 2400.0f;
            p[P_AMP_D] = 1.2f; p[P_AMP_S] = 0.85f;
            p[P_LFO1_RATE] = 0.18f + var * 0.06f;
            p[P_MOD1_SRC] = (float) MS_LFO1; p[P_MOD1_DST] = (float) MD_FILTA_CUT; p[P_MOD1_AMT] = 0.22f;
            p[P_EQ_ON] = 1.0f;
            if (var == 2) { p[P_JAW_AMOUNT] = 0.3f; }
            if (var == 4) { p[P_PHASER_ON] = 1.0f; p[P_PHASER_MIX] = 0.35f; }
            if (var == 6) { p[P_PHASER_ON] = 1.0f; p[P_PHASER_RATE] = 0.15f; p[P_LFO1_RATE] = 0.1f; }
            if (var == 7) { p[P_DIST_ON] = 1.0f; p[P_DIST_DRIVE] = 0.5f; p[P_JAW_AMOUNT] = 0.4f; }
            if (var == 3) { p[P_FLTA_RES] = 0.6f; p[P_FLTB_CUTOFF] = 6000.0f; }
            break;

        case 6: // NEURO
            p[P_OSC1_WAVE] = (float) W_SAW;
            p[P_OSC2_WAVE] = (float) W_SINE;
            p[P_OSC1_LEVEL] = 0.75f; p[P_OSC2_LEVEL] = 0.6f;
            p[P_FM_AMOUNT] = 0.35f + var * 0.07f;
            p[P_RING_AMOUNT] = 0.15f + var * 0.05f;
            p[P_SUB_LEVEL] = 0.45f;
            p[P_FLTA_CUTOFF] = 700.0f + var * 200.0f;
            p[P_FLTA_RES] = 0.45f;
            p[P_FLTB_TYPE] = (float) F_BP12;
            p[P_FLTB_CUTOFF] = 1500.0f + var * 400.0f;
            p[P_ROUTING] = (float) (var % 3);
            p[P_JAW_AMOUNT] = 0.35f + var * 0.06f;
            p[P_JAW_FOLD] = 0.5f;
            p[P_LFO2_SYNC] = 1.0f; p[P_LFO2_DIV] = 4.0f + (float) (var % 3);
            p[P_MOD1_SRC] = (float) MS_LFO2; p[P_MOD1_DST] = (float) MD_JAW;
            p[P_MOD1_AMT] = 0.25f;
            p[P_MOD2_SRC] = (float) MS_LFO1; p[P_MOD2_DST] = (float) MD_FILTA_CUT; p[P_MOD2_AMT] = 0.3f;
            p[P_ARP_MODE] = var >= 4 ? 2.0f : 0.0f;
            p[P_ARP_RATE] = 5.0f;
            p[P_COMP_ON] = 1.0f; p[P_COMP_THRESH] = -18.0f;
            break;

        case 7: // DUBSTEP
            p[P_OSC1_WAVE] = (float) W_SAW;
            p[P_OSC2_WAVE] = (float) (var == 2 ? W_SINE : W_PULSE);
            p[P_OSC1_LEVEL] = 0.8f; p[P_OSC2_LEVEL] = 0.4f;
            p[P_SUB_LEVEL] = 0.7f;
            p[P_FLTA_CUTOFF] = 300.0f + var * 150.0f;
            p[P_FLTA_RES] = 0.5f;
            p[P_LFO2_SYNC] = 1.0f;
            p[P_LFO2_DIV] = var < 4 ? 5.0f : 6.0f;
            p[P_LFO2_SHAPE] = (float) L_TRI;
            p[P_MOD1_SRC] = (float) MS_LFO2; p[P_MOD1_DST] = (float) MD_FILTA_CUT; p[P_MOD1_AMT] = 0.55f;
            p[P_MOD2_SRC] = (float) MS_LFO2; p[P_MOD2_DST] = (float) MD_JAW; p[P_MOD2_AMT] = 0.3f;
            p[P_JAW_AMOUNT] = 0.4f + var * 0.07f;
            p[P_JAW_FOLD] = 0.6f;
            p[P_AMP_D] = 0.8f; p[P_AMP_S] = 0.9f;
            if (var == 2) { p[P_FM_AMOUNT] = 0.6f; p[P_BIT_ON] = 1.0f; p[P_BIT_BITS] = 6.0f; p[P_BIT_DOWN] = 4.0f; }
            if (var == 3) { p[P_MOD1_DST] = (float) MD_PITCH; p[P_MOD1_AMT] = 0.12f; p[P_LFO2_DIV] = 7.0f; }
            if (var == 6) { p[P_JAW_FOLD] = 0.95f; p[P_JAW_AMOUNT] = 0.85f; }
            if (var == 7) { p[P_ARP_MODE] = 2.0f; p[P_ARP_RATE] = 6.0f; p[P_ARP_GATE] = 0.3f; }
            break;

        case 8: // DRUM & BASS
            p[P_OSC1_WAVE] = (float) W_SAW;
            p[P_OSC2_WAVE] = (float) W_TRI;
            p[P_OSC1_LEVEL] = 0.75f; p[P_OSC2_LEVEL] = 0.4f;
            p[P_SUB_LEVEL] = 0.65f;
            p[P_FLTA_CUTOFF] = 260.0f + var * 90.0f;
            p[P_FLTA_RES] = 0.35f;
            p[P_FLTA_ENV] = 0.55f;
            p[P_AMP_A] = 0.001f; p[P_AMP_D] = 0.3f; p[P_AMP_S] = 0.5f; p[P_AMP_R] = 0.08f;
            p[P_ARP_MODE] = var >= 4 ? 2.0f : 0.0f;
            p[P_ARP_RATE] = 6.0f; p[P_ARP_GATE] = 0.35f;
            p[P_COMP_ON] = 1.0f; p[P_COMP_THRESH] = -15.0f; p[P_COMP_RATIO] = 6.0f;
            if (var == 1) { p[P_PHASER_ON] = 1.0f; p[P_PHASER_MIX] = 0.25f; }
            if (var == 4) { p[P_BIT_ON] = 1.0f; p[P_BIT_BITS] = 7.0f; }
            if (var == 5) { p[P_PUNCH_AMOUNT] = 0.8f; p[P_PUNCH_DECAY] = 0.04f; }
            if (var == 7) { p[P_ARP_RATE] = 7.0f; p[P_ARP_SWING] = 0.2f; }
            break;

        case 9: // INDUSTRIAL
            p[P_OSC1_WAVE] = (float) W_PULSE;
            p[P_OSC2_WAVE] = (float) W_NOISE;
            p[P_OSC1_LEVEL] = 0.7f; p[P_OSC2_LEVEL] = 0.15f;
            p[P_NOISE_LEVEL] = 0.1f;
            p[P_RING_AMOUNT] = 0.3f;
            p[P_SUB_LEVEL] = 0.5f;
            p[P_FLTA_TYPE] = (float) F_BP12;
            p[P_FLTA_CUTOFF] = 450.0f + var * 180.0f;
            p[P_FLTA_RES] = 0.55f;
            p[P_FLTA_DRIVE] = 0.6f;
            p[P_BIT_ON] = var >= 3 ? 1.0f : 0.0f;
            p[P_BIT_BITS] = 6.0f; p[P_BIT_DOWN] = 2.0f;
            p[P_JAW_AMOUNT] = 0.45f + var * 0.05f;
            p[P_JAW_FOLD] = 0.7f;
            p[P_LFO2_SHAPE] = (float) L_SH;
            p[P_LFO2_SYNC] = 1.0f; p[P_LFO2_DIV] = 5.0f;
            p[P_MOD1_SRC] = (float) MS_LFO2; p[P_MOD1_DST] = (float) MD_JAW; p[P_MOD1_AMT] = 0.3f;
            if (var == 0) { p[P_LFO1_RATE] = 0.2f; p[P_MOD2_SRC] = (float) MS_LFO1; p[P_MOD2_DST] = (float) MD_PITCH; p[P_MOD2_AMT] = 0.05f; }
            if (var == 2) { p[P_RING_AMOUNT] = 0.75f; p[P_OSC2_WAVE] = (float) W_SINE; }
            if (var == 4) { p[P_MOD2_SRC] = (float) MS_LFO1; p[P_MOD2_DST] = (float) MD_PITCH; p[P_MOD2_AMT] = 0.06f; p[P_LFO1_RATE] = 0.5f; }
            if (var == 7) { p[P_ARP_MODE] = 2.0f; p[P_ARP_RATE] = 5.0f; p[P_ARP_SWING] = 0.4f; }
            break;

        case 10: // HARDCORE
            p[P_OSC1_WAVE] = (float) W_SAW;
            p[P_OSC2_WAVE] = (float) W_SAW;
            p[P_OSC1_LEVEL] = 0.85f; p[P_OSC2_LEVEL] = 0.55f;
            p[P_OSC2_DETUNE] = 22.0f;
            p[P_SUB_LEVEL] = 0.55f;
            p[P_FLTA_CUTOFF] = 400.0f + var * 150.0f;
            p[P_FLTA_RES] = 0.4f;
            p[P_FLTA_DRIVE] = 0.75f;
            p[P_DIST_ON] = 1.0f; p[P_DIST_DRIVE] = 0.6f + var * 0.04f; p[P_DIST_MIX] = 0.7f;
            p[P_JAW_AMOUNT] = 0.55f + var * 0.05f;
            p[P_JAW_FOLD] = 0.75f;
            p[P_AMP_A] = 0.0008f; p[P_AMP_D] = 0.4f; p[P_AMP_S] = 0.75f; p[P_AMP_R] = 0.12f;
            p[P_COMP_ON] = 1.0f; p[P_COMP_THRESH] = -20.0f; p[P_COMP_RATIO] = 8.0f; p[P_COMP_MAKEUP] = 4.0f;
            p[P_SUB_PROTECT] = 1.0f;
            if (var == 5) { p[P_JAW_FOLD] = 0.95f; p[P_DIST_DRIVE] = 0.9f; }
            if (var == 6) { p[P_RING_AMOUNT] = 0.4f; p[P_BIT_ON] = 1.0f; }
            if (var == 2) { p[P_ARP_MODE] = 2.0f; p[P_ARP_RATE] = 5.0f; }
            break;

        case 11: // TRAP & 808
            p[P_OSC1_WAVE] = (float) W_SINE;
            p[P_OSC1_LEVEL] = 0.9f;
            p[P_OSC2_LEVEL] = var >= 1 ? 0.25f : 0.0f;
            p[P_OSC2_WAVE] = (float) W_TRI;
            p[P_SUB_LEVEL] = 0.5f;
            p[P_FLTA_CUTOFF] = 180.0f + var * 50.0f;
            p[P_FLTA_RES] = 0.1f;
            p[P_AMP_A] = 0.002f; p[P_AMP_D] = 2.5f; p[P_AMP_S] = 0.6f; p[P_AMP_R] = 0.6f;
            p[P_VOICE_MODE] = 0.0f;
            p[P_GLIDE] = 0.05f + var * 0.03f;
            p[P_PUNCH_AMOUNT] = 0.25f;
            if (var == 1 || var == 4) { p[P_DIST_ON] = 1.0f; p[P_DIST_DRIVE] = 0.5f; p[P_JAW_AMOUNT] = 0.3f; }
            if (var == 0) { p[P_JAW_AMOUNT] = 0.0f; p[P_DIST_ON] = 0.0f; }
            if (var == 2) { p[P_GLIDE] = 0.18f; p[P_AMP_D] = 3.5f; }
            if (var == 6) { p[P_GLIDE] = 0.3f; p[P_OSC1_OCT] = -1.0f; }
            if (var == 7) { p[P_ARP_MODE] = 2.0f; p[P_ARP_RATE] = 5.0f; p[P_ARP_GATE] = 0.5f; }
            break;

        case 12: // ELECTRO
            p[P_OSC1_WAVE] = (float) (var % 2 ? W_PULSE : W_SAW);
            p[P_OSC2_WAVE] = (float) (var % 2 ? W_SAW : W_PULSE);
            p[P_OSC1_LEVEL] = 0.8f; p[P_OSC2_LEVEL] = 0.45f;
            p[P_SUB_LEVEL] = 0.55f;
            p[P_FLTA_CUTOFF] = 380.0f + var * 120.0f;
            p[P_FLTA_RES] = 0.3f;
            p[P_FLTA_ENV] = 0.5f;
            p[P_FENV_D] = 0.25f;
            p[P_AMP_A] = 0.001f; p[P_AMP_D] = 0.5f; p[P_AMP_S] = 0.6f; p[P_AMP_R] = 0.15f;
            p[P_ARP_MODE] = (var == 1 || var == 5 || var == 6) ? 1.0f : 0.0f;
            p[P_ARP_RATE] = 5.0f; p[P_ARP_OCTAVES] = 2.0f;
            p[P_CHORUS_ON] = var >= 3 ? 1.0f : 0.0f;
            p[P_CHORUS_MIX] = 0.3f;
            if (var == 3) { p[P_FM_AMOUNT] = 0.3f; }
            if (var == 7) { p[P_FLTA_RES] = 0.75f; p[P_JAW_AMOUNT] = 0.4f; }
            break;

        case 13: // DARK & CINEMATIC
            p[P_OSC1_WAVE] = (float) W_SAW;
            p[P_OSC2_WAVE] = (float) W_TRI;
            p[P_OSC1_LEVEL] = 0.65f; p[P_OSC2_LEVEL] = 0.5f;
            p[P_OSC2_OCT] = -1.0f;
            p[P_SUB_LEVEL] = 0.8f;
            p[P_FLTA_TYPE] = (float) (var % 2 ? F_LP24 : F_LP12);
            p[P_FLTA_CUTOFF] = 200.0f + var * 70.0f;
            p[P_FLTA_RES] = 0.3f;
            p[P_AMP_A] = var == 6 ? 1.2f : 0.05f;
            p[P_AMP_D] = 4.0f; p[P_AMP_S] = 0.95f; p[P_AMP_R] = 2.5f;
            p[P_REVERB_ON] = 1.0f; p[P_REVERB_MIX] = 0.35f + var * 0.04f; p[P_REVERB_SIZE] = 0.85f;
            p[P_DELAY_ON] = var >= 4 ? 1.0f : 0.0f;
            p[P_DELAY_MIX] = 0.3f;
            p[P_LFO1_RATE] = 0.08f + var * 0.03f;
            p[P_MOD1_SRC] = (float) MS_LFO1; p[P_MOD1_DST] = (float) MD_FILTA_CUT; p[P_MOD1_AMT] = 0.3f;
            if (var == 3) { p[P_MOD2_SRC] = (float) MS_LFO2; p[P_MOD2_DST] = (float) MD_PITCH; p[P_MOD2_AMT] = 0.02f; p[P_LFO2_RATE] = 0.15f; }
            if (var == 7) { p[P_PHASER_ON] = 1.0f; p[P_PHASER_RATE] = 0.05f; p[P_PHASER_MIX] = 0.4f; }
            break;

        case 14: // KICKS & PERCUSSION
            p[P_OSC1_WAVE] = (float) W_SINE;
            p[P_OSC1_LEVEL] = 1.0f;
            p[P_OSC2_LEVEL] = 0.0f;
            p[P_SUB_LEVEL] = 0.4f;
            p[P_FLTA_CUTOFF] = 2500.0f;
            p[P_FLTA_TYPE] = (float) F_LP12;
            p[P_AMP_A] = 0.0005f; p[P_AMP_D] = 0.22f; p[P_AMP_S] = 0.0f; p[P_AMP_R] = 0.1f;
            p[P_PITCH_ENV] = 22.0f + var * 4.0f;
            p[P_MENV_A] = 0.0005f; p[P_MENV_D] = 0.045f; p[P_MENV_S] = 0.0f;
            p[P_VOICE_MODE] = 0.0f;
            p[P_PUNCH_AMOUNT] = 0.4f; p[P_PUNCH_TONE] = 0.7f;
            p[P_COMP_ON] = 1.0f; p[P_COMP_THRESH] = -12.0f; p[P_COMP_RATIO] = 5.0f;
            if (var == 3) { p[P_DIST_ON] = 1.0f; p[P_DIST_DRIVE] = 0.8f; p[P_JAW_AMOUNT] = 0.6f; }
            if (var == 4) { p[P_NOISE_LEVEL] = 0.35f; p[P_RING_AMOUNT] = 0.5f; p[P_OSC2_WAVE] = (float) W_NOISE; p[P_OSC2_LEVEL] = 0.4f; }
            if (var == 5) { p[P_PITCH_ENV] = 36.0f; p[P_AMP_D] = 0.45f; }
            if (var == 6) { p[P_NOISE_LEVEL] = 0.8f; p[P_OSC1_LEVEL] = 0.2f; p[P_FLTA_TYPE] = (float) F_BP12; p[P_FLTA_CUTOFF] = 3200.0f; }
            if (var == 7) { p[P_AMP_D] = 1.6f; p[P_PITCH_ENV] = 14.0f; p[P_REVERB_ON] = 1.0f; p[P_REVERB_MIX] = 0.4f; }
            break;

        default: // 15 — LEX SIGNATURE
            p[P_OSC1_WAVE] = (float) W_SAW;
            p[P_OSC2_WAVE] = (float) (var == 1 ? W_SINE : W_PULSE);
            p[P_OSC3_WAVE] = (float) W_SAW;
            p[P_OSC1_LEVEL] = 0.8f; p[P_OSC2_LEVEL] = 0.5f; p[P_OSC3_LEVEL] = 0.35f;
            p[P_OSC3_OCT] = -1.0f;
            p[P_FM_AMOUNT] = var == 1 ? 0.45f : 0.15f;
            p[P_RING_AMOUNT] = 0.2f;
            p[P_SUB_LEVEL] = 0.6f;
            p[P_FLTA_CUTOFF] = 350.0f + var * 130.0f;
            p[P_FLTA_RES] = 0.35f + var * 0.04f;
            p[P_FLTA_ENV] = 0.55f;
            p[P_JAW_AMOUNT] = 0.35f + var * 0.08f;
            p[P_JAW_FOLD] = 0.5f + var * 0.05f;
            p[P_JAW_FEEDBACK] = 0.3f;
            p[P_DIST_ON] = var >= 3 ? 1.0f : 0.0f;
            p[P_DIST_DRIVE] = 0.5f;
            p[P_UNISON] = 1.0f + (float) (var % 3);
            p[P_UNI_DETUNE] = 0.25f;
            p[P_LFO2_SYNC] = 1.0f; p[P_LFO2_DIV] = 5.0f;
            p[P_MOD1_SRC] = (float) MS_LFO2; p[P_MOD1_DST] = (float) MD_JAW; p[P_MOD1_AMT] = 0.25f;
            p[P_MOD2_SRC] = (float) MS_LFO1; p[P_MOD2_DST] = (float) MD_FILTA_CUT; p[P_MOD2_AMT] = 0.2f;
            p[P_ARP_MODE] = var >= 5 ? 2.0f : (var == 3 ? 1.0f : 0.0f);
            p[P_COMP_ON] = 1.0f;
            p[P_REVERB_ON] = 1.0f; p[P_REVERB_MIX] = 0.2f;
            if (var == 0) { p[P_JAW_AMOUNT] = 0.75f; p[P_JAW_FOLD] = 0.8f; p[P_JAW_FEEDBACK] = 0.45f; }
            if (var == 3) { p[P_JAW_AMOUNT] = 0.95f; p[P_DIST_DRIVE] = 0.85f; p[P_SUB_LEVEL] = 0.85f; }
            if (var == 4) { p[P_LFO1_SHAPE] = (float) L_RAND; p[P_MOD3_SRC] = (float) MS_RANDOM; p[P_MOD3_DST] = (float) MD_PITCH; p[P_MOD3_AMT] = 0.03f; }
            if (var == 5) { p[P_BIT_ON] = 1.0f; p[P_BIT_BITS] = 5.0f; p[P_BIT_DOWN] = 6.0f; }
            if (var == 6) { p[P_MOD3_SRC] = (float) MS_VELOCITY; p[P_MOD3_DST] = (float) MD_JAW; p[P_MOD3_AMT] = 0.4f; }
            if (var == 7) { p[P_ARP_MODE] = 3.0f; p[P_SEQ_LENGTH] = 32.0f; p[P_JAW_AMOUNT] = 0.6f; p[P_UNISON] = 4.0f; }
            break;
    }

    //--- variation fine commune -----------------------------------
    p[P_FLTA_CUTOFF] = clampf (p[P_FLTA_CUTOFF] * rv (0.92f, 1.08f), 25.0f, 16000.0f);
    p[P_FLTA_RES] = clampf (p[P_FLTA_RES] * rv (0.95f, 1.05f), 0.0f, 0.95f);
    p[P_GLIDE] = clampf (p[P_GLIDE] * rv (0.9f, 1.1f), 0.0f, 0.8f);

    // macros : les 4 slots libres pilotent des cibles utiles
    p[P_MOD5_SRC] = (float) MS_MACRO1; p[P_MOD5_DST] = (float) MD_JAW;
    p[P_MOD5_AMT] = 0.35f;
    p[P_MOD6_SRC] = (float) MS_MACRO2; p[P_MOD6_DST] = (float) MD_FILTA_CUT;
    p[P_MOD6_AMT] = 0.4f;
    p[P_MOD7_SRC] = (float) MS_MACRO3; p[P_MOD7_DST] = (float) MD_DIST;
    p[P_MOD7_AMT] = 0.5f;
    p[P_MOD8_SRC] = (float) MS_MACRO4; p[P_MOD8_DST] = (float) MD_REVERBMIX;
    p[P_MOD8_AMT] = 0.5f;
}

inline const char* presetName (int index) noexcept
{
    index = ((index % 128) + 128) % 128;
    return presetTable()[index].name;
}

inline const char* presetCategory (int index) noexcept
{
    index = ((index % 128) + 128) % 128;
    return presetTable()[index].category;
}

} // namespace jw

