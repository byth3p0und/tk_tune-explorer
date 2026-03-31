#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "TuningLookAndFeel.h"
#include "../PluginProcessor.h"

class GlobalSettingsComponent : public juce::Component {
public:
    explicit GlobalSettingsComponent(TuningExplorerProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    TuningExplorerProcessor& processor;
    juce::Label    rootLabel, refLabel, timbreLabel;
    juce::ComboBox rootCombo, timbreCombo;
    juce::TextButton refPresets[5];
    juce::TextEditor refInput;
    void buildRootOptions();
    void onRefPresetClicked(double hz);
    void onRefInputChanged();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(GlobalSettingsComponent)
};
