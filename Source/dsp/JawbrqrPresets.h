/*
    JAWBRQR — LEX EDITION
    Factory collection: hand-designed patches, not randomized variations.
    Stable parameter IDs; complete reset before every patch.
*/
#pragma once
#include "JawbrqrEngine.h"
namespace jw
{
struct PresetInfo { const char* name; const char* category; };
inline const PresetInfo* presetTable() noexcept
{
    static const PresetInfo t[] = {
        {"DEEP CORE", "FOUNDATION"}, {"CLEAN 808", "FOUNDATION"},
        {"RUBBER SOUL", "FOUNDATION"}, {"OLD VOLTAGE", "FOUNDATION"},
        {"ACID INJECTION", "MOTION"}, {"WOBBLE KING", "MOTION"},
        {"ROLLING STONE", "MOTION"}, {"ELECTRIC FUNK", "MOTION"},
        {"CLASSIC REESE", "TEXTURE"}, {"NEURAL DAMAGE", "TEXTURE"},
        {"ALIEN LANGUAGE", "TEXTURE"}, {"SCRAP METAL", "TEXTURE"},
        {"ARCADE BASS", "DIGITAL"}, {"LASER TOM", "DIGITAL"},
        {"GLASS PLUCK", "DIGITAL"}, {"DEAD PLANET", "DIGITAL"},
        {"DEEP KICK", "IMPACT"}, {"NOISE SNARE", "IMPACT"},
        {"JAWBRQR", "SIGNATURE"}, {"THE LAST BOSS", "SIGNATURE"}
    };
    return t;
}
inline constexpr int numPresets() noexcept { return 20; }
inline int wrapPreset (int i) noexcept { return ((i % numPresets()) + numPresets()) % numPresets(); }
inline const char* presetName (int i) noexcept { return presetTable()[wrapPreset(i)].name; }
inline const char* presetCategory (int i) noexcept { return presetTable()[wrapPreset(i)].category; }

inline void route (Params& p, int slot, ModSrc source, ModDest dest, float amount)
{
    p[P_MOD1_SRC + slot * 3] = (float) source;
    p[P_MOD1_DST + slot * 3] = (float) dest;
    p[P_MOD1_AMT + slot * 3] = amount;
}

inline void performanceRoutes (Params& p, ModDest x = MD_FILTA_CUT, float xa = .45f,
                               ModDest y = MD_JAW, float ya = .3f,
                               ModDest wheel = MD_FILTA_CUT, float wa = .5f)
{
    // Bipolar pad (neutral at centre), unipolar wheel and macros.
    route(p, 1, MS_XYX, x, xa);
    route(p, 2, MS_XYY, y, ya);
    route(p, 3, MS_MODWHEEL, wheel, wa);
    route(p, 4, MS_MACRO1, MD_JAW, .4f);
    route(p, 5, MS_MACRO2, MD_FILTA_RES, .5f);
    route(p, 6, MS_MACRO3, MD_FILTA_CUT, .45f);
    route(p, 7, MS_MACRO4, MD_VOLUME, -.6f);
}

inline void applyInitPreset (Params& p)
{
    p.reset();
    p[P_OSC1_LEVEL] = .75f; p[P_OSC2_LEVEL] = 0; p[P_OSC3_LEVEL] = 0;
    p[P_OSC1_WAVE] = W_SAW; p[P_SUB_LEVEL] = .35f;
    p[P_FLTA_CUTOFF] = 800; p[P_FLTA_RES] = .18f; p[P_FLTA_ENV] = 0;
    p[P_FLTA_DRIVE] = 0; p[P_FLTB_MIX] = 0;
    p[P_AMP_A] = .003f; p[P_AMP_D] = .28f; p[P_AMP_S] = .8f; p[P_AMP_R] = .13f;
    p[P_GLIDE] = .035f; p[P_OUT_VOLUME] = -2;
    p[P_EQ_ON] = 0; p[P_SUB_PROTECT] = 1;
    performanceRoutes(p);
}

inline void applyPreset (int index, Params& p)
{
    applyInitPreset (p);
    auto osc = [&](int i, OscWave wave, float level, float octave = 0, float detune = 0, float pw = .5f) {
        const int b = P_OSC1_WAVE + i*5;
        p[b] = (float) wave; p[b+1] = level; p[b+2] = detune; p[b+3] = octave; p[b+4] = pw;
    };
    auto amp = [&](float a,float d,float s,float r){p[P_AMP_A]=a;p[P_AMP_D]=d;p[P_AMP_S]=s;p[P_AMP_R]=r;};
    auto filt = [&](int type,float cut,float res,float env=0,float decay=.25f){
        p[P_FLTA_TYPE]=(float)type;p[P_FLTA_CUTOFF]=cut;p[P_FLTA_RES]=res;p[P_FLTA_ENV]=env;
        p[P_FENV_A]=.001f;p[P_FENV_D]=decay;p[P_FENV_S]=0;
    };
    auto lfo = [&](int shape,float hz,ModDest dest,float depth){
        p[P_LFO1_SHAPE]=(float)shape;p[P_LFO1_RATE]=hz;p[P_LFO1_SYNC]=0;
        route(p,0,MS_LFO1,dest,depth);
    };
    auto jaw = [&](float amount,float fold,float tone,float fb){
        p[P_JAW_AMOUNT]=amount;p[P_JAW_FOLD]=fold;p[P_JAW_TONE]=tone;p[P_JAW_FEEDBACK]=fb;
    };
    switch (wrapPreset(index))
    {
        case 0: // pure, octave-down sine sub with no distortion
            osc(0,W_SINE,0); p[P_SUB_LEVEL]=.95f; filt(F_LP12,260,.02f);
            amp(.012f,1.2f,.9f,.3f); p[P_OUT_VOLUME]=3;
            performanceRoutes(p,MD_SUB,.45f,MD_FILTA_RES,.5f,MD_JAW,.35f);
            break;
        case 1: // long pitch-dropping 808, single sine
            osc(0,W_SINE,1);p[P_SUB_LEVEL]=0;filt(F_LP12,1100,.05f);amp(.001f,1.4f,0,.3f);
            p[P_PITCH_ENV]=24;p[P_MENV_A]=.0005f;p[P_MENV_D]=.045f;p[P_MENV_S]=0;
            p[P_GLIDE]=.19f;p[P_VOICE_MODE]=1;p[P_OUT_VOLUME]=2;
            performanceRoutes(p,MD_FILTA_CUT,.7f,MD_JAW,.45f,MD_JAW,.55f);
            break;
        case 2: // round asymmetric PWM bass: no saw layer
            osc(0,W_PULSE,.9f,0,0,.22f);p[P_SUB_LEVEL]=.35f;filt(F_LP12,1050,.24f,.26f,.12f);
            amp(.004f,.25f,.65f,.13f);lfo(L_SINE,.6f,MD_PW,.16f);
            performanceRoutes(p,MD_PW,.35f,MD_FILTA_RES,.35f,MD_FILTA_CUT,.5f);
            break;
        case 3: // vintage two-oscillator fifth bass, slow filter bloom
            osc(0,W_SAW,.7f,0,-8);osc(1,W_TRI,.65f,1,6);p[P_SUB_LEVEL]=.25f;
            filt(F_LP24,510,.22f,.55f,.8f);amp(.028f,.8f,.7f,.3f);p[P_FLTA_DRIVE]=.22f;
            performanceRoutes(p,MD_FILTA_CUT,.5f,MD_OSC2,.65f,MD_FILTA_CUT,.8f);
            break;
        case 4: // resonant acid, playable without forcing an arp
            osc(0,W_SAW,.75f);p[P_SUB_LEVEL]=.05f;filt(F_LP24,240,.85f,.8f,.12f);
            amp(.001f,.2f,.45f,.07f);p[P_VOICE_MODE]=1;p[P_GLIDE]=.085f;
            p[P_ACID_MODE]=1;p[P_DIST_ON]=1;p[P_DIST_DRIVE]=.25f;p[P_DIST_MIX]=.25f;
            performanceRoutes(p,MD_FILTA_CUT,.65f,MD_FILTA_RES,.26f,MD_FILTA_CUT,.8f);
            break;
        case 5: // classic tempo-following resonant wobble
            osc(0,W_SAW,.7f);osc(1,W_PULSE,.3f,-1,0,.4f);p[P_SUB_LEVEL]=.5f;
            filt(F_LP24,460,.52f);amp(.004f,.38f,.9f,.1f);jaw(.24f,.5f,.6f,.1f);
            lfo(L_TRI,4,MD_FILTA_CUT,.82f);p[P_LFO1_SYNC]=1;p[P_LFO1_DIV]=3;
            performanceRoutes(p,MD_FILTA_CUT,.35f,MD_JAW,.5f,MD_LFO1RATE,.35f);
            break;
        case 6: // tight psy rolling bass, envelope-driven pluck, no effects
            osc(0,W_SAW,.95f);p[P_SUB_LEVEL]=.2f;filt(F_LP24,950,.15f,-.36f,.1f);
            amp(.0008f,.075f,.04f,.025f);p[P_ARP_MODE]=1;p[P_ARP_RATE]=5;p[P_ARP_GATE]=.42f;p[P_OUT_VOLUME]=3;
            performanceRoutes(p,MD_FILTA_CUT,.6f,MD_SUB,.4f,MD_FILTA_CUT,.55f);
            break;
        case 7: // syncopated funky octave sequence with squelch
            osc(0,W_PULSE,.75f,0,0,.36f);osc(1,W_TRI,.5f,1);p[P_SUB_LEVEL]=.16f;
            filt(F_BP12,550,.70f,.62f,.14f);amp(.002f,.27f,.44f,.07f);
            p[P_ARP_MODE]=1;p[P_ARP_RATE]=3;p[P_ARP_OCTAVES]=2;p[P_ARP_SWING]=.32f;p[P_OUT_VOLUME]=5;
            performanceRoutes(p,MD_PW,.28f,MD_FILTA_CUT,.5f,MD_FILTA_CUT,.7f);
            break;
        case 8: // wide organic beating Reese
            osc(0,W_SAW,.65f,0,-25);osc(1,W_SAW,.65f,0,25);p[P_SUB_LEVEL]=.42f;
            p[P_UNISON]=4;p[P_UNI_DETUNE]=.46f;p[P_UNI_SPREAD]=.95f;
            filt(F_LP24,1150,.12f);amp(.07f,.9f,.85f,.38f);
            lfo(L_SINE,.27f,MD_FILTA_CUT,.17f);p[P_CHORUS_ON]=1;p[P_CHORUS_MIX]=.18f;
            performanceRoutes(p,MD_UNIDETUNE,.55f,MD_JAW,.45f,MD_FILTA_CUT,.55f);
            break;
        case 9: // vocal neuro growl: parallel BP with moving jaw
            osc(0,W_SAW,.8f);osc(1,W_SINE,.12f,1);p[P_FM_AMOUNT]=.65f;p[P_SUB_LEVEL]=.35f;
            filt(F_BP12,480,.66f);p[P_ROUTING]=1;p[P_FLTB_TYPE]=F_BP12;p[P_FLTB_CUTOFF]=1500;
            p[P_FLTB_RES]=.7f;p[P_FLTB_MIX]=.7f;jaw(.5f,.52f,.42f,.28f);
            lfo(L_SAW,2.4f,MD_FILTA_CUT,.6f);
            performanceRoutes(p,MD_FILTB_CUT,.65f,MD_JAWFOLD,.6f,MD_JAW,.5f);
            break;
        case 10: // robotic FM bell/voice, sine carrier + octave modulator
            osc(0,W_SINE,.8f);osc(1,W_SINE,0,2,35);p[P_FM_AMOUNT]=.9f;p[P_SUB_LEVEL]=.12f;
            filt(F_LP12,6200,.15f);amp(.002f,.42f,.32f,.5f);
            p[P_RING_AMOUNT]=.27f;p[P_DELAY_ON]=1;p[P_DELAY_MIX]=.24f;p[P_DELAY_DIV]=3;
            performanceRoutes(p,MD_OSC1,.65f,MD_JAW,.55f,MD_PITCH,.12f);
            break;
        case 11: // industrial ring-mod noise and metal
            osc(0,W_PULSE,.55f,0,0,.13f);osc(1,W_SINE,.25f,1,41);p[P_RING_AMOUNT]=.86f;
            p[P_NOISE_LEVEL]=.33f;p[P_NOISE_COLOR]=.85f;p[P_SUB_LEVEL]=.18f;filt(F_HP12,420,.33f);
            p[P_BIT_ON]=1;p[P_BIT_BITS]=7;p[P_BIT_DOWN]=6;p[P_BIT_MIX]=.6f;
            jaw(.32f,.73f,.76f,.15f);amp(.005f,.4f,.7f,.16f);
            performanceRoutes(p,MD_FILTA_CUT,.65f,MD_JAWFOLD,.4f,MD_JAW,.55f);
            break;
        case 12: // dry pixel square, hard downsampled top
            osc(0,W_PULSE,.8f,1,0,.5f);osc(1,W_PULSE,.22f,0,0,.18f);p[P_SUB_LEVEL]=.12f;filt(F_LP12,12000,.06f);
            p[P_BIT_ON]=1;p[P_BIT_BITS]=5;p[P_BIT_DOWN]=10;p[P_BIT_MIX]=.9f;
            amp(.001f,.11f,.72f,.05f);lfo(L_SQR,6,MD_PITCH,.013f);
            performanceRoutes(p,MD_PW,.4f,MD_FILTA_CUT,.7f,MD_JAW,.45f);
            break;
        case 13: // laser tom: steep pitch drop, triangle and noise attack
            osc(0,W_TRI,.9f);p[P_SUB_LEVEL]=.05f;p[P_PITCH_ENV]=24;p[P_MENV_D]=.23f;
            p[P_MENV_A]=.0005f;p[P_MENV_S]=0;p[P_NOISE_LEVEL]=.11f;
            filt(F_LP12,3600,.2f);amp(.0005f,.32f,0,.09f);p[P_OUT_VOLUME]=4;
            performanceRoutes(p,MD_FILTA_CUT,.65f,MD_JAW,.45f,MD_PITCH,.18f);
            break;
        case 14: // glassy short pluck, playable polyphonic
            osc(0,W_TRI,.8f);osc(1,W_SINE,.22f,2);p[P_FM_AMOUNT]=.34f;p[P_SUB_LEVEL]=0;
            filt(F_LP12,4900,.39f,.4f,.09f);amp(.002f,.22f,0,.38f);
            p[P_VOICE_MODE]=2;p[P_POLY]=8;p[P_QUALITY_MODE]=2;p[P_REVERB_ON]=1;p[P_REVERB_MIX]=.35f;
            performanceRoutes(p,MD_OSC1,.8f,MD_REVERBMIX,.48f,MD_JAW,.45f);
            break;
        case 15: // cinematic dark pad, slow attack and spacious tail
            osc(0,W_TRI,.65f,-1,-15);osc(1,W_SAW,.5f,0,16);osc(2,W_SINE,.3f,1);p[P_SUB_LEVEL]=.18f;
            p[P_VOICE_MODE]=2;p[P_POLY]=6;p[P_QUALITY_MODE]=2;p[P_UNISON]=2;
            filt(F_LP12,900,.23f);amp(.7f,2,.82f,2.3f);p[P_REVERB_ON]=1;p[P_REVERB_MIX]=.45f;p[P_REVERB_SIZE]=.9f;
            p[P_CHORUS_ON]=1;p[P_CHORUS_DEPTH]=.7f;lfo(L_SINE,.11f,MD_FILTA_CUT,.34f);
            performanceRoutes(p,MD_FILTA_CUT,.65f,MD_REVERBMIX,.45f,MD_FILTA_CUT,.64f);
            break;
        case 16: // punchy sine kick, no sustained tone
            osc(0,W_SINE,.93f);p[P_SUB_LEVEL]=.15f;p[P_PITCH_ENV]=24;p[P_MENV_A]=.0005f;
            p[P_MENV_D]=.026f;p[P_MENV_S]=0;filt(F_LP12,2500,.03f);amp(.0005f,.16f,0,.04f);
            p[P_PUNCH_AMOUNT]=.65f;p[P_PUNCH_DECAY]=.034f;p[P_PUNCH_TONE]=.77f;p[P_OUT_VOLUME]=3;
            performanceRoutes(p,MD_FILTA_CUT,.5f,MD_JAW,.55f,MD_JAW,.65f);
            break;
        case 17: // unpitched noisy snare body
            osc(0,W_NOISE,.7f);osc(1,W_TRI,.27f,1);p[P_SUB_LEVEL]=0;p[P_NOISE_LEVEL]=.65f;
            filt(F_BP12,2600,.25f);amp(.0005f,.14f,0,.08f);p[P_PUNCH_AMOUNT]=.2f;p[P_PUNCH_TONE]=.05f;
            p[P_OUT_VOLUME]=7;performanceRoutes(p,MD_FILTA_CUT,.5f,MD_JAW,.4f,MD_FILTA_CUT,.55f);
            break;
        case 18: // signature hard wavefolded saw + sub, responsive jaw
            osc(0,W_SAW,.73f);osc(1,W_PULSE,.44f,-1,0,.27f);p[P_SUB_LEVEL]=.6f;
            filt(F_LP12,2200,.48f,.24f,.27f);jaw(.73f,.83f,.45f,.32f);
            p[P_DIST_ON]=1;p[P_DIST_DRIVE]=.38f;p[P_DIST_MIX]=.47f;
            amp(.003f,.4f,.8f,.12f);p[P_OUT_VOLUME]=-5;
            performanceRoutes(p,MD_FILTA_CUT,.72f,MD_JAWFOLD,.68f,MD_JAW,.25f);
            break;
        case 19: // rhythmic mutant, stereo pulse/tri hybrid and deliberate phaser motion
            osc(0,W_PULSE,.65f,0,0,.18f);osc(1,W_TRI,.62f,1,12);osc(2,W_SAW,.25f,-1);
            p[P_SUB_LEVEL]=.3f;p[P_UNISON]=3;p[P_UNI_SPREAD]=.95f;
            filt(F_NOTCH,830,.65f);jaw(.45f,.66f,.8f,.24f);
            p[P_PHASER_ON]=1;p[P_PHASER_RATE]=.48f;p[P_PHASER_MIX]=.8f;
            lfo(L_SH,9.5f,MD_PW,.35f);amp(.005f,.3f,.8f,.2f);
            performanceRoutes(p,MD_FILTA_CUT,.7f,MD_JAWFOLD,.52f,MD_JAW,.4f);
            break;
    }
    // Protect all factory patches from out-of-range legacy values.
    for (int i=0;i<P_COUNT;++i) p[i]=clampf(p[i],paramTable()[i].minValue,paramTable()[i].maxValue);
}
} // namespace jw
