/*
    JAWBRQR — LEX EDITION
    Fichier : JawbrqrParams.h
    Rôle    : table unique des paramètres du synthétiseur.
              Cette table est partagée par le moteur DSP (pur C++),
              le PluginProcessor (APVTS JUCE) et l'interface graphique.
*/

#pragma once

namespace jw
{

//  id            id_string            nom affiché            min     max    défaut  skew
#define JAWBQR_PARAM_LIST                                                                        \
    X(OSC1_WAVE,    "osc1_wave",    "OSC 1 WAVE",      0.0f,   4.0f,   0.0f,   1.0f)             \
    X(OSC1_LEVEL,   "osc1_level",   "OSC 1 LEVEL",     0.0f,   1.0f,   0.85f,  1.0f)             \
    X(OSC1_DETUNE,  "osc1_detune",  "OSC 1 DETUNE",  -50.0f,  50.0f,   0.0f,   1.0f)             \
    X(OSC1_OCT,     "osc1_oct",     "OSC 1 OCTAVE",   -2.0f,   2.0f,   0.0f,   1.0f)             \
    X(OSC1_PW,      "osc1_pw",      "OSC 1 WIDTH",     0.05f,  0.95f,  0.5f,   1.0f)             \
    X(OSC2_WAVE,    "osc2_wave",    "OSC 2 WAVE",      0.0f,   4.0f,   0.0f,   1.0f)             \
    X(OSC2_LEVEL,   "osc2_level",   "OSC 2 LEVEL",     0.0f,   1.0f,   0.55f,  1.0f)             \
    X(OSC2_DETUNE,  "osc2_detune",  "OSC 2 DETUNE",  -50.0f,  50.0f,   7.0f,   1.0f)             \
    X(OSC2_OCT,     "osc2_oct",     "OSC 2 OCTAVE",   -2.0f,   2.0f,   0.0f,   1.0f)             \
    X(OSC2_PW,      "osc2_pw",      "OSC 2 WIDTH",     0.05f,  0.95f,  0.5f,   1.0f)             \
    X(OSC3_WAVE,    "osc3_wave",    "OSC 3 WAVE",      0.0f,   4.0f,   2.0f,   1.0f)             \
    X(OSC3_LEVEL,   "osc3_level",   "OSC 3 LEVEL",     0.0f,   1.0f,   0.0f,   1.0f)             \
    X(OSC3_DETUNE,  "osc3_detune",  "OSC 3 DETUNE",  -50.0f,  50.0f,  -7.0f,   1.0f)             \
    X(OSC3_OCT,     "osc3_oct",     "OSC 3 OCTAVE",   -2.0f,   2.0f,  -1.0f,   1.0f)             \
    X(OSC3_PW,      "osc3_pw",      "OSC 3 WIDTH",     0.05f,  0.95f,  0.5f,   1.0f)             \
    X(FM_AMOUNT,    "fm_amount",    "FM 2>1",          0.0f,   1.0f,   0.0f,   1.0f)             \
    X(RING_AMOUNT,  "ring_amount",  "RING 1x2",        0.0f,   1.0f,   0.0f,   1.0f)             \
    X(SUB_LEVEL,    "sub_level",    "SUB LEVEL",       0.0f,   1.0f,   0.6f,   1.0f)             \
    X(SUB_OCT,      "sub_oct",      "SUB OCTAVE",      1.0f,   2.0f,   1.0f,   1.0f)             \
    X(SUB_WAVE,     "sub_wave",     "SUB WAVE",        0.0f,   2.0f,   0.0f,   1.0f)             \
    X(NOISE_LEVEL,  "noise_level",  "NOISE",           0.0f,   1.0f,   0.0f,   1.0f)             \
    X(NOISE_COLOR,  "noise_color",  "NOISE COLOR",     0.0f,   1.0f,   0.6f,   1.0f)             \
    X(ROUTING,      "routing",      "ROUTING",         0.0f,   2.0f,   0.0f,   1.0f)             \
    X(FLTA_TYPE,    "flta_type",    "FILTER A TYPE",   0.0f,   5.0f,   0.0f,   1.0f)             \
    X(FLTA_CUTOFF,  "flta_cutoff",  "FILTER A CUTOFF", 20.0f, 18000.0f, 420.0f, 0.30f)           \
    X(FLTA_RES,     "flta_res",     "FILTER A RES",    0.0f,   1.0f,   0.22f,  1.0f)             \
    X(FLTA_DRIVE,   "flta_drive",   "FILTER A DRIVE",  0.0f,   1.0f,   0.15f,  1.0f)             \
    X(FLTA_ENV,     "flta_env",     "FILTER A ENV",   -1.0f,   1.0f,   0.35f,  1.0f)             \
    X(FLTA_KEY,     "flta_key",     "FILTER A KEY",    0.0f,   1.0f,   0.25f,  1.0f)             \
    X(FLTB_TYPE,    "fltb_type",    "FILTER B TYPE",   0.0f,   5.0f,   1.0f,   1.0f)             \
    X(FLTB_CUTOFF,  "fltb_cutoff",  "FILTER B CUTOFF", 20.0f, 18000.0f, 900.0f, 0.30f)           \
    X(FLTB_RES,     "fltb_res",     "FILTER B RES",    0.0f,   1.0f,   0.15f,  1.0f)             \
    X(FLTB_DRIVE,   "fltb_drive",   "FILTER B DRIVE",  0.0f,   1.0f,   0.10f,  1.0f)             \
    X(FLTB_ENV,     "fltb_env",     "FILTER B ENV",   -1.0f,   1.0f,   0.0f,   1.0f)             \
    X(FLTB_KEY,     "fltb_key",     "FILTER B KEY",    0.0f,   1.0f,   0.0f,   1.0f)             \
    X(FLTB_MIX,     "fltb_mix",     "FILTER B MIX",    0.0f,   1.0f,   1.0f,   1.0f)             \
    X(AMP_A,        "amp_a",        "AMP ATTACK",      0.0005f,4.0f,  0.002f, 0.30f)             \
    X(AMP_D,        "amp_d",        "AMP DECAY",       0.005f, 8.0f,   0.55f,  0.30f)             \
    X(AMP_S,        "amp_s",        "AMP SUSTAIN",     0.0f,   1.0f,   0.8f,   1.0f)             \
    X(AMP_R,        "amp_r",        "AMP RELEASE",     0.003f, 8.0f,   0.22f,  0.30f)             \
    X(FENV_A,       "fenv_a",       "FILT ATTACK",     0.0005f,4.0f,  0.001f, 0.30f)             \
    X(FENV_D,       "fenv_d",       "FILT DECAY",      0.005f, 8.0f,   0.30f,  0.30f)             \
    X(FENV_S,       "fenv_s",       "FILT SUSTAIN",    0.0f,   1.0f,   0.0f,   1.0f)             \
    X(FENV_R,       "fenv_r",       "FILT RELEASE",    0.003f, 8.0f,   0.20f,  0.30f)             \
    X(MENV_A,       "menv_a",       "MOD ATTACK",      0.0005f,4.0f,  0.005f, 0.30f)             \
    X(MENV_D,       "menv_d",       "MOD DECAY",       0.005f, 8.0f,   0.60f,  0.30f)             \
    X(MENV_S,       "menv_s",       "MOD SUSTAIN",     0.0f,   1.0f,   0.5f,   1.0f)             \
    X(MENV_R,       "menv_r",       "MOD RELEASE",     0.003f, 8.0f,   0.30f,  0.30f)             \
    X(PITCH_ENV,    "pitch_env",    "PITCH ENV",      -24.0f,  24.0f,  0.0f,   1.0f)             \
    X(VOICE_MODE,   "voice_mode",   "VOICE MODE",      0.0f,   2.0f,   0.0f,   1.0f)             \
    X(POLY,         "poly",         "POLYPHONY",       1.0f,  16.0f,   4.0f,   1.0f)             \
    X(GLIDE,        "glide",        "GLIDE",           0.0f,   2.0f,   0.02f,  0.30f)             \
    X(GLIDE_LEGATO, "glide_legato", "GLIDE LEGATO",    0.0f,   1.0f,   1.0f,   1.0f)             \
    X(UNISON,       "unison",       "UNISON",          1.0f,   8.0f,   1.0f,   1.0f)             \
    X(UNI_DETUNE,   "uni_detune",   "UNI DETUNE",      0.0f,   1.0f,   0.30f,  1.0f)             \
    X(UNI_SPREAD,   "uni_spread",   "UNI SPREAD",      0.0f,   1.0f,   0.60f,  1.0f)             \
    X(BEND_RANGE,   "bend_range",   "BEND RANGE",      1.0f,  24.0f,   2.0f,   1.0f)             \
    X(LFO1_SHAPE,   "lfo1_shape",   "LFO 1 SHAPE",     0.0f,   5.0f,   0.0f,   1.0f)             \
    X(LFO1_RATE,    "lfo1_rate",    "LFO 1 RATE",      0.01f, 40.0f,   1.2f,   0.30f)             \
    X(LFO1_SYNC,    "lfo1_sync",    "LFO 1 SYNC",      0.0f,   1.0f,   0.0f,   1.0f)             \
    X(LFO1_DIV,     "lfo1_div",     "LFO 1 DIV",       0.0f,   8.0f,   3.0f,   1.0f)             \
    X(LFO1_DEPTH,   "lfo1_depth",   "LFO 1 DEPTH",     0.0f,   1.0f,   1.0f,   1.0f)             \
    X(LFO2_SHAPE,   "lfo2_shape",   "LFO 2 SHAPE",     0.0f,   5.0f,   1.0f,   1.0f)             \
    X(LFO2_RATE,    "lfo2_rate",    "LFO 2 RATE",      0.01f, 40.0f,   4.5f,   0.30f)             \
    X(LFO2_SYNC,    "lfo2_sync",    "LFO 2 SYNC",      0.0f,   1.0f,   1.0f,   1.0f)             \
    X(LFO2_DIV,     "lfo2_div",     "LFO 2 DIV",       0.0f,   8.0f,   3.0f,   1.0f)             \
    X(LFO2_DEPTH,   "lfo2_depth",   "LFO 2 DEPTH",     0.0f,   1.0f,   1.0f,   1.0f)             \
    X(MOD1_SRC,     "mod1_src",     "MOD 1 SRC",       0.0f,  16.0f,   0.0f,   1.0f)             \
    X(MOD1_DST,     "mod1_dst",     "MOD 1 DST",       0.0f,  19.0f,   2.0f,   1.0f)             \
    X(MOD1_AMT,     "mod1_amt",     "MOD 1 AMT",      -1.0f,   1.0f,   0.0f,   1.0f)             \
    X(MOD2_SRC,     "mod2_src",     "MOD 2 SRC",       0.0f,  16.0f,   1.0f,   1.0f)             \
    X(MOD2_DST,     "mod2_dst",     "MOD 2 DST",       0.0f,  19.0f,   0.0f,   1.0f)             \
    X(MOD2_AMT,     "mod2_amt",     "MOD 2 AMT",      -1.0f,   1.0f,   0.0f,   1.0f)             \
    X(MOD3_SRC,     "mod3_src",     "MOD 3 SRC",       0.0f,  16.0f,   4.0f,   1.0f)             \
    X(MOD3_DST,     "mod3_dst",     "MOD 3 DST",       0.0f,  19.0f,   1.0f,   1.0f)             \
    X(MOD3_AMT,     "mod3_amt",     "MOD 3 AMT",      -1.0f,   1.0f,   0.0f,   1.0f)             \
    X(MOD4_SRC,     "mod4_src",     "MOD 4 SRC",       0.0f,  16.0f,   5.0f,   1.0f)             \
    X(MOD4_DST,     "mod4_dst",     "MOD 4 DST",       0.0f,  19.0f,   3.0f,   1.0f)             \
    X(MOD4_AMT,     "mod4_amt",     "MOD 4 AMT",      -1.0f,   1.0f,   0.0f,   1.0f)             \
    X(MOD5_SRC,     "mod5_src",     "MOD 5 SRC",       0.0f,  16.0f,   0.0f,   1.0f)             \
    X(MOD5_DST,     "mod5_dst",     "MOD 5 DST",       0.0f,  19.0f,   5.0f,   1.0f)             \
    X(MOD5_AMT,     "mod5_amt",     "MOD 5 AMT",      -1.0f,   1.0f,   0.0f,   1.0f)             \
    X(MOD6_SRC,     "mod6_src",     "MOD 6 SRC",       0.0f,  16.0f,   1.0f,   1.0f)             \
    X(MOD6_DST,     "mod6_dst",     "MOD 6 DST",       0.0f,  19.0f,   6.0f,   1.0f)             \
    X(MOD6_AMT,     "mod6_amt",     "MOD 6 AMT",      -1.0f,   1.0f,   0.0f,   1.0f)             \
    X(MOD7_SRC,     "mod7_src",     "MOD 7 SRC",       0.0f,  16.0f,   2.0f,   1.0f)             \
    X(MOD7_DST,     "mod7_dst",     "MOD 7 DST",       0.0f,  19.0f,   4.0f,   1.0f)             \
    X(MOD7_AMT,     "mod7_amt",     "MOD 7 AMT",      -1.0f,   1.0f,   0.0f,   1.0f)             \
    X(MOD8_SRC,     "mod8_src",     "MOD 8 SRC",       0.0f,  16.0f,   3.0f,   1.0f)             \
    X(MOD8_DST,     "mod8_dst",     "MOD 8 DST",       0.0f,  19.0f,   7.0f,   1.0f)             \
    X(MOD8_AMT,     "mod8_amt",     "MOD 8 AMT",      -1.0f,   1.0f,   0.0f,   1.0f)             \
    X(MACRO1,       "macro1",       "MACRO 1",         0.0f,   1.0f,   0.0f,   1.0f)             \
    X(MACRO2,       "macro2",       "MACRO 2",         0.0f,   1.0f,   0.0f,   1.0f)             \
    X(MACRO3,       "macro3",       "MACRO 3",         0.0f,   1.0f,   0.0f,   1.0f)             \
    X(MACRO4,       "macro4",       "MACRO 4",         0.0f,   1.0f,   0.0f,   1.0f)             \
    X(XY_X,         "xy_x",         "XY X",            0.0f,   1.0f,   0.5f,   1.0f)             \
    X(XY_Y,         "xy_y",         "XY Y",            0.0f,   1.0f,   0.5f,   1.0f)             \
    X(JAW_AMOUNT,   "jaw_amount",   "JAWBREAKER",      0.0f,   1.0f,   0.0f,   1.0f)             \
    X(JAW_FOLD,     "jaw_fold",     "JAW FOLD",        0.0f,   1.0f,   0.35f,  1.0f)             \
    X(JAW_TONE,     "jaw_tone",     "JAW TONE",        0.0f,   1.0f,   0.5f,   1.0f)             \
    X(JAW_FEEDBACK, "jaw_feedback", "JAW FEEDBACK",    0.0f,   1.0f,   0.2f,   1.0f)             \
    X(JAW_MIX,      "jaw_mix",      "JAW MIX",         0.0f,   1.0f,   1.0f,   1.0f)             \
    X(PUNCH_AMOUNT, "punch_amount", "PUNCH",           0.0f,   1.0f,   0.0f,   1.0f)             \
    X(PUNCH_DECAY,  "punch_decay",  "PUNCH DECAY",     0.005f, 1.5f,   0.09f,  0.35f)            \
    X(PUNCH_TONE,   "punch_tone",   "PUNCH TONE",      0.0f,   1.0f,   0.55f,  1.0f)             \
    X(DIST_ON,      "dist_on",      "DIST ON",         0.0f,   1.0f,   0.0f,   1.0f)             \
    X(DIST_DRIVE,   "dist_drive",   "DIST DRIVE",      0.0f,   1.0f,   0.35f,  1.0f)             \
    X(DIST_TONE,    "dist_tone",    "DIST TONE",       0.0f,   1.0f,   0.55f,  1.0f)             \
    X(DIST_MIX,     "dist_mix",     "DIST MIX",        0.0f,   1.0f,   0.6f,   1.0f)             \
    X(BIT_ON,       "bit_on",       "BITCRUSHER ON",   0.0f,   1.0f,   0.0f,   1.0f)             \
    X(BIT_BITS,     "bit_bits",     "BIT DEPTH",       1.0f,  16.0f,  16.0f,   1.0f)             \
    X(BIT_DOWN,     "bit_down",     "DOWNSAMPLE",      1.0f,  32.0f,   1.0f,   1.0f)             \
    X(BIT_MIX,      "bit_mix",      "BITCRUSH MIX",    0.0f,   1.0f,   1.0f,   1.0f)             \
    X(CHORUS_ON,    "chorus_on",    "CHORUS ON",       0.0f,   1.0f,   0.0f,   1.0f)             \
    X(CHORUS_RATE,  "chorus_rate",  "CHORUS RATE",     0.02f,  8.0f,   0.35f,  0.30f)            \
    X(CHORUS_DEPTH, "chorus_depth", "CHORUS DEPTH",    0.0f,   1.0f,   0.45f,  1.0f)             \
    X(CHORUS_MIX,   "chorus_mix",   "CHORUS MIX",      0.0f,   1.0f,   0.35f,  1.0f)             \
    X(PHASER_ON,    "phaser_on",    "PHASER ON",       0.0f,   1.0f,   0.0f,   1.0f)             \
    X(PHASER_RATE,  "phaser_rate",  "PHASER RATE",     0.02f,  8.0f,   0.6f,   0.30f)            \
    X(PHASER_DEPTH, "phaser_depth", "PHASER DEPTH",    0.0f,   1.0f,   0.5f,   1.0f)             \
    X(PHASER_FB,    "phaser_fb",    "PHASER FB",       0.0f,   1.0f,   0.35f,  1.0f)             \
    X(PHASER_MIX,   "phaser_mix",   "PHASER MIX",      0.0f,   1.0f,   0.5f,   1.0f)             \
    X(EQ_ON,        "eq_on",        "EQ ON",           0.0f,   1.0f,   1.0f,   1.0f)             \
    X(EQ_LOW,       "eq_low",       "EQ LOW",        -18.0f,  18.0f,   0.0f,   1.0f)             \
    X(EQ_MID,       "eq_mid",       "EQ MID",        -18.0f,  18.0f,   0.0f,   1.0f)             \
    X(EQ_MIDFREQ,   "eq_midfreq",   "EQ MID FREQ",    80.0f, 8000.0f, 650.0f,  0.35f)            \
    X(EQ_HIGH,      "eq_high",      "EQ HIGH",       -18.0f,  18.0f,   0.0f,   1.0f)             \
    X(COMP_ON,      "comp_on",      "COMPRESSOR ON",   0.0f,   1.0f,   0.0f,   1.0f)             \
    X(COMP_THRESH,  "comp_thresh",  "COMP THRESH",   -48.0f,   0.0f, -14.0f,   1.0f)             \
    X(COMP_RATIO,   "comp_ratio",   "COMP RATIO",      1.0f,  20.0f,   4.0f,   0.5f)             \
    X(COMP_ATT,     "comp_att",     "COMP ATTACK",     0.1f, 100.0f,   8.0f,   0.4f)             \
    X(COMP_REL,     "comp_rel",     "COMP RELEASE",   10.0f, 800.0f, 120.0f,   0.4f)             \
    X(COMP_MAKEUP,  "comp_makeup",  "COMP MAKEUP",     0.0f,  24.0f,   0.0f,   1.0f)             \
    X(DELAY_ON,     "delay_on",     "DELAY ON",        0.0f,   1.0f,   0.0f,   1.0f)             \
    X(DELAY_TIME,   "delay_time",   "DELAY TIME",      0.01f,  2.0f,   0.35f,  0.4f)             \
    X(DELAY_SYNC,   "delay_sync",   "DELAY SYNC",      0.0f,   1.0f,   1.0f,   1.0f)             \
    X(DELAY_DIV,    "delay_div",    "DELAY DIV",       0.0f,   6.0f,   3.0f,   1.0f)             \
    X(DELAY_FB,     "delay_fb",     "DELAY FB",        0.0f,   0.95f,  0.35f,  1.0f)             \
    X(DELAY_MIX,    "delay_mix",    "DELAY MIX",       0.0f,   1.0f,   0.25f,  1.0f)             \
    X(DELAY_TONE,   "delay_tone",   "DELAY TONE",      0.0f,   1.0f,   0.5f,   1.0f)             \
    X(DELAY_PINGPONG,"delay_pingpong","DELAY PINGPONG",0.0f,   1.0f,   1.0f,   1.0f)             \
    X(REVERB_ON,    "reverb_on",    "REVERB ON",       0.0f,   1.0f,   0.0f,   1.0f)             \
    X(REVERB_SIZE,  "reverb_size",  "REVERB SIZE",     0.0f,   1.0f,   0.55f,  1.0f)             \
    X(REVERB_DECAY, "reverb_decay", "REVERB DECAY",    0.0f,   1.0f,   0.5f,   1.0f)             \
    X(REVERB_DAMP,  "reverb_damp",  "REVERB DAMP",     0.0f,   1.0f,   0.45f,  1.0f)             \
    X(REVERB_WIDTH, "reverb_width", "REVERB WIDTH",    0.0f,   1.0f,   0.8f,   1.0f)             \
    X(REVERB_MIX,   "reverb_mix",   "REVERB MIX",      0.0f,   1.0f,   0.22f,  1.0f)             \
    X(SUB_PROTECT,  "sub_protect",  "SUB PROTECT",     0.0f,   1.0f,   1.0f,   1.0f)             \
    X(SUB_CUT,      "sub_cut",      "SUB PROTECT FREQ",20.0f, 200.0f,  85.0f,  1.0f)             \
    X(SC_MODE,      "sc_mode",      "SIDECHAIN",       0.0f,   2.0f,   0.0f,   1.0f)             \
    X(SC_AMOUNT,    "sc_amount",    "SC AMOUNT",       0.0f,   1.0f,   0.7f,   1.0f)             \
    X(SC_RELEASE,   "sc_release",   "SC RELEASE",      0.02f,  1.0f,   0.18f,  0.4f)             \
    X(ARP_MODE,     "arp_mode",     "ARP/SEQ MODE",    0.0f,   3.0f,   0.0f,   1.0f)             \
    X(ARP_RATE,     "arp_rate",     "ARP RATE",        0.0f,   9.0f,   3.0f,   1.0f)             \
    X(ARP_GATE,     "arp_gate",     "ARP GATE",        0.05f,  1.5f,   0.55f,  1.0f)             \
    X(ARP_SWING,    "arp_swing",    "SWING",           0.0f,   0.7f,   0.0f,   1.0f)             \
    X(ARP_OCTAVES,  "arp_octaves",  "ARP OCTAVES",     1.0f,   4.0f,   1.0f,   1.0f)             \
    X(SEQ_LENGTH,   "seq_length",   "SEQ LENGTH",      1.0f,  64.0f,  16.0f,   1.0f)             \
    X(SEQ_PATTERN,  "seq_pattern",  "PATTERN",         0.0f,   3.0f,   0.0f,   1.0f)             \
    X(SEQ_CHAIN,    "seq_chain",    "CHAIN",           0.0f,   1.0f,   0.0f,   1.0f)             \
    X(ACID_MODE,    "acid_mode",    "ACID MODE",       0.0f,   1.0f,   0.0f,   1.0f)             \
    X(ARP_LATCH,    "arp_latch",    "LATCH",           0.0f,   1.0f,   0.0f,   1.0f)             \
    X(CHORD_ON,     "chord_on",     "CHORD MEMORY",    0.0f,   1.0f,   0.0f,   1.0f)             \
    X(CHORD_TYPE,   "chord_type",   "CHORD TYPE",      0.0f,   7.0f,   0.0f,   1.0f)             \
    X(QUALITY_MODE, "quality_mode", "QUALITY",         0.0f,   3.0f,   1.0f,   1.0f)             \
    X(OUT_VOLUME,   "out_volume",   "VOLUME",        -24.0f,  12.0f,   0.0f,   1.0f)             \
    X(OUT_PAN,      "out_pan",      "PAN",            -1.0f,   1.0f,   0.0f,   1.0f)             \
    X(BYPASS_FX,    "bypass_fx",    "BYPASS FX",       0.0f,   1.0f,   0.0f,   1.0f)             \
    X(SEQ_PLAY,     "seq_play",     "SEQ PLAY",        0.0f,   1.0f,   0.0f,   1.0f)             \
    X(SEQ_ROOT,     "seq_root",     "SEQ ROOT",        12.0f, 96.0f,  36.0f,  1.0f)

enum ParamIndex
{
#define X(id, sid, nm, mn, mx, df, sk) P_##id,
    JAWBQR_PARAM_LIST
#undef X
    P_COUNT
};

struct ParamInfo
{
    const char* id;
    const char* name;
    float minValue;
    float maxValue;
    float defaultValue;
    float skew;
};

inline const ParamInfo* paramTable() noexcept
{
    static const ParamInfo table[] =
    {
#define X(id, sid, nm, mn, mx, df, sk) { sid, nm, mn, mx, df, sk },
        JAWBQR_PARAM_LIST
#undef X
    };
    return table;
}

inline int numParams() noexcept { return (int) P_COUNT; }

//------------------------------------------------------------------
// Libellés des listes de choix (utilisés par l'interface)
//------------------------------------------------------------------
inline const char* const* oscWaveNames()      { static const char* const n[] = { "SAW", "PULSE", "TRI", "SINE", "NOISE" }; return n; }
inline const char* const* subWaveNames()      { static const char* const n[] = { "SINE", "SQUARE", "TRI" }; return n; }
inline const char* const* routingNames()      { static const char* const n[] = { "CLASSIC", "PARALLEL", "SERIAL" }; return n; }
inline const char* const* filterNames()       { static const char* const n[] = { "LP24", "LP12", "BP12", "HP12", "NOTCH", "PEAK" }; return n; }
inline const char* const* voiceModeNames()    { static const char* const n[] = { "BASS MONO", "LEGATO", "POLY" }; return n; }
inline const char* const* lfoShapeNames()     { static const char* const n[] = { "SINE", "TRI", "SAW", "SQUARE", "S&H", "RANDOM" }; return n; }
inline const char* const* qualityNames()      { static const char* const n[] = { "ECO", "NORMAL", "HIGH", "ULTRA" }; return n; }
inline const char* const* scModeNames()       { static const char* const n[] = { "OFF", "INTERNAL", "EXTERNAL" }; return n; }
inline const char* const* arpModeNames()      { static const char* const n[] = { "OFF", "ARP", "SEQ", "HYBRID" }; return n; }
inline const char* const* chordNames()        { static const char* const n[] = { "OFF", "MINOR", "MAJOR", "MIN7", "MAJ7", "SUS4", "OCTAVE", "FIFTH" }; return n; }

inline const char* const* modSourceNames()
{
    static const char* const n[] = { "LFO 1", "LFO 2", "MOD ENV", "AMP ENV", "VELOCITY", "MOD WHEEL",
                                    "AFTERTOUCH", "PITCH BEND", "KEYTRACK", "RANDOM", "MACRO 1",
                                    "MACRO 2", "MACRO 3", "MACRO 4", "SEQ ACCENT", "XY Y", "XY X" };
    return n;
}

inline const char* const* modDestNames()
{
    static const char* const n[] = { "FILTER A CUT", "FILTER B CUT", "FILTER A RES", "PITCH",
                                     "OSC 1 LVL", "OSC 2 LVL", "SUB LVL", "PW", "LFO 1 RATE",
                                     "JAW AMOUNT", "JAW FOLD", "DIST DRIVE", "DELAY MIX",
                                     "REVERB MIX", "VOLUME", "CHORUS DEPTH", "PHASER DEPTH",
                                     "UNI DETUNE", "GLIDE", "PAN" };
    return n;
}

//------------------------------------------------------------------
// Table UNIQUE des listes de choix, partagée par le processeur
// (AudioParameterChoice) et par l'interface (NeonChoice).
// CORRECTIF v2.1 : JUCE ne peuple JAMAIS la ComboBox attachée à un
// AudioParameterChoice (ComboBoxParameterAttachment se contente de
// calculer un index sur les items déjà présents). Sans cette table,
// toutes les listes déroulantes — dont les formes d'onde des
// oscillateurs — étaient vides.
//------------------------------------------------------------------
struct ChoiceList
{
    const char* const* names = nullptr;
    int count = 0;
};

inline ChoiceList choiceListForParam (int paramIndex) noexcept
{
    if (paramIndex >= P_MOD1_SRC && paramIndex <= P_MOD8_AMT)
    {
        const int slot = (paramIndex - P_MOD1_SRC) / 3;
        const int off  = (paramIndex - P_MOD1_SRC) % 3;
        (void) slot;
        if (off == 0) return { modSourceNames(), 17 };
        if (off == 1) return { modDestNames(), 20 };
        return { nullptr, 0 };   // AMOUNT : pas un choix
    }

    static const char* const lfoDivNames[]   = { "1/1", "1/2", "1/4", "1/8", "1/8T", "1/16", "1/16T", "1/32", "1/32T" };
    static const char* const arpRateNames[]  = { "1/1", "1/2", "1/4", "1/8", "1/8T", "1/16", "1/16T", "1/32", "1/32T", "1/64" };
    static const char* const delayDivNames[] = { "1/32", "1/16T", "1/16", "1/8", "1/4", "1/2", "1/1" };
    static const char* const seqPatNames[]   = { "A", "B", "C", "D" };

    switch (paramIndex)
    {
        case P_OSC1_WAVE: case P_OSC2_WAVE: case P_OSC3_WAVE: return { oscWaveNames(), 5 };
        case P_SUB_WAVE:                                       return { subWaveNames(), 3 };
        case P_ROUTING:                                        return { routingNames(), 3 };
        case P_FLTA_TYPE: case P_FLTB_TYPE:                    return { filterNames(), 6 };
        case P_VOICE_MODE:                                     return { voiceModeNames(), 3 };
        case P_LFO1_SHAPE: case P_LFO2_SHAPE:                   return { lfoShapeNames(), 6 };
        case P_LFO1_DIV:   case P_LFO2_DIV:                     return { lfoDivNames, 9 };
        case P_ARP_RATE:                                       return { arpRateNames, 10 };
        case P_DELAY_DIV:                                      return { delayDivNames, 7 };
        case P_SEQ_PATTERN:                                    return { seqPatNames, 4 };
        case P_CHORD_TYPE:                                     return { chordNames(), 8 };
        case P_QUALITY_MODE:                                   return { qualityNames(), 4 };
        case P_SC_MODE:                                        return { scModeNames(), 3 };
        case P_ARP_MODE:                                       return { arpModeNames(), 4 };
        default:                                               return { nullptr, 0 };
    }
}

} // namespace jw


