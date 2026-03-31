#include "PluginProcessor.h"
#include "PluginEditor.h"

TuningExplorerProcessor::TuningExplorerProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{}

void TuningExplorerProcessor::prepareToPlay(double sr, int blockSize) {
    ibaAnalyser.prepare(sr, blockSize);
    chordPlayer.prepare(sr, blockSize);
    chordPlayer.onChordChanged = [this](int idx) { if (onChordChanged) onChordChanged(idx); };
}

void TuningExplorerProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();
    const int n = buffer.getNumSamples();
    ibaAnalyser.renderNextBlock(buffer, 0, n);
    chordPlayer.renderNextBlock(buffer, 0, n);
    for (int ch = 0; ch < buffer.getNumChannels(); ++ch) {
        auto* data = buffer.getWritePointer(ch);
        for (int i = 0; i < n; ++i) data[i] = std::tanh(data[i]);
    }
}

void TuningExplorerProcessor::setTemperament(const std::string& name) { tuningEngine.setTemperament(name); retuneAllVoices(); }
void TuningExplorerProcessor::setRefPitch(double hz) { tuningEngine.setRefPitch(hz); retuneAllVoices(); }
void TuningExplorerProcessor::setStretch(double s)   { tuningEngine.setStretch(s);   retuneAllVoices(); }

void TuningExplorerProcessor::setTimbre(const std::string& name) {
    currentTimbre = name;
    if (ibaAnalyser.isPlaying()) ibaAnalyser.play(rootMidi, intervalSemis, tuningEngine, currentTimbre);
    chordPlayer.setTimbre(currentTimbre, tuningEngine);
}

void TuningExplorerProcessor::setRootMidi(int midi) {
    rootMidi = midi;
    if (ibaAnalyser.isPlaying()) ibaAnalyser.play(rootMidi, intervalSemis, tuningEngine, currentTimbre);
    retuneAllVoices();
}

void TuningExplorerProcessor::setInterval(int semitones) {
    intervalSemis = semitones;
    if (ibaAnalyser.isPlaying()) ibaAnalyser.play(rootMidi, intervalSemis, tuningEngine, currentTimbre);
}

void TuningExplorerProcessor::ibaPlay() { ibaAnalyser.play(rootMidi, intervalSemis, tuningEngine, currentTimbre); }
void TuningExplorerProcessor::ibaStop() { ibaAnalyser.stop(); }
void TuningExplorerProcessor::cpStart(const std::string& progName, int speedMs, bool loop) {
    chordPlayer.start(progName, rootMidi, speedMs, loop, tuningEngine, currentTimbre);
}
void TuningExplorerProcessor::cpStop() { chordPlayer.stop(); }

void TuningExplorerProcessor::retuneAllVoices() {
    ibaAnalyser.retune(rootMidi, intervalSemis, tuningEngine);
    chordPlayer.retune(tuningEngine);
}

void TuningExplorerProcessor::getStateInformation(juce::MemoryBlock& dest) {
    juce::XmlElement xml("TuningExplorerState");
    xml.setAttribute("temperament", tuningEngine.getTemperamentName());
    xml.setAttribute("refPitch",    tuningEngine.getRefPitch());
    xml.setAttribute("stretch",     tuningEngine.getStretch());
    xml.setAttribute("timbre",      currentTimbre);
    xml.setAttribute("rootMidi",    rootMidi);
    xml.setAttribute("interval",    intervalSemis);
    copyXmlToBinary(xml, dest);
}

void TuningExplorerProcessor::setStateInformation(const void* data, int size) {
    if (auto xml = getXmlFromBinary(data, size)) {
        tuningEngine.setTemperament(xml->getStringAttribute("temperament", "Equal").toStdString());
        tuningEngine.setRefPitch(xml->getDoubleAttribute("refPitch", 440.0));
        tuningEngine.setStretch (xml->getDoubleAttribute("stretch",  0.0));
        currentTimbre = xml->getStringAttribute("timbre",   "Organ").toStdString();
        rootMidi      = xml->getIntAttribute   ("rootMidi", 60);
        intervalSemis = xml->getIntAttribute   ("interval", 7);
    }
}

juce::AudioProcessorEditor* TuningExplorerProcessor::createEditor() { return new TuningExplorerEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new TuningExplorerProcessor(); }
