#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "TuningLookAndFeel.h"
#include "../PluginProcessor.h"

class IBAComponent : public juce::Component {
public:
    explicit IBAComponent(TuningExplorerProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
    void updateReadouts();
private:
    TuningExplorerProcessor& processor;
    juce::Label      intervalLabel;
    juce::ComboBox   intervalCombo;
    juce::TextButton playButton;
    juce::Label note1Label, note1Hz, note2Label, note2Hz;
    juce::Label beatRateLabel, beatRateVal, beatPeriodVal;
    juce::Label partialsLabel, partialsVal, beatQualLabel;
    float beatSeverity { 0.f };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(IBAComponent)
};
