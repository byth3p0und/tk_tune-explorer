#include "IBAComponent.h"
#include "../Constants/Intervals.h"
#include "../Tuning/TuningEngine.h"

IBAComponent::IBAComponent(TuningExplorerProcessor& p) : processor(p) {
    intervalLabel.setText("Interval", juce::dontSendNotification);
    intervalLabel.setFont(juce::Font(juce::FontOptions().withHeight(11.f)));
    intervalLabel.setColour(juce::Label::textColourId, TuningLookAndFeel::textMuted());
    addAndMakeVisible(intervalLabel);

    int id = 1;
    for (const auto& [name, semis] : Constants::INTERVALS) intervalCombo.addItem(name, id++);
    intervalCombo.setSelectedId(8, juce::dontSendNotification);
    intervalCombo.onChange = [this] {
        const int idx   = intervalCombo.getSelectedId() - 1;
        processor.setInterval(Constants::INTERVALS[idx].second);
        updateReadouts();
    };
    addAndMakeVisible(intervalCombo);

    playButton.setButtonText("Play");
    playButton.onClick = [this] {
        if (processor.ibaIsPlaying()) { processor.ibaStop();  playButton.setButtonText("Play"); }
        else                          { processor.ibaPlay();  playButton.setButtonText("Stop"); }
        updateReadouts();
    };
    addAndMakeVisible(playButton);

    auto mkH = [&](juce::Label& l, const juce::String& t) {
        l.setText(t, juce::dontSendNotification);
        l.setFont(juce::Font(juce::FontOptions().withHeight(10.f)));
        l.setColour(juce::Label::textColourId, TuningLookAndFeel::textMuted());
        addAndMakeVisible(l);
    };
    auto mkV = [&](juce::Label& l) {
        l.setText("—", juce::dontSendNotification);
        l.setFont(juce::Font(juce::FontOptions().withHeight(14.f)));
        l.setColour(juce::Label::textColourId, TuningLookAndFeel::accent());
        addAndMakeVisible(l);
    };
    mkH(note1Label, "Note 1");    mkV(note1Hz);
    mkH(note2Label, "Note 2");    mkV(note2Hz);
    mkH(beatRateLabel, "Beat rate"); mkV(beatRateVal);
    beatPeriodVal.setText("—", juce::dontSendNotification);
    beatPeriodVal.setFont(juce::Font(juce::FontOptions().withHeight(11.f)));
    beatPeriodVal.setColour(juce::Label::textColourId, TuningLookAndFeel::textMuted());
    addAndMakeVisible(beatPeriodVal);
    mkH(partialsLabel, "Partials"); mkV(partialsVal);
    beatQualLabel.setText("—", juce::dontSendNotification);
    beatQualLabel.setFont(juce::Font(juce::FontOptions().withHeight(10.f)));
    beatQualLabel.setColour(juce::Label::textColourId, TuningLookAndFeel::textMuted());
    addAndMakeVisible(beatQualLabel);

    updateReadouts();
}

void IBAComponent::updateReadouts() {
    const auto& engine = processor.getTuningEngine();
    const int root  = processor.getRootMidi();
    const int idx   = intervalCombo.getSelectedId() - 1;
    const int semis = Constants::INTERVALS[idx].second;
    const double f1 = engine.calcFund(root), f2 = engine.calcFund(root + semis);
    const auto br   = Tuning::TuningEngine::computeBeat(f1, f2);
    const double beat = br.beatHz;
    const auto& nn = Constants::NOTE_NAMES;
    note1Hz.setText(nn[((root - 60) % 12 + 12) % 12] + "  " + juce::String(f1, 3) + " Hz", juce::dontSendNotification);
    note2Hz.setText(nn[((root + semis - 60) % 12 + 12) % 12] + "  " + juce::String(f2, 3) + " Hz", juce::dontSendNotification);
    const juce::Colour bc = beat < 0.01 ? TuningLookAndFeel::green()
                          : beat < 1.   ? TuningLookAndFeel::amber()
                                        : TuningLookAndFeel::red();
    beatRateVal.setColour(juce::Label::textColourId, bc);
    beatRateVal.setText(beat < 0.001 ? "0.000 Hz  ✓" : juce::String(beat, 3) + " Hz", juce::dontSendNotification);
    beatPeriodVal.setText(beat > 0.01 ? juce::String(1. / beat, 2) + "s period" : "Beatless", juce::dontSendNotification);
    partialsVal.setText(juce::String(br.n) + ":" + juce::String(br.m), juce::dontSendNotification);
    const juce::String q = beat < 0.01 ? "Beatless" : beat < 0.5 ? "Very slow"
                         : beat < 2.   ? "Slow"     : beat < 8.  ? "Fast" : "Harsh";
    beatQualLabel.setText(q, juce::dontSendNotification);
    beatSeverity = (float)std::min(1., beat / 15.);
    repaint();
}

void IBAComponent::paint(juce::Graphics& g) {
    g.setColour(TuningLookAndFeel::panel());
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 10.f);
    g.setColour(TuningLookAndFeel::panelBorder());
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(0.5f), 10.f, 1.f);
    g.setColour(TuningLookAndFeel::accent());
    g.setFont(juce::Font(juce::FontOptions().withHeight(12.f).withStyle("Bold")));
    g.drawText("INTERVAL BEAT ANALYSER", getLocalBounds().removeFromTop(36).reduced(12, 0),
               juce::Justification::bottomLeft);
    const int by = getHeight() - 20;
    g.setColour(TuningLookAndFeel::panelBorder());
    g.fillRoundedRectangle({12.f, (float)by, (float)(getWidth() - 24), 8.f}, 4.f);
    const juce::Colour bc = beatSeverity < 0.067f ? TuningLookAndFeel::green()
                          : beatSeverity < 0.2f   ? TuningLookAndFeel::amber()
                          : beatSeverity < 0.5f   ? juce::Colour(0xffff9f43)
                                                  : TuningLookAndFeel::red();
    g.setColour(bc);
    g.fillRoundedRectangle({12.f, (float)by, (getWidth() - 24.f) * beatSeverity, 8.f}, 4.f);
}

void IBAComponent::resized() {
    auto a = getLocalBounds().reduced(12); a.removeFromTop(28); a.removeFromBottom(24);
    intervalLabel.setBounds(a.removeFromTop(16));
    auto row = a.removeFromTop(28);
    intervalCombo.setBounds(row.removeFromLeft(200).reduced(0, 2));
    row.removeFromLeft(8);
    playButton.setBounds(row.removeFromLeft(80).reduced(0, 2));
    a.removeFromTop(8);
    const int cw = a.getWidth() / 4;
    auto mkCard = [&](juce::Label& h, juce::Label& v, juce::Label* s = nullptr) {
        auto col = a.removeFromLeft(cw).reduced(4, 0);
        h.setBounds(col.removeFromTop(16)); v.setBounds(col.removeFromTop(22));
        if (s) s->setBounds(col.removeFromTop(14));
    };
    mkCard(note1Label, note1Hz);
    mkCard(note2Label, note2Hz);
    mkCard(beatRateLabel, beatRateVal, &beatPeriodVal);
    mkCard(partialsLabel, partialsVal, &beatQualLabel);
}
