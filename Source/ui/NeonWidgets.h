/*
    JAWBRQR — LEX EDITION
    NeonWidgets.h — composants graphiques du synthétiseur.
*/

#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "NeonLookAndFeel.h"
#include "../dsp/JawbrqrParams.h"
#include "../dsp/JawbrqrDSP.h"

namespace jwui
{

// Formatage lisible des valeurs (Hz, kHz, ms, s, %, dB, demi-tons...)
juce::String formatParamValue (int paramIndex, float value, bool shortForm = false);
juce::String paramShortName (int paramIndex);

//------------------------------------------------------------------
// Bouton rotatif + libellé + valeur
//------------------------------------------------------------------
class NeonKnob : public juce::Component
{
public:
    NeonKnob (juce::AudioProcessorValueTreeState& state, int paramIndex,
              const juce::String& label, juce::Colour accent, int size = 52);
    ~NeonKnob() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void setAccent (juce::Colour c);

    juce::Slider slider;
    int paramIndex;

private:
    juce::String caption;
    juce::Colour accentColour;
    int knobSize;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NeonKnob)
};

//------------------------------------------------------------------
// Sélecteur (choix discrets)
//------------------------------------------------------------------
class NeonChoice : public juce::Component
{
public:
    NeonChoice (juce::AudioProcessorValueTreeState& state, int paramIndex,
                const juce::String& label, juce::Colour accent);
    // Appelé quand l'utilisateur change la sélection (index 0-based)
    std::function<void (int)> onChoiceChanged;
    ~NeonChoice() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void setAccent (juce::Colour c);

    juce::ComboBox combo;

private:
    juce::String caption;
    juce::Colour accentColour;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> attachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NeonChoice)
};

//------------------------------------------------------------------
// Interrupteur LED
//------------------------------------------------------------------
class NeonToggle : public juce::Component
{
public:
    NeonToggle (juce::AudioProcessorValueTreeState& state, int paramIndex,
                const juce::String& label, juce::Colour accent);
    ~NeonToggle() override;

    void resized() override;
    void setAccent (juce::Colour c);

    juce::ToggleButton button;
    std::function<void (bool)> onToggle;

private:
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> attachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NeonToggle)
};

//------------------------------------------------------------------
// Panneau avec titre néon
//------------------------------------------------------------------
class NeonPanel : public juce::Component
{
public:
    NeonPanel (const juce::String& title, juce::Colour accent, int titleHeight = 20);
    void paint (juce::Graphics&) override;
    void setAccent (juce::Colour c) { accentColour = c; repaint(); }
    void setSubtitle (const juce::String& s) { subtitle = s; repaint(); }
    juce::Rectangle<int> getContentBounds() const;

private:
    juce::String panelTitle, subtitle;
    juce::Colour accentColour;
    int headerHeight;
};

//------------------------------------------------------------------
// Barre d'onglets
//------------------------------------------------------------------
class NeonTabBar : public juce::Component
{
public:
    NeonTabBar();
    void paint (juce::Graphics&) override;
    void resized() override;
    void setActiveTab (int index);
    int  getActiveTab() const { return activeTab; }
    std::function<void (int)> onTabChanged;

    juce::OwnedArray<juce::TextButton> tabs;

private:
    int activeTab = 0;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NeonTabBar)
};

//------------------------------------------------------------------
// XY PAD
//------------------------------------------------------------------
class XyPad : public juce::Component, public juce::SettableTooltipClient
{
public:
    XyPad (juce::AudioProcessorValueTreeState& state, juce::Colour accent);
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void setAccent (juce::Colour c) { accentColour = c; repaint(); }
    void refreshFromParams();

private:
    juce::AudioProcessorValueTreeState& apvts;
    juce::Colour accentColour;
    float x = 0.5f, y = 0.5f;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (XyPad)
};

//------------------------------------------------------------------
// Grille de séquence 64 pas
//------------------------------------------------------------------
class StepGrid : public juce::Component,
                 private juce::Timer
{
public:
    class Listener
    {
    public:
        virtual ~Listener() = default;
        virtual void stepEdited (int patternIndex, int stepIndex) = 0;
    };

    StepGrid();
    void paint (juce::Graphics&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;

    void setAccent (juce::Colour c) { accentColour = c; repaint(); }
    void setStep (jw::Step* step) { current = step; repaint(); }
    // v2.1 : repeint immédiatement quand le pas courant change (avant, aucun
    // repeint n'était déclenché : le playhead restait invisible/figé).
    void setPlayhead (int index) { if (index != playhead) { playhead = index; repaint(); } }
    int getSelectedStep() const { return selectedStep; }
    void setPattern (jw::Pattern* p) { pattern = p; }
    void setLength (int len) { length = len; repaint(); }
    void setListener (Listener* l) { listener = l; }

    void setEditMode (int mode) { editMode = mode; }   // 0 = note, 1 = vélocité, 2 = gate

private:
    void timerCallback() override;
    void handleMouse (const juce::MouseEvent&, bool drag);
    int noteToRow (float note) const;
    float rowToNote (int row) const;
    juce::Rectangle<int> cellBounds (int index) const;

    jw::Step* current = nullptr;
    jw::Pattern* pattern = nullptr;
    Listener* listener = nullptr;
    juce::Colour accentColour { 0xff39ff6a };
    int playhead = -1, length = 16, editMode = 0;
    int lastEdited = -1;
    int selectedStep = -1;   // v2.1 : pas sélectionné (édition ACCENT/SLIDE/RATCHET)

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StepGrid)
};

//------------------------------------------------------------------
// Analyseur de spectre / oscilloscope
//------------------------------------------------------------------
class SpectrumView : public juce::Component,
                     private juce::Timer
{
public:
    enum Mode { Spectrum = 0, Scope = 1, Stereo = 2 };
    SpectrumView();
    void paint (juce::Graphics&) override;
    void setAccent (juce::Colour c) { accent = c; repaint(); }
    void setMode (int m) { mode = m; repaint(); }
    int  getMode() const { return mode; }
    // v2.1 : trois sources réelles distinctes (avant, Scope/Stereo
    // dessinaient une fausse sinusoïde inventée, identique dans les 2 modes).
    void setSourceSpectrum (std::function<void (float*, int)> fn) { fetchSpectrum = std::move (fn); }
    void setSourceScope (std::function<void (float*, float*, int)> fn) { fetchScope = std::move (fn); }

private:
    void timerCallback() override;
    juce::Colour accent { 0xff00e5ff };
    int mode = 0;
    std::vector<float> values;     // spectre 0..1
    std::vector<float> scopeL, scopeR;  // formes d'onde -1..+1
    std::function<void (float*, int)> fetchSpectrum;
    std::function<void (float*, float*, int)> fetchScope;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpectrumView)
};

} // namespace jwui

