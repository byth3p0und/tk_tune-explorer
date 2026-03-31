#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include "TuningLookAndFeel.h"
#include "../PluginProcessor.h"

class ChordProgressionComponent : public juce::Component {
public:
    explicit ChordProgressionComponent(TuningExplorerProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
    void setActiveChordIdx(int idx);
private:
    TuningExplorerProcessor& processor;
    juce::Label    progLabel, speedLabel;
    juce::ComboBox progCombo;
    juce::TextButton playButton, loopButton;
    juce::TextButton speedButtons[5];
    int  activeChordIdx  { -1 };
    int  selectedSpeedMs { 1200 };
    bool looping         { true };
    std::string currentProg;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChordProgressionComponent)
};
