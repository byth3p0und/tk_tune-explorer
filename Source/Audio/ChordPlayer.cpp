#include "ChordPlayer.h"
#include <algorithm>

namespace Audio {

void ChordPlayer::prepare(double sr, int blockSize) {
    sampleRate = sr;
    voices.resize(MAX_NOTES_PER_CHORD);
    for (auto& v : voices) v.prepare(sr, blockSize);
}

void ChordPlayer::start(const std::string& progName, int root, int speedMs,
                        bool loop, const Tuning::TuningEngine& engine, const std::string& tmb) {
    stop();
    auto it = Constants::CHORD_PROGRESSIONS.find(progName);
    if (it == Constants::CHORD_PROGRESSIONS.end()) return;
    progression = it->second; rootMidi = root; looping = loop; timbre = tmb;
    chordIdx = 0; sampleCounter = 0;
    samplesPerChord = (int)(sampleRate * speedMs / 1000.0);
    playing = true;
    triggerChord(progression[0], engine, timbre);
    if (onChordChanged) onChordChanged(0);
}

void ChordPlayer::stop() {
    releaseCurrentChord();
    playing = false; chordIdx = 0; sampleCounter = 0;
}

void ChordPlayer::retune(const Tuning::TuningEngine& engine) {
    for (int i = 0; i < (int)currentMidis.size(); ++i)
        voices[i].retune(engine.calcFund(currentMidis[i]), engine.calcRawB(currentMidis[i]));
}

void ChordPlayer::setTimbre(const std::string& newTimbre, const Tuning::TuningEngine& engine) {
    timbre = newTimbre;
    releaseCurrentChord();
    if (playing && !progression.empty())
        triggerChord(progression[(size_t)chordIdx], engine, timbre);
}

void ChordPlayer::renderNextBlock(juce::AudioBuffer<float>& buffer,
                                   int startSample, int numSamples) {
    if (!playing) return;
    for (int i = 0; i < numSamples; ++i) {
        if (sampleCounter >= samplesPerChord) {
            sampleCounter = 0;
            const int nextIdx = chordIdx + 1;
            if (nextIdx >= (int)progression.size()) {
                if (looping) chordIdx = 0;
                else {
                    releaseCurrentChord(); playing = false;
                    if (onChordChanged) onChordChanged(-1);
                    return;
                }
            } else { chordIdx = nextIdx; }
            if (onChordChanged) onChordChanged(chordIdx);
        }
        ++sampleCounter;
    }
    for (auto& v : voices) v.renderNextBlock(buffer, startSample, numSamples);
}

void ChordPlayer::triggerChord(const Constants::Chord& chord,
                                const Tuning::TuningEngine& engine, const std::string& tmb) {
    currentMidis.clear(); int vi = 0;
    for (int semis : chord) {
        if (vi >= MAX_NOTES_PER_CHORD) break;
        const int midi = rootMidi + semis;
        voices[(size_t)vi].noteOn(engine.calcFund(midi), tmb, engine.calcRawB(midi), 0.15f);
        currentMidis.push_back(midi); ++vi;
    }
}

void ChordPlayer::releaseCurrentChord() {
    for (auto& v : voices) v.noteOff(0.08f);
    currentMidis.clear();
}

} // namespace Audio
