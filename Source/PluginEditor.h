#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "UI/TuningLookAndFeel.h"
#include "UI/GlobalSettingsComponent.h"
#include "UI/TemperamentComponent.h"
#include "UI/InharmonicityComponent.h"
#include "UI/IBAComponent.h"
#include "UI/ChordProgressionComponent.h"

class TuningExplorerEditor : public juce::AudioProcessorEditor,
                              public juce::Timer {
public:
    explicit TuningExplorerEditor(TuningExplorerProcessor&);
    ~TuningExplorerEditor() override;
    void paint(juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;
private:
    TuningExplorerProcessor&  processor;
    TuningLookAndFeel         laf;
    GlobalSettingsComponent   globalSettings;
    TemperamentComponent      temperament;
    InharmonicityComponent    inharmonicity;
    IBAComponent              iba;
    ChordProgressionComponent chordProg;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TuningExplorerEditor)
};
