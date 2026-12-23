/*
    JAWBRQR — LEX EDITION
    PluginEditor.h
*/

#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include "PluginProcessor.h"
#include "ui/NeonLookAndFeel.h"

class JawbrqrEditor : public juce::AudioProcessorEditor,
                      private juce::Timer
{
public:
    explicit JawbrqrEditor (JawbrqrProcessor&);
    ~JawbrqrEditor() override;

    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void resized() override;

    class Root;
    Root& getRoot() { return *root; }

private:
    void timerCallback() override;

    JawbrqrProcessor& proc;
    jwui::NeonLookAndFeel lnf;
    std::unique_ptr<Root> root;
    juce::TooltipWindow tooltip { nullptr, 700 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (JawbrqrEditor)
};

