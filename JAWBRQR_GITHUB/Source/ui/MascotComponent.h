/*
    JAWBRQR — LEX EDITION  ·  v2.1
    MascotComponent.h — mascotte « JAWBRQR » fidèle à la planche de référence :
    grosse tête ronde jaune/orange/rouge, casquette violette à pointes avec
    visière lime et logo « J! », yeux écarquillés, joues roses qui rougissent,
    sourire à dents serrées. 10 expressions pilotées par l'intensité
    (JAWBREAKER + niveau audio) : CHILL, CLENCH, TENSION, ANGRY, RAGE,
    FURIOUS, OVERHEAT, POSSESSED, CRITICAL.
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace jwui
{

class MascotComponent : public juce::Component,
                        private juce::Timer
{
public:
    MascotComponent();

    void setAccent (juce::Colour c) { accent = c; repaint(); }
    void setIntensity (float amount) { targetIntensity = juce::jlimit (0.0f, 1.0f, amount); }
    void setActive (bool a) { active = a; }
    juce::String getExpressionName() const;
    float getIntensity() const { return intensity; }

    void paint (juce::Graphics&) override;

private:
    void timerCallback() override;

    float intensity = 0.0f, targetIntensity = 0.0f;
    float pulse = 0.0f;
    bool  active = false;
    juce::Colour accent { 0xffc8f31d };   // lime de la visière / logo
};

} // namespace jwui
