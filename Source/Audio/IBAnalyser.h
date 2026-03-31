#pragma once
#include "AdditiveVoice.h"
#include "Tuning/TuningEngine.h"
#include <juce_audio_basics/juce_audio_basics.h>
#include <string>

namespace Audio {

class IBAnalyser {
public:
    IBAnalyser() = default;
    void prepare         (double sampleRate, int blockSize);
    void play            (int rootMidi, int intervalSemitones, const Tuning::TuningEngine& engine, const std::string& timbre);
    void stop            ();
    void retune          (int rootMidi, int intervalSemitones, const Tuning::TuningEngine& engine);
    void renderNextBlock (juce::AudioBuffer<float>& buffer, int startSample, int numSamples);
    bool isPlaying() const { return playing; }

private:
    AdditiveVoice voices[2];
    bool          playing { false };
};

} // namespace Audio
