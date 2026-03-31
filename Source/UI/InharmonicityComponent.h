#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "TuningLookAndFeel.h"
#include "../PluginProcessor.h"

class InharmonicityComponent : public juce::Component,
                                public juce::Slider::Listener {
public:
    explicit InharmonicityComponent(TuningExplorerProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
    void sliderValueChanged(juce::Slider*) override;
private:
    TuningExplorerProcessor& processor;
    juce::TextButton presetOff, presetSlight, presetPiano, presetHeavy;
    juce::Slider     stretchSlider;
    juce::Label      stretchLabel;
    juce::Rectangle<int> graphBounds;
    void drawGraph(juce::Graphics&) const;
    void setStretch(double val);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(InharmonicityComponent)
};
