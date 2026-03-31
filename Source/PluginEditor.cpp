#include "PluginEditor.h"

TuningExplorerEditor::TuningExplorerEditor(TuningExplorerProcessor& p)
    : AudioProcessorEditor(&p), processor(p),
      globalSettings(p), temperament(p), inharmonicity(p), iba(p), chordProg(p)
{
    setLookAndFeel(&laf);
    addAndMakeVisible(globalSettings);
    addAndMakeVisible(temperament);
    addAndMakeVisible(inharmonicity);
    addAndMakeVisible(iba);
    addAndMakeVisible(chordProg);
    startTimerHz(30);
    setSize(900, 720);
    setResizable(true, true);
    setResizeLimits(720, 580, 1400, 1100);
}

TuningExplorerEditor::~TuningExplorerEditor() {
    setLookAndFeel(nullptr);
    stopTimer();
}

void TuningExplorerEditor::paint(juce::Graphics& g) {
    g.fillAll(TuningLookAndFeel::background());
    g.setColour(TuningLookAndFeel::accent());
    g.setFont(juce::Font(juce::FontOptions().withHeight(20.f).withStyle("Bold")));
    g.drawText("Tuning Explorer", {20, 10, 300, 28}, juce::Justification::left);
    g.setColour(TuningLookAndFeel::textMuted());
    g.setFont(juce::Font(juce::FontOptions().withHeight(11.f)));
    g.drawText("Interval Beat Analyser  ·  Chord Progressions  ·  All settings retune live",
               {20, 36, 600, 16}, juce::Justification::left);
}

void TuningExplorerEditor::resized() {
    auto a = getLocalBounds().reduced(20);
    a.removeFromTop(58);
    auto top = a.removeFromTop(280);
    const int pw = top.getWidth() / 3;
    globalSettings.setBounds(top.removeFromLeft(pw).reduced(4));
    temperament   .setBounds(top.removeFromLeft(pw).reduced(4));
    inharmonicity .setBounds(top.reduced(4));
    a.removeFromTop(8);
    iba.setBounds(a.removeFromTop(180).reduced(0, 4));
    a.removeFromTop(8);
    chordProg.setBounds(a.reduced(0, 4));
}

void TuningExplorerEditor::timerCallback() {
    chordProg.setActiveChordIdx(processor.cpChordIdx());
}
