/*
    JAWBRQR — LEX EDITION
    NeonLookAndFeel.h — identité visuelle : noir profond + accents néon.
    8 thèmes néon sont disponibles (voir NeonTheme).
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <array>

namespace jwui
{

struct NeonTheme
{
    juce::String name;
    juce::Colour accent;
    juce::Colour accent2;
};

inline juce::Colour bgDeep()     { return juce::Colour (0xff05060a); }
inline juce::Colour bgPanel()    { return juce::Colour (0xff0b0e15); }
inline juce::Colour bgPanel2()   { return juce::Colour (0xff11151f); }
inline juce::Colour textMain()   { return juce::Colour (0xffdfe6f2); }
inline juce::Colour textDim()    { return juce::Colour (0xff6c7688); }
inline juce::Colour textFaint()  { return juce::Colour (0xff39414f); }

inline const std::array<NeonTheme, 8>& themes()
{
    static const std::array<NeonTheme, 8> t { {
        { "CYBER CYAN",     juce::Colour (0xff00e5ff), juce::Colour (0xff0a6cff) },
        { "TOXIC GREEN",    juce::Colour (0xff39ff6a), juce::Colour (0xff00b34a) },
        { "ULTRAVIOLET",    juce::Colour (0xffb46bff), juce::Colour (0xff6a1bff) },
        { "BLOOD RED",      juce::Colour (0xffff3b53), juce::Colour (0xffa30016) },
        { "REACTOR ORANGE", juce::Colour (0xffff8a1f), juce::Colour (0xffd14500) },
        { "HOT PINK",       juce::Colour (0xffff4fd8), juce::Colour (0xffb0007a) },
        { "ELECTRIC BLUE",  juce::Colour (0xff4d7cff), juce::Colour (0xff0a2bff) },
        { "ICE WHITE",      juce::Colour (0xffe8f4ff), juce::Colour (0xff7fa6c9) }
    } };
    return t;
}

// Couleurs d'accent par onglet (cahier des charges)
inline juce::Colour tabAccent (int tab)
{
    switch (tab)
    {
        case 0:  return juce::Colour (0xff00e5ff);   // SYNTH  : cyan néon
        case 1:  return juce::Colour (0xffb46bff);   // MOD    : violet néon
        case 2:  return juce::Colour (0xffff8a1f);   // FX     : orange néon
        default: return juce::Colour (0xff39ff6a);   // ARP/SEQ: vert laser
    }
}

class NeonLookAndFeel : public juce::LookAndFeel_V4
{
public:
    NeonLookAndFeel()
    {
        setColour (juce::ResizableWindow::backgroundColourId, bgDeep());
        setColour (juce::PopupMenu::backgroundColourId, bgPanel());
        setColour (juce::PopupMenu::textColourId, textMain());
        setColour (juce::PopupMenu::highlightedBackgroundColourId, accent.withAlpha (0.25f));
        setColour (juce::PopupMenu::highlightedTextColourId, accent);
        setColour (juce::ComboBox::backgroundColourId, bgPanel2());
        setColour (juce::ComboBox::textColourId, textMain());
        setColour (juce::ComboBox::outlineColourId, accent.withAlpha (0.35f));
        setColour (juce::ComboBox::arrowColourId, accent);
        setColour (juce::Label::textColourId, textMain());
        setColour (juce::TextButton::buttonColourId, bgPanel2());
        setColour (juce::TextButton::textColourOnId, accent);
        setColour (juce::TextButton::textColourOffId, textMain());
        setColour (juce::ScrollBar::thumbColourId, accent.withAlpha (0.5f));
        setColour (juce::TooltipWindow::backgroundColourId, bgPanel());
        setColour (juce::TooltipWindow::textColourId, textMain());
        setColour (juce::TooltipWindow::outlineColourId, accent.withAlpha (0.5f));
    }

    juce::Colour accent { 0xff00e5ff };

    //--- boutons rotatifs -----------------------------------------
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float startAngle, float endAngle,
                           juce::Slider& slider) override
    {
        auto area = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (3.0f);
        const float radius = juce::jmin (area.getWidth(), area.getHeight()) * 0.5f;
        const auto centre = area.getCentre();
        const float angle = startAngle + sliderPos * (endAngle - startAngle);
        const bool hot = slider.isMouseOverOrDragging();

        // halo
        if (hot)
        {
            g.setColour (accent.withAlpha (0.10f));
            g.fillEllipse (juce::Rectangle<float> (radius * 2.6f, radius * 2.6f).withCentre (centre));
        }

        // corps
        g.setColour (bgPanel2());
        g.fillEllipse (juce::Rectangle<float> (radius * 1.75f, radius * 1.75f).withCentre (centre));
        g.setColour (juce::Colour (0xff1d2432));
        g.drawEllipse (juce::Rectangle<float> (radius * 1.75f, radius * 1.75f).withCentre (centre), 1.0f);

        // piste
        const float ringR = radius * 0.90f;
        juce::Path track;
        track.addCentredArc (centre.x, centre.y, ringR, ringR, 0.0f, startAngle, endAngle, true);
        g.setColour (juce::Colour (0xff232b3a));
        g.strokePath (track, juce::PathStrokeType (3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // arc de valeur + lueur
        juce::Path arc;
        arc.addCentredArc (centre.x, centre.y, ringR, ringR, 0.0f, startAngle, angle, true);
        g.setColour (accent.withAlpha (0.16f));
        g.strokePath (arc, juce::PathStrokeType (8.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour (accent.withAlpha (0.35f));
        g.strokePath (arc, juce::PathStrokeType (5.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        g.setColour (accent);
        g.strokePath (arc, juce::PathStrokeType (2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // aiguille
        const float pointerLen = radius * 0.62f;
        const juce::Point<float> tip (centre.x + std::sin (angle) * pointerLen,
                                      centre.y - std::cos (angle) * pointerLen);
        g.setColour (accent.brighter (0.4f));
        g.drawLine ({ centre, tip }, hot ? 2.6f : 2.0f);

        g.setColour (accent.withAlpha (0.9f));
        g.fillEllipse (juce::Rectangle<float> (4.0f, 4.0f).withCentre (centre));
    }

    //--- sliders linéaires ----------------------------------------
    void drawLinearSlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float, float, juce::Slider::SliderStyle style,
                           juce::Slider& slider) override
    {
        if (style == juce::Slider::LinearVertical || style == juce::Slider::LinearBarVertical)
        {
            auto area = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height);
            auto track = area.withSizeKeepingCentre (6.0f, area.getHeight());
            g.setColour (juce::Colour (0xff1a2130));
            g.fillRoundedRectangle (track, 3.0f);
            g.setColour (accent.withAlpha (0.85f));
            g.fillRoundedRectangle (track.withTop (sliderPos).reduced (1.0f), 2.5f);

            auto thumb = juce::Rectangle<float> (area.getWidth(), 8.0f).withCentre ({ area.getCentreX(), sliderPos });
            g.setColour (accent.withAlpha (0.25f));
            g.fillRoundedRectangle (thumb.expanded (2.0f), 3.0f);
            g.setColour (accent);
            g.fillRoundedRectangle (thumb, 3.0f);
            return;
        }
        juce::LookAndFeel_V4::drawLinearSlider (g, x, y, width, height, sliderPos, 0, 0, style, slider);
    }

    //--- combo ----------------------------------------------------
    void drawComboBox (juce::Graphics& g, int width, int height, bool,
                       int, int, int, int, juce::ComboBox& box) override
    {
        auto area = juce::Rectangle<float> (0.0f, 0.0f, (float) width, (float) height).reduced (0.5f);
        g.setColour (bgPanel2());
        g.fillRoundedRectangle (area, 4.0f);
        g.setColour (accent.withAlpha (box.isMouseOver() ? 0.8f : 0.35f));
        g.drawRoundedRectangle (area, 4.0f, 1.0f);

        juce::Path arrow;
        const float cx = (float) width - 12.0f, cy = (float) height * 0.5f;
        arrow.startNewSubPath (cx - 4.0f, cy - 2.0f);
        arrow.lineTo (cx, cy + 2.5f);
        arrow.lineTo (cx + 4.0f, cy - 2.0f);
        g.setColour (accent);
        g.strokePath (arrow, juce::PathStrokeType (1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }

    juce::Font getComboBoxFont (juce::ComboBox&) override
    {
        return juce::Font (juce::FontOptions (11.5f).withStyle ("Bold"));
    }

    juce::Font getLabelFont (juce::Label&) override
    {
        return juce::Font (juce::FontOptions (12.0f));
    }

    juce::Font getPopupMenuFont() override
    {
        return juce::Font (juce::FontOptions (13.0f));
    }

    juce::Font getTextButtonFont (juce::TextButton&, int height) override
    {
        return juce::Font (juce::FontOptions (juce::jmin (14.0f, (float) height * 0.55f)).withStyle ("Bold"));
    }

    //--- boutons texte --------------------------------------------
    void drawButtonBackground (juce::Graphics& g, juce::Button& button, const juce::Colour&,
                               bool over, bool down) override
    {
        auto area = button.getLocalBounds().toFloat().reduced (1.0f);
        const bool on = button.getToggleState();
        g.setColour (on ? accent.withAlpha (0.20f) : bgPanel2());
        g.fillRoundedRectangle (area, 4.0f);
        g.setColour (on ? accent.withAlpha (0.9f) : accent.withAlpha (over || down ? 0.6f : 0.28f));
        g.drawRoundedRectangle (area, 4.0f, 1.2f);
        if (on)
        {
            g.setColour (accent.withAlpha (0.12f));
            g.drawRoundedRectangle (area.expanded (1.5f), 5.0f, 2.0f);
        }
    }

    void drawButtonText (juce::Graphics& g, juce::TextButton& button, bool, bool) override
    {
        g.setFont (getTextButtonFont (button, button.getHeight()));
        g.setColour (button.getToggleState() ? accent : textMain().withAlpha (0.85f));
        g.drawFittedText (button.getButtonText(), button.getLocalBounds(), juce::Justification::centred, 1);
    }

    //--- toggles --------------------------------------------------
    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button, bool over, bool) override
    {
        auto area = button.getLocalBounds().toFloat();
        auto led = juce::Rectangle<float> (9.0f, 9.0f).withCentre ({ area.getX() + 6.0f, area.getCentreY() });
        const bool on = button.getToggleState();

        if (on)
        {
            g.setColour (accent.withAlpha (0.20f));
            g.fillEllipse (led.expanded (4.5f));
            g.setColour (accent.withAlpha (0.35f));
            g.fillEllipse (led.expanded (2.5f));
        }
        g.setColour (on ? accent : juce::Colour (0xff2a3341));
        g.fillEllipse (led);

        g.setFont (juce::Font (juce::FontOptions (10.5f).withStyle ("Bold")));
        g.setColour (on ? textMain() : textDim());
        g.drawFittedText (button.getButtonText().toUpperCase(),
                          button.getLocalBounds().withTrimmedLeft (16), juce::Justification::centredLeft, 1);
    }

    void drawPopupMenuBackground (juce::Graphics& g, int width, int height) override
    {
        g.fillAll (bgPanel());
        g.setColour (accent.withAlpha (0.35f));
        g.drawRect (0, 0, width, height, 1);
    }
};

} // namespace jwui

