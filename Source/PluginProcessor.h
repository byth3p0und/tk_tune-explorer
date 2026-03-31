#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "Tuning/TuningEngine.h"
#include "Audio/IBAnalyser.h"
#include "Audio/ChordPlayer.h"

class TuningExplorerProcessor : public juce::AudioProcessor {
public:
    TuningExplorerProcessor();
    ~TuningExplorerProcessor() override = default;

    void prepareToPlay  (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void processBlock   (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "Tuning Explorer"; }
    bool acceptsMidi()  const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.5; }
    int  getNumPrograms()    override { return 1; }
    int  getCurrentProgram() override { return 0; }
    void setCurrentProgram  (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName  (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    void setTemperament (const std::string& name);
    void setRefPitch    (double hz);
    void setStretch     (double s);
    void setTimbre      (const std::string& name);
    void setRootMidi    (int midi);
    int  getRootMidi()  const { return rootMidi; }

    void setInterval    (int semitones);
    void ibaPlay();
    void ibaStop();
    bool ibaIsPlaying() const { return ibaAnalyser.isPlaying(); }

    void cpStart (const std::string& progName, int speedMs, bool loop);
    void cpStop  ();
    bool cpIsPlaying()  const { return chordPlayer.isPlaying(); }
    int  cpChordIdx()   const { return chordPlayer.currentChordIdx(); }

    std::function<void(int)> onChordChanged;
    const Tuning::TuningEngine& getTuningEngine() const { return tuningEngine; }

private:
    Tuning::TuningEngine tuningEngine;
    Audio::IBAnalyser    ibaAnalyser;
    Audio::ChordPlayer   chordPlayer;
    std::string currentTimbre { "Organ" };
    int rootMidi      { 60 };
    int intervalSemis { 7 };
    void retuneAllVoices();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TuningExplorerProcessor)
};
