/*
    JAWBRQR — LEX EDITION
    NeonWidgets.cpp
*/

#include "NeonWidgets.h"
#include "../dsp/JawbrqrEngine.h"

namespace jwui
{

using namespace juce;

//------------------------------------------------------------------
String formatParamValue (int paramIndex, float value, bool shortForm)
{
    using namespace jw;
    auto hz = [shortForm] (float v) -> String
    {
        if (shortForm) return v >= 1000.0f ? String (v / 1000.0f, 1) + "k" : String ((int) v);
        return v >= 1000.0f ? String (v / 1000.0f, 2) + " kHz" : String (v, 1) + " Hz";
    };
    auto sec = [shortForm] (float v) -> String
    {
        if (shortForm) return v < 1.0f ? String ((int) (v * 1000.0f)) + "m" : String (v, 2) + "s";
        return v < 1.0f ? String (v * 1000.0f, 1) + " ms" : String (v, 3) + " s";
    };
    auto pct = [shortForm] (float v) -> String
    {
        return shortForm ? String ((int) std::lround (v * 100.0f)) : String (std::lround (v * 100.0f)) + " %";
    };

    switch (paramIndex)
    {
        case P_OSC1_WAVE: case P_OSC2_WAVE: case P_OSC3_WAVE:
            return oscWaveNames()[jlimit (0, 4, (int) std::lround (value))];
        case P_SUB_WAVE:  return subWaveNames()[jlimit (0, 2, (int) std::lround (value))];
        case P_ROUTING:   return routingNames()[jlimit (0, 2, (int) std::lround (value))];
        case P_FLTA_TYPE: case P_FLTB_TYPE:
            return filterNames()[jlimit (0, 5, (int) std::lround (value))];
        case P_VOICE_MODE: return voiceModeNames()[jlimit (0, 2, (int) std::lround (value))];
        case P_LFO1_SHAPE: case P_LFO2_SHAPE:
            return lfoShapeNames()[jlimit (0, 5, (int) std::lround (value))];
        case P_QUALITY_MODE: return qualityNames()[jlimit (0, 3, (int) std::lround (value))];
        case P_SC_MODE:   return scModeNames()[jlimit (0, 2, (int) std::lround (value))];
        case P_ARP_MODE:  return arpModeNames()[jlimit (0, 3, (int) std::lround (value))];
        case P_CHORD_TYPE: return chordNames()[jlimit (0, 7, (int) std::lround (value))];

        case P_FLTA_CUTOFF: case P_FLTB_CUTOFF: case P_EQ_MIDFREQ: case P_SUB_CUT:
            return hz (value);
        case P_LFO1_RATE: case P_LFO2_RATE: case P_CHORUS_RATE: case P_PHASER_RATE:
            return String (value, 2) + " Hz";

        case P_AMP_A: case P_AMP_D: case P_AMP_R:
        case P_FENV_A: case P_FENV_D: case P_FENV_R:
        case P_MENV_A: case P_MENV_D: case P_MENV_R:
        case P_PUNCH_DECAY: case P_GLIDE: case P_DELAY_TIME: case P_SC_RELEASE:
            return sec (value);
        case P_COMP_ATT: case P_COMP_REL:
            return String (value, 0) + " ms";
        case P_DELAY_SYNC: return value > 0.5f ? "SYNC" : "FREE";

        case P_OSC1_LEVEL: case P_OSC2_LEVEL: case P_OSC3_LEVEL: case P_SUB_LEVEL:
        case P_NOISE_LEVEL: case P_FLTA_RES: case P_FLTB_RES: case P_FLTA_DRIVE:
        case P_FLTB_DRIVE: case P_FLTB_MIX: case P_AMP_S: case P_FENV_S: case P_MENV_S:
        case P_UNI_DETUNE: case P_UNI_SPREAD: case P_LFO1_DEPTH: case P_LFO2_DEPTH:
        case P_JAW_AMOUNT: case P_JAW_FOLD: case P_JAW_TONE: case P_JAW_FEEDBACK: case P_JAW_MIX:
        case P_PUNCH_AMOUNT: case P_PUNCH_TONE: case P_DIST_DRIVE: case P_DIST_TONE:
        case P_DIST_MIX: case P_BIT_MIX: case P_CHORUS_DEPTH: case P_CHORUS_MIX:
        case P_PHASER_DEPTH: case P_PHASER_FB: case P_PHASER_MIX: case P_DELAY_FB:
        case P_DELAY_MIX: case P_DELAY_TONE: case P_REVERB_SIZE: case P_REVERB_DECAY:
        case P_REVERB_DAMP: case P_REVERB_WIDTH: case P_REVERB_MIX: case P_SC_AMOUNT:
        case P_ARP_GATE: case P_ARP_SWING: case P_ACID_MODE:
        case P_MACRO1: case P_MACRO2: case P_MACRO3: case P_MACRO4:
        case P_NOISE_COLOR:
            return pct (value);

        case P_FLTA_ENV: case P_FLTB_ENV:
            return String (std::lround (value * 100.0f)) + " %";
        case P_OUT_VOLUME: case P_EQ_LOW: case P_EQ_MID: case P_EQ_HIGH:
        case P_COMP_THRESH: case P_COMP_MAKEUP:
            return String (value, 1) + " dB";
        case P_OUT_PAN:
            return value == 0.0f ? "C" : (value < 0.0f ? String (-value * 100.0f, 0) + " L"
                                                       : String (value * 100.0f, 0) + " R");
        case P_OSC1_DETUNE: case P_OSC2_DETUNE: case P_OSC3_DETUNE:
            return String (value, 1) + " ct";
        case P_OSC1_OCT: case P_OSC2_OCT: case P_OSC3_OCT:
            return String ((int) std::lround (value)) + " oct";
        case P_BEND_RANGE: case P_PITCH_ENV:
            return String (std::lround (value)) + " st";
        case P_POLY: case P_UNISON: case P_ARP_OCTAVES: case P_SEQ_LENGTH: case P_SEQ_ROOT:
            return String ((int) std::lround (value));
        case P_MOD1_AMT: case P_MOD2_AMT: case P_MOD3_AMT: case P_MOD4_AMT:
        case P_MOD5_AMT: case P_MOD6_AMT: case P_MOD7_AMT: case P_MOD8_AMT:
            return String (std::lround (value * 100.0f)) + " %";
        case P_BIT_BITS:
            return String ((int) std::lround (value)) + " bit";
        case P_BIT_DOWN:
            return "x" + String ((int) std::lround (value));
        case P_COMP_RATIO:
            return String (value, 1) + ":1";
        default:
            break;
    }

    if (paramIndex >= P_MOD1_SRC && paramIndex < P_MOD1_SRC + 24)
    {
        const int slot = (paramIndex - P_MOD1_SRC) % 3;
        const int val = jlimit (0, 15, (int) std::lround (value));
        if (slot == 0) return modSourceNames()[val];
        if (slot == 1) return modDestNames()[jlimit (0, 19, val)];
    }
    if (paramIndex >= P_OSC1_PW && paramIndex <= P_OSC3_PW)
        return String (value * 100.0f, 1) + " %";

    return String (value, 2);
}

String paramShortName (int paramIndex) { return String (jw::paramTable()[paramIndex].name); }

//------------------------------------------------------------------
// NeonKnob
//------------------------------------------------------------------
NeonKnob::NeonKnob (AudioProcessorValueTreeState& state, int idx, const String& label,
                    Colour accent, int size)
    : paramIndex (idx), caption (label), accentColour (accent), knobSize (size)
{
    slider.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
    slider.setRotaryParameters (MathConstants<float>::pi * 1.22f,
                                MathConstants<float>::pi * 2.78f, true);
    slider.setDoubleClickReturnValue (true,
        jw::paramTable()[idx].defaultValue);
    slider.setColour (Slider::rotarySliderFillColourId, accent);
    addAndMakeVisible (slider);
    attachment = std::make_unique<AudioProcessorValueTreeState::SliderAttachment> (state, jw::paramTable()[idx].id, slider);
    slider.onValueChange = [this] { repaint(); };
}

NeonKnob::~NeonKnob() = default;

void NeonKnob::setAccent (Colour c) { accentColour = c; slider.setColour (Slider::rotarySliderFillColourId, c); repaint(); }

void NeonKnob::resized()
{
    auto area = getLocalBounds();
    area.removeFromTop (12);      // libellé
    area.removeFromBottom (13);   // valeur
    slider.setBounds (area.withSizeKeepingCentre (area.getHeight(), area.getHeight()));
}

void NeonKnob::paint (Graphics& g)
{
    auto area = getLocalBounds();

    g.setFont (Font (FontOptions (9.0f).withStyle ("Bold")));
    g.setColour (textDim());
    g.drawFittedText (caption.toUpperCase(), area.removeFromTop (11), Justification::centred, 1);

    g.setFont (Font (FontOptions (10.0f).withStyle ("Bold")));
    g.setColour (accentColour);
    const auto text = formatParamValue (paramIndex, (float) slider.getValue(), true);
    g.drawFittedText (text, getLocalBounds().removeFromBottom (13), Justification::centred, 1);
}

//------------------------------------------------------------------
// NeonChoice
//------------------------------------------------------------------
NeonChoice::NeonChoice (AudioProcessorValueTreeState& state, int idx, const String& label, Colour accent)
    : caption (label), accentColour (accent)
{
    combo.setJustificationType (Justification::centred);
    // v2.1 — CORRECTIF PRINCIPAL « aucun choix de wave » :
    // ComboBoxParameterAttachment (JUCE) NE REMPLIT PAS les items de la
    // ComboBox ; il ne fait qu'indexer dans ceux qui existent déjà.
    // Sans ce remplissage, TOUTES les listes (waveforms OSC/SUB, filtres,
    // LFO, ARP...) étaient vides et impossibles à changer.
    const auto list = jw::choiceListForParam (idx);
    for (int i = 0; i < list.count; ++i)
        combo.addItem (list.names[i], i + 1);
    addAndMakeVisible (combo);
    attachment = std::make_unique<AudioProcessorValueTreeState::ComboBoxAttachment> (state, jw::paramTable()[idx].id, combo);
    combo.onChange = [this]
    {
        repaint();
        if (onChoiceChanged) onChoiceChanged (combo.getSelectedItemIndex());
    };
}

NeonChoice::~NeonChoice() = default;

void NeonChoice::setAccent (Colour c) { accentColour = c; combo.setColour (ComboBox::outlineColourId, c.withAlpha (0.35f)); repaint(); }

void NeonChoice::resized()
{
    auto area = getLocalBounds();
    if (caption.isNotEmpty()) area.removeFromTop (11);
    combo.setBounds (area);
}

void NeonChoice::paint (Graphics& g)
{
    g.setFont (Font (FontOptions (9.0f).withStyle ("Bold")));
    g.setColour (textDim());
    g.drawFittedText (caption.toUpperCase(), getLocalBounds().removeFromTop (11), Justification::centred, 1);
}

//------------------------------------------------------------------
// NeonToggle
//------------------------------------------------------------------
NeonToggle::NeonToggle (AudioProcessorValueTreeState& state, int idx, const String& label, Colour accent)
{
    button.setButtonText (label);
    button.setClickingTogglesState (true);   // v2.1 : explicite (cases à cocher)
    button.setColour (ToggleButton::tickColourId, accent);
    addAndMakeVisible (button);
    attachment = std::make_unique<AudioProcessorValueTreeState::ButtonAttachment> (state, jw::paramTable()[idx].id, button);
    button.onClick = [this] { if (onToggle) onToggle (button.getToggleState()); repaint(); };
}

NeonToggle::~NeonToggle() = default;

void NeonToggle::resized() { button.setBounds (getLocalBounds()); }
void NeonToggle::setAccent (Colour c) { button.setColour (ToggleButton::tickColourId, c); }

//------------------------------------------------------------------
// NeonPanel
//------------------------------------------------------------------
NeonPanel::NeonPanel (const String& title, Colour accent, int titleHeight)
    : panelTitle (title), accentColour (accent), headerHeight (titleHeight)
{
    setInterceptsMouseClicks (false, true);
}

void NeonPanel::paint (Graphics& g)
{
    auto area = getLocalBounds().toFloat();

    g.setColour (bgPanel());
    g.fillRoundedRectangle (area, 6.0f);

    // liseré néon
    g.setColour (accentColour.withAlpha (0.10f));
    g.drawRoundedRectangle (area.expanded (1.0f), 7.0f, 3.0f);
    g.setColour (accentColour.withAlpha (0.32f));
    g.drawRoundedRectangle (area.reduced (0.5f), 6.0f, 1.0f);

    // barre de titre
    auto title = getLocalBounds().removeFromTop (headerHeight);
    g.setColour (accentColour.withAlpha (0.06f));
    g.fillRect (title);

    g.setFont (Font (FontOptions (10.5f).withStyle ("Bold")));
    g.setColour (accentColour.withAlpha (0.95f));
    g.drawFittedText (panelTitle.toUpperCase(), title.reduced (8, 0), Justification::centredLeft, 1);

    if (subtitle.isNotEmpty())
    {
        g.setFont (Font (FontOptions (9.0f)));
        g.setColour (textFaint());
        g.drawFittedText (subtitle, title.reduced (8, 0), Justification::centredRight, 1);
    }

    g.setColour (accentColour.withAlpha (0.22f));
    g.fillRect (title.getX() + 6, title.getBottom() - 1, title.getWidth() - 12, 1);
}

Rectangle<int> NeonPanel::getContentBounds() const
{
    return getLocalBounds().withTrimmedTop (headerHeight).reduced (6, 4);
}

//------------------------------------------------------------------
// NeonTabBar
//------------------------------------------------------------------
NeonTabBar::NeonTabBar()
{
    static const char* names[] = { "SYNTH", "MOD", "FX", "ARP / SEQ" };
    for (int i = 0; i < 4; ++i)
    {
        auto* b = new TextButton (names[i]);
        b->setClickingTogglesState (false);
        b->onClick = [this, i]
        {
            setActiveTab (i);
            if (onTabChanged) onTabChanged (i);
        };
        addAndMakeVisible (b);
        tabs.add (b);
    }
    setActiveTab (0);
}

void NeonTabBar::resized()
{
    auto area = getLocalBounds();
    const int w = area.getWidth() / 4;
    for (int i = 0; i < 4; ++i)
        tabs[i]->setBounds (area.removeFromLeft (i == 3 ? area.getWidth() : w).reduced (3, 2));
}

void NeonTabBar::setActiveTab (int index)
{
    activeTab = index;
    for (int i = 0; i < tabs.size(); ++i)
        tabs[i]->setToggleState (i == index, dontSendNotification);
    repaint();
}

void NeonTabBar::paint (Graphics& g)
{
    auto area = getLocalBounds();
    g.setColour (Colour (0xff080a10));
    g.fillRect (area);

    // soulignement de l'onglet actif avec la couleur de l'onglet
    auto b = tabs[activeTab]->getBounds().toFloat();
    g.setColour (tabAccent (activeTab));
    g.fillRect (b.withHeight (2.0f).withY (b.getBottom() + 1.0f).reduced (6.0f, 0.0f));
    g.setColour (tabAccent (activeTab).withAlpha (0.12f));
    g.fillRect (b.reduced (4.0f, 0.0f));
}

//------------------------------------------------------------------
// XyPad
//------------------------------------------------------------------
XyPad::XyPad (AudioProcessorValueTreeState& state, Colour accent)
    : apvts (state), accentColour (accent)
{
    refreshFromParams();
}

void XyPad::refreshFromParams()
{
    if (auto* px = apvts.getRawParameterValue (jw::paramTable()[jw::P_XY_X].id)) x = px->load();
    if (auto* py = apvts.getRawParameterValue (jw::paramTable()[jw::P_XY_Y].id)) y = py->load();
    repaint();
}

void XyPad::mouseDown (const MouseEvent& e) { mouseDrag (e); }
void XyPad::mouseDrag (const MouseEvent& e)
{
    auto area = getLocalBounds().toFloat().reduced (6.0f);
    x = jlimit (0.0f, 1.0f, (e.position.x - area.getX()) / area.getWidth());
    y = jlimit (0.0f, 1.0f, 1.0f - (e.position.y - area.getY()) / area.getHeight());

    auto setParam = [this] (int idx, float v01)
    {
        if (auto* p = apvts.getParameter (jw::paramTable()[idx].id))
            p->setValueNotifyingHost (p->convertTo0to1 (v01));
    };
    setParam (jw::P_XY_X, x);
    setParam (jw::P_XY_Y, y);
    repaint();
}

void XyPad::paint (Graphics& g)
{
    auto area = getLocalBounds().toFloat().reduced (6.0f);

    g.setColour (Colour (0xff080b11));
    g.fillRoundedRectangle (area, 5.0f);

    // grille
    g.setColour (accentColour.withAlpha (0.10f));
    for (int i = 1; i < 4; ++i)
    {
        const float fx = area.getX() + area.getWidth() * (float) i / 4.0f;
        const float fy = area.getY() + area.getHeight() * (float) i / 4.0f;
        g.drawVerticalLine ((int) fx, area.getY(), area.getBottom());
        g.drawHorizontalLine ((int) fy, area.getX(), area.getRight());
    }

    g.setColour (accentColour.withAlpha (0.35f));
    g.drawRoundedRectangle (area, 5.0f, 1.0f);

    const Point<float> p (area.getX() + x * area.getWidth(), area.getY() + (1.0f - y) * area.getHeight());
    g.setColour (accentColour.withAlpha (0.15f));
    g.fillEllipse (Rectangle<float> (34.0f, 34.0f).withCentre (p));
    g.setColour (accentColour.withAlpha (0.55f));
    g.fillEllipse (Rectangle<float> (16.0f, 16.0f).withCentre (p));
    g.setColour (accentColour);
    g.fillEllipse (Rectangle<float> (7.0f, 7.0f).withCentre (p));

    g.setFont (Font (FontOptions (8.5f).withStyle ("Bold")));
    g.setColour (textFaint());
    g.drawText ("X", (int) area.getRight() - 12, (int) area.getBottom() - 14, 10, 10, Justification::centred);
    g.drawText ("Y", (int) area.getX() + 3, (int) area.getY() + 2, 10, 10, Justification::centred);
}

//------------------------------------------------------------------
// StepGrid
//------------------------------------------------------------------
StepGrid::StepGrid()
{
    startTimerHz (24);
}

Rectangle<int> StepGrid::cellBounds (int index) const
{
    auto area = getLocalBounds().reduced (4);
    area.removeFromTop (12);
    const int cols = 16;
    const int rows = (length + cols - 1) / cols;
    if (rows <= 0) return {};
    const int cw = area.getWidth() / cols;
    const int rh = area.getHeight() / std::max (1, std::min (4, rows));
    const int r = index / cols;
    const int c = index % cols;
    return { area.getX() + c * cw, area.getY() + r * rh, cw, rh };
}

int StepGrid::noteToRow (float note) const
{
    // 4 rangées : 0, +3, +7, +12 demi-tons
    static const float notes[4] = { 0.0f, 3.0f, 7.0f, 12.0f };
    int best = 0; float dist = 1e9f;
    for (int i = 0; i < 4; ++i)
    {
        const float d = std::fabs (notes[i] - note);
        if (d < dist) { dist = d; best = i; }
    }
    return best;
}

float StepGrid::rowToNote (int row) const
{
    static const float notes[4] = { 0.0f, 3.0f, 7.0f, 12.0f };
    return notes[jlimit (0, 3, row)];
}

void StepGrid::handleMouse (const MouseEvent& e, bool drag)
{
    if (pattern == nullptr) return;
    const int cols = 16;
    auto area = getLocalBounds().reduced (4);
    area.removeFromTop (12);
    const int rows = std::max (1, std::min (4, (length + cols - 1) / cols));
    const int cw = area.getWidth() / cols;
    const int rh = area.getHeight() / rows;

    const int c = (e.x - area.getX()) / std::max (1, cw);
    const int r = (e.y - area.getY()) / std::max (1, rh);
    if (c < 0 || c >= cols || r < 0 || r >= rows) return;
    const int index = r * cols + c;
    if (index >= jw::kNumSteps || index >= length) return;   // v2.1 : pas au-delà de la longueur

    selectedStep = index;
    auto& st = pattern->steps[index];
    const bool rightClick = e.mods.isRightButtonDown();
    const bool enteredCell = (index != lastEdited);

    if (! drag)
    {
        // clic simple : toggle on/off (clic droit : efface uniquement)
        lastEdited = index;
        if (editMode == 0)
        {
            if (rightClick) st.on = false;
            else st.on = ! st.on;
        }
        else if (! rightClick)
        {
            if (editMode == 1) st.vel = jlimit (0.05f, 1.0f, st.vel + 0.1f);
            else               st.gate = jlimit (0.05f, 1.0f, st.gate + 0.1f);
        }
    }
    else if (enteredCell)
    {
        // v2.1 : le drag PEINT (active) au lieu de toggler chaque case
        // traversée — comportement attendu d'un séquenceur à pas.
        lastEdited = index;
        if (editMode == 0)
        {
            st.on = ! rightClick;
        }
        else
        {
            if (editMode == 1) st.vel = jlimit (0.05f, 1.0f, st.vel + (rightClick ? -0.1f : 0.1f));
            else               st.gate = jlimit (0.05f, 1.0f, st.gate + (rightClick ? -0.1f : 0.1f));
        }
    }

    if (editMode == 0 && st.on)
    {
        // v2.1 : la note se choisit à la HAUTEUR du clic dans la case
        // (haut = +12, puis +7, +3, bas = 0) au lieu de dépendre de la
        // rangée de la grille — impossible à utiliser à 16 pas (1 rangée).
        const float cellY = (float) (area.getY() + r * rh);
        const float frac = rh > 0 ? jlimit (0.0f, 1.0f, ((float) e.y - cellY) / (float) rh) : 1.0f;
        st.note = (frac < 0.25f) ? 12.0f : (frac < 0.5f) ? 7.0f : (frac < 0.75f) ? 3.0f : 0.0f;
    }

    if (listener) listener->stepEdited (0, index);
    repaint();
}

void StepGrid::mouseDown (const MouseEvent& e) { handleMouse (e, false); }
void StepGrid::mouseDrag (const MouseEvent& e) { handleMouse (e, true); }
void StepGrid::timerCallback()
{
    // v2.1 : le repaint du playhead est assuré par setPlayhead() ;
    // le timer ne sert plus qu'à garder l'affichage frais (sécurité).
    repaint();
}

void StepGrid::paint (Graphics& g)
{
    auto area = getLocalBounds().reduced (4);
    auto header = area.removeFromTop (12);

    g.setFont (Font (FontOptions (8.0f).withStyle ("Bold")));
    for (int i = 0; i < 16; ++i)
    {
        const int x = header.getX() + i * header.getWidth() / 16;
        g.setColour ((i % 4) == 0 ? accentColour.withAlpha (0.8f) : textFaint());
        g.drawText (String (i + 1), x, header.getY(), header.getWidth() / 16, header.getHeight(),
                    Justification::centred);
    }

    const int cols = 16;
    const int rows = std::max (1, std::min (4, (length + cols - 1) / cols));
    const int cw = area.getWidth() / cols;
    const int rh = area.getHeight() / rows;

    if (pattern == nullptr) return;

    for (int index = 0; index < length && index < jw::kNumSteps; ++index)
    {
        const int r = index / cols;
        const int c = index % cols;
        Rectangle<int> cell (area.getX() + c * cw, area.getY() + r * rh, cw, rh);
        auto inner = cell.reduced (2, 2);
        const auto& st = pattern->steps[index];

        const bool isPlayhead = (index == playhead);
        const bool beat = (index % 4) == 0;

        g.setColour (st.on ? accentColour.withAlpha (0.20f + st.vel * 0.35f)
                           : Colour (0xff10141c));
        g.fillRoundedRectangle (inner.toFloat(), 2.5f);

        if (st.on)
        {
            g.setColour (accentColour.withAlpha (beat ? 0.95f : 0.55f));
            g.drawRoundedRectangle (inner.toFloat(), 2.5f, 1.2f);

            // note relative
            g.setFont (Font (FontOptions (8.5f).withStyle ("Bold")));
            g.setColour (accentColour);
            g.drawText (String ((int) std::lround (st.note)),
                        inner.withTrimmedTop (inner.getHeight() / 2), Justification::centred);

            // accent / slide / ratchet
            if (st.accent) { g.setColour (Colour (0xffffffff)); g.fillEllipse ((float) inner.getX() + 3.0f, (float) inner.getY() + 3.0f, 3.0f, 3.0f); }
            if (st.slide)  { g.setColour (accentColour.brighter (0.6f)); g.fillRect (inner.getRight() - 5, inner.getY() + 3, 2, inner.getHeight() - 6); }
            if (st.ratchet > 1) { g.setColour (accentColour.withAlpha (0.7f)); g.fillRect (inner.getX() + 3, inner.getBottom() - 5, inner.getWidth() - 6, 2); }
        }
        else
        {
            g.setColour (Colour (0xff1b2230));
            g.drawRoundedRectangle (inner.toFloat(), 2.5f, 1.0f);
        }

        if (isPlayhead)
        {
            g.setColour (Colour (0xffffffff).withAlpha (0.85f));
            g.drawRoundedRectangle (inner.expanded (1).toFloat(), 3.5f, 1.5f);
        }
    }
}

//------------------------------------------------------------------
// SpectrumView — v2.1 : trois visualisations RÉELLES et distinctes.
//   SPECTRUM : FFT logarithmique (grave bien visible)
//   SCOPE    : formes d'onde L (accent) et R (secondaire) autour du centre
//   STEREO   : vectorescope / Lissajous (X = L, Y = R)
// Avant : Scope et Stereo dessinaient la même fausse sinusoïde générée
// localement, sans jamais lire l'audio.
//------------------------------------------------------------------
SpectrumView::SpectrumView()
{
    values.assign (128, 0.0f);
    scopeL.assign (512, 0.0f);
    scopeR.assign (512, 0.0f);
    startTimerHz (30);
}

void SpectrumView::timerCallback()
{
    if (mode == Spectrum)
    {
        if (fetchSpectrum) fetchSpectrum (values.data(), (int) values.size());
        else for (auto& v : values) v *= 0.94f;
    }
    else
    {
        if (fetchScope) fetchScope (scopeL.data(), scopeR.data(), (int) scopeL.size());
        else
        {
            for (auto& v : scopeL) v *= 0.9f;
            for (auto& v : scopeR) v *= 0.9f;
        }
    }
    repaint();
}

void SpectrumView::paint (Graphics& g)
{
    auto area = getLocalBounds().toFloat();
    g.setColour (Colour (0xff070a0f));
    g.fillRoundedRectangle (area, 4.0f);
    g.setColour (accent.withAlpha (0.25f));
    g.drawRoundedRectangle (area, 4.0f, 1.0f);

    auto inner = area.reduced (3.0f);
    const Colour accent2 (0xffb46bff);   // violet : canal droit

    // grille
    g.setColour (accent.withAlpha (0.07f));
    for (int i = 1; i < 4; ++i)
    {
        const float y = inner.getY() + inner.getHeight() * (float) i / 4.0f;
        g.drawHorizontalLine ((int) y, inner.getX(), inner.getRight());
    }
    for (int i = 1; i < 4; ++i)
    {
        const float x = inner.getX() + inner.getWidth() * (float) i / 4.0f;
        g.drawVerticalLine ((int) x, inner.getY(), inner.getBottom());
    }

    if (mode == Stereo)
    {
        // --- vectorescope : X = L, Y = R ---
        const auto centre = inner.getCentre();
        const float radius = jmin (inner.getWidth(), inner.getHeight()) * 0.5f;
        g.setColour (accent.withAlpha (0.12f));
        g.drawEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f, 1.0f);
        g.setColour (accent.withAlpha (0.08f));
        g.drawEllipse (centre.x - radius * 0.5f, centre.y - radius * 0.5f, radius, radius, 1.0f);
        g.setColour (accent.withAlpha (0.20f));
        g.drawLine ({ centre.x - radius, centre.y, centre.x + radius, centre.y }, 1.0f);
        g.drawLine ({ centre.x, centre.y - radius, centre.x, centre.y + radius }, 1.0f);

        const int n = (int) scopeL.size();
        Path p;
        bool started = false;
        for (int i = 0; i < n; i += 2)
        {
            const float x = centre.x + jlimit (-1.0f, 1.0f, scopeL[(size_t) i]) * radius * 0.92f;
            const float y = centre.y - jlimit (-1.0f, 1.0f, scopeR[(size_t) i]) * radius * 0.92f;
            if (! started) { p.startNewSubPath (x, y); started = true; }
            else p.lineTo (x, y);
        }
        g.setColour (accent.withAlpha (0.75f));
        g.strokePath (p, PathStrokeType (1.1f));
    }
    else if (mode == Scope)
    {
        // --- oscilloscope : L et R autour de la ligne médiane ---
        const float midY = inner.getCentreY();
        g.setColour (accent.withAlpha (0.25f));
        g.drawHorizontalLine ((int) midY, inner.getX(), inner.getRight());

        auto drawWave = [&] (const std::vector<float>& data, Colour col, float ampScale)
        {
            const int n = (int) data.size();
            Path p;
            p.startNewSubPath (inner.getX(), midY);
            for (int i = 0; i < n; ++i)
            {
                const float x = inner.getX() + inner.getWidth() * (float) i / (float) (n - 1);
                const float y = midY - jlimit (-1.0f, 1.0f, data[(size_t) i]) * inner.getHeight() * 0.46f * ampScale;
                p.lineTo (x, y);
            }
            p.lineTo (inner.getRight(), midY);
            g.setColour (col.withAlpha (0.65f));
            g.strokePath (p, PathStrokeType (1.1f));
        };
        drawWave (scopeR, accent2, 1.0f);
        drawWave (scopeL, accent, 1.0f);
    }
    else
    {
        // --- spectre rempli ---
        const int n = (int) values.size();
        Path p;
        p.startNewSubPath (inner.getX(), inner.getBottom());
        for (int i = 0; i < n; ++i)
        {
            const float x = inner.getX() + inner.getWidth() * (float) i / (float) (n - 1);
            const float v = jlimit (0.0f, 1.0f, values[(size_t) i]);
            const float y = inner.getBottom() - v * inner.getHeight();
            if (i == 0) p.startNewSubPath (x, y); else p.lineTo (x, y);
        }
        p.lineTo (inner.getRight(), inner.getBottom());
        p.closeSubPath();

        g.setGradientFill (ColourGradient (accent.withAlpha (0.45f), inner.getCentreX(), inner.getY(),
                                           accent.withAlpha (0.02f), inner.getCentreX(), inner.getBottom(), false));
        g.fillPath (p);
        g.setColour (accent.withAlpha (0.9f));
        g.strokePath (p, PathStrokeType (1.2f));
    }

    g.setFont (Font (FontOptions (8.0f).withStyle ("Bold")));
    g.setColour (textFaint());
    const char* label = mode == Spectrum ? "SPECTRUM" : (mode == Scope ? "SCOPE  L+R" : "STEREO · LISSAJOUS");
    g.drawText (label, getLocalBounds().reduced (6), Justification::topRight);
}

} // namespace jwui

