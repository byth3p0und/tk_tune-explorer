#include "IBAnalyser.h"

namespace Audio {

void IBAnalyser::prepare(double sr, int blockSize) {
    for (auto& v : voices) v.prepare(sr, blockSize);
}

void IBAnalyser::play(int rootMidi, int intervalSemitones,
                      const Tuning::TuningEngine& engine, const std::string& timbre) {
    stop();
    const int midis[2] = { rootMidi, rootMidi + intervalSemitones };
    for (int i = 0; i < 2; ++i)
        voices[i].noteOn(engine.calcFund(midis[i]), timbre, engine.calcRawB(midis[i]), 0.22f);
    playing = true;
}

void IBAnalyser::stop() {
    for (auto& v : voices) v.noteOff(0.08f);
    playing = false;
}

void IBAnalyser::retune(int rootMidi, int intervalSemitones,
                        const Tuning::TuningEngine& engine) {
    const int midis[2] = { rootMidi, rootMidi + intervalSemitones };
    for (int i = 0; i < 2; ++i)
        voices[i].retune(engine.calcFund(midis[i]), engine.calcRawB(midis[i]));
}

void IBAnalyser::renderNextBlock(juce::AudioBuffer<float>& buffer,
                                  int startSample, int numSamples) {
    for (auto& v : voices) v.renderNextBlock(buffer, startSample, numSamples);
}

} // namespace Audio
