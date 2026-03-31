#include "ChordProgressionComponent.h"
#include "../Constants/ChordProgressions.h"
#include "../Constants/Temperaments.h"

ChordProgressionComponent::ChordProgressionComponent(TuningExplorerProcessor& p) : processor(p) {
    currentProg = Constants::PROGRESSION_NAMES[2];

    auto mkL = [&](juce::Label& l, const juce::String& t) {
        l.setText(t, juce::dontSendNotification);
        l.setFont(juce::Font(juce::FontOptions().withHeight(11.f)));
        l.setColour(juce::Label::textColourId, TuningLookAndFeel::textMuted());
        addAndMakeVisible(l);
    };
    mkL(progLabel, "Progression"); mkL(speedLabel, "Speed");

    int id = 1;
    for (const auto& n : Constants::PROGRESSION_NAMES) progCombo.addItem(n, id++);
    progCombo.setSelectedId(3, juce::dontSendNotification);
    progCombo.onChange = [this] {
        currentProg = progCombo.getText().toStdString();
        if (processor.cpIsPlaying()) { processor.cpStop(); processor.cpStart(currentProg, selectedSpeedMs, looping); }
        repaint();
    };
    addAndMakeVisible(progCombo);

    for (int i = 0; i < 5; ++i) {
        const auto& [lbl, ms] = Constants::CHORD_SPEEDS[i];
        speedButtons[i].setButtonText(lbl);
        speedButtons[i].setToggleState(ms == selectedSpeedMs, juce::dontSendNotification);
        const int spd = ms;
        speedButtons[i].onClick = [this, spd, i] {
            selectedSpeedMs = spd;
            for (auto& b : speedButtons) b.setToggleState(false, juce::dontSendNotification);
            speedButtons[i].setToggleState(true, juce::dontSendNotification);
            if (processor.cpIsPlaying()) { processor.cpStop(); processor.cpStart(currentProg, selectedSpeedMs, looping); }
        };
        addAndMakeVisible(speedButtons[i]);
    }

    playButton.setButtonText("Play");
    playButton.onClick = [this] {
        if (processor.cpIsPlaying()) { processor.cpStop(); playButton.setButtonText("Play"); }
        else { processor.cpStart(currentProg, selectedSpeedMs, looping); playButton.setButtonText("Stop"); }
    };
    addAndMakeVisible(playButton);

    loopButton.setButtonText("Loop");
    loopButton.setClickingTogglesState(true);
    loopButton.setToggleState(true, juce::dontSendNotification);
    loopButton.onClick = [this] { looping = loopButton.getToggleState(); };
    addAndMakeVisible(loopButton);
}

void ChordProgressionComponent::setActiveChordIdx(int idx) {
    if (idx != activeChordIdx) { activeChordIdx = idx; repaint(); }
    playButton.setButtonText(processor.cpIsPlaying() ? "Stop" : "Play");
}

void ChordProgressionComponent::paint(juce::Graphics& g) {
    g.setColour(TuningLookAndFeel::panel());
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 10.f);
    g.setColour(TuningLookAndFeel::panelBorder());
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(0.5f), 10.f, 1.f);
    g.setColour(TuningLookAndFeel::accent());
    g.setFont(juce::Font(juce::FontOptions().withHeight(12.f).withStyle("Bold")));
    g.drawText("CHORD PROGRESSION", getLocalBounds().removeFromTop(36).reduced(12, 0),
               juce::Justification::bottomLeft);

    const auto it = Constants::CHORD_PROGRESSIONS.find(currentProg);
    if (it == Constants::CHORD_PROGRESSIONS.end()) return;
    const auto& chords = it->second;
    const int root = processor.getRootMidi();
    const int pw = 44, ph = 32, ps = 6, sx = 12, py = getHeight() - ph - 14;
    g.setFont(juce::Font(juce::FontOptions().withHeight(10.f)));
    for (int ci = 0; ci < (int)chords.size(); ++ci) {
        const bool act = ci == activeChordIdx;
        juce::Rectangle<float> pb { (float)(sx + ci*(pw+ps)), (float)py, (float)pw, (float)ph };
        g.setColour(act ? TuningLookAndFeel::accent() : TuningLookAndFeel::inputBg());
        g.fillRoundedRectangle(pb, 6.f);
        g.setColour(TuningLookAndFeel::panelBorder());
        g.drawRoundedRectangle(pb.reduced(0.5f), 6.f, 1.f);
        juce::String ns;
        for (int s : chords[ci]) ns += Constants::NOTE_NAMES[((root + s - 60) % 12 + 12) % 12] + " ";
        g.setColour(act ? juce::Colours::black : TuningLookAndFeel::textMuted());
        g.drawFittedText(ns.trimEnd(), pb.toNearestInt(), juce::Justification::centred, 2);
    }
}

void ChordProgressionComponent::resized() {
    auto a = getLocalBounds().reduced(12); a.removeFromTop(28); a.removeFromBottom(52);
    progLabel.setBounds(a.removeFromTop(16));
    progCombo.setBounds(a.removeFromTop(28).removeFromLeft(320).reduced(0, 2));
    a.removeFromTop(8);
    speedLabel.setBounds(a.removeFromTop(16));
    auto sr = a.removeFromTop(26);
    for (auto& b : speedButtons) b.setBounds(sr.removeFromLeft(80).reduced(2, 0));
    a.removeFromTop(8);
    auto br = a.removeFromTop(30);
    playButton.setBounds(br.removeFromLeft(80).reduced(0, 2));
    br.removeFromLeft(8);
    loopButton.setBounds(br.removeFromLeft(80).reduced(0, 2));
}
