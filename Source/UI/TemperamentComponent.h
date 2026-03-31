#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "TuningLookAndFeel.h"
#include "../PluginProcessor.h"

class TemperamentComponent : public juce::Component {
public:
    explicit TemperamentComponent(TuningExplorerProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
    void updateRatioDisplay();
private:
    TuningExplorerProcessor&           processor;
    juce::OwnedArray<juce::TextButton> buttons;
    juce::OwnedArray<juce::Label>      ratioLabels;
    std::string selectedName { "Equal" };
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TemperamentComponent)
};
