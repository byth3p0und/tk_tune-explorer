#include "AdditiveVoice.h"
#include "Tuning/TuningEngine.h"
#include <cmath>
#include <algorithm>

namespace Audio {

void AdditiveVoice::prepare(double sr, int blockSize) {
    sampleRate = sr;
    masterGain.reset(sr, 0.015);
    masterGain.setCurrentAndTargetValue(0.f);
    juce::dsp::ProcessSpec spec { sr, (juce::uint32)blockSize, 1 };
    for (auto& p : partials) p.osc.prepare(spec);
}

void AdditiveVoice::noteOn(double fundHz, const std::string& timbre, double B, float vol) {
    rebuildPartials(timbre, fundHz, B, vol);
    masterGain.setTargetValue(1.f);
    active = true;
}

void AdditiveVoice::noteOff(float releaseTimeSec) {
    masterGain.reset(sampleRate, (double)releaseTimeSec);
    masterGain.setTargetValue(0.f);
}

void AdditiveVoice::retune(double newFundHz, double newB) {
    for (auto& p : partials) {
        const double freq = Tuning::TuningEngine::partialF(newFundHz, p.partialN, newB);
        p.osc.setFrequency((float)freq, true);
    }
}

void AdditiveVoice::renderNextBlock(juce::AudioBuffer<float>& buffer,
                                    int startSample, int numSamples) {
    if (!active) return;
    for (int i = 0; i < numSamples; ++i) {
        const float g = masterGain.getNextValue();
        if (!masterGain.isSmoothing() && g < 1e-6f) { active = false; return; }
        float sample = 0.f;
        for (auto& p : partials) {
            p.currentGain += (p.targetGain - p.currentGain) * 0.01f;
            sample += p.osc.processSample(0.f) * p.currentGain;
        }
        for (int ch = 0; ch < buffer.getNumChannels(); ++ch)
            buffer.addSample(ch, startSample + i, sample * g);
    }
}

void AdditiveVoice::rebuildPartials(const std::string& timbre,
                                    double fundHz, double B, float vol) {
    auto it = Constants::TIMBRES.find(timbre);
    if (it == Constants::TIMBRES.end()) return;
    const auto& tPartials = it->second;
    const float peak = std::max_element(tPartials.begin(), tPartials.end(),
        [](const auto& a, const auto& b){ return a.second < b.second; })->second;
    juce::dsp::ProcessSpec spec { sampleRate, 512, 1 };
    partials.clear();
    partials.reserve(tPartials.size());
    for (const auto& [n, amp] : tPartials) {
        Partial p;
        p.partialN   = n;
        p.targetGain = (amp / peak) * vol;
        p.osc.initialise([](float x){ return std::sin(x); });
        p.osc.prepare(spec);
        p.osc.setFrequency((float)Tuning::TuningEngine::partialF(fundHz, n, B));
        partials.push_back(std::move(p));
    }
}

} // namespace Audio
