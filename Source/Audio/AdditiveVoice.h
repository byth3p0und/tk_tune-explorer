#pragma once
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_dsp/juce_dsp.h>
#include <vector>
#include <string>
#include "Tuning/TuningEngine.h"
#include "Constants/Timbres.h"

namespace Audio {

class AdditiveVoice {
public:
    AdditiveVoice() = default;
    void prepare         (double sampleRate, int blockSize);
    void noteOn          (double fundamentalHz, const std::string& timbre, double B, float gainLinear = 0.2f);
    void noteOff         (float releaseTimeSec = 0.08f);
    void retune          (double newFundHz, double newB);
    void renderNextBlock (juce::AudioBuffer<float>& buffer, int startSample, int numSamples);
    bool isActive() const { return active; }

private:
    struct Partial {
        juce::dsp::Oscillator<float> osc;
        float targetGain  { 0.f };
        float currentGain { 0.f };
        int   partialN    { 1 };
    };
    std::vector<Partial>              partials;
    juce::LinearSmoothedValue<float>  masterGain;
    double sampleRate { 44100.0 };
    bool   active     { false };
    void rebuildPartials (const std::string& timbre, double fundHz, double B, float vol);
};

} // namespace Audio
