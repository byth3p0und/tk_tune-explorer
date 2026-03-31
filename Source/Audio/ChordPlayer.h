#pragma once
#include "AdditiveVoice.h"
#include "Tuning/TuningEngine.h"
#include "Constants/ChordProgressions.h"
#include <juce_audio_basics/juce_audio_basics.h>
#include <string>
#include <vector>
#include <functional>

namespace Audio {

class ChordPlayer {
public:
    ChordPlayer() = default;
    void prepare   (double sampleRate, int blockSize);
    void start     (const std::string& progressionName, int rootMidi, int speedMs,
                    bool loop, const Tuning::TuningEngine& engine, const std::string& timbre);
    void stop      ();
    void retune    (const Tuning::TuningEngine& engine);
    void setTimbre (const std::string& newTimbre, const Tuning::TuningEngine& engine);
    void renderNextBlock (juce::AudioBuffer<float>& buffer, int startSample, int numSamples);
    bool isPlaying()       const { return playing; }
    int  currentChordIdx() const { return chordIdx; }
    std::function<void(int)> onChordChanged;

private:
    static constexpr int MAX_NOTES_PER_CHORD = 6;
    void triggerChord        (const Constants::Chord& chord, const Tuning::TuningEngine& engine, const std::string& timbre);
    void releaseCurrentChord ();

    std::vector<AdditiveVoice> voices;
    std::vector<int>           currentMidis;
    Constants::Progression     progression;
    std::string                timbre;
    int    rootMidi       { 60 };
    int    chordIdx       { 0 };
    bool   playing        { false };
    bool   looping        { true };
    double sampleRate     { 44100.0 };
    int    samplesPerChord{ 0 };
    int    sampleCounter  { 0 };
};

} // namespace Audio
