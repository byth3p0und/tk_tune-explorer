#include "GlobalSettingsComponent.h"
#include "../Constants/Temperaments.h"
#include "../Constants/Timbres.h"

GlobalSettingsComponent::GlobalSettingsComponent(TuningExplorerProcessor& p) : processor(p) {
    auto makeLabel = [&](juce::Label& l, const juce::String& t) {
        l.setText(t, juce::dontSendNotification);
        l.setFont(juce::Font(juce::FontOptions().withHeight(11.f)));
        l.setColour(juce::Label::textColourId, TuningLookAndFeel::textMuted());
        addAndMakeVisible(l);
    };
    makeLabel(rootLabel, "Root Note");
    makeLabel(refLabel,  "Reference Pitch (A4)");
    makeLabel(timbreLabel, "Timbre");

    buildRootOptions();
    rootCombo.setSelectedId(13, juce::dontSendNotification);
    rootCombo.onChange = [this] { processor.setRootMidi(rootCombo.getSelectedId() + 47); };
    addAndMakeVisible(rootCombo);

    const auto& presets = Constants::REF_PRESETS;
    for (int i = 0; i < 5; ++i) {
        refPresets[i].setButtonText(presets[i].first);
        const double v = presets[i].second;
        refPresets[i].onClick = [this, v] { onRefPresetClicked(v); };
        addAndMakeVisible(refPresets[i]);
    }

    refInput.setText("440", juce::dontSendNotification);
    refInput.setInputRestrictions(6, "0123456789.");
    refInput.setColour(juce::TextEditor::backgroundColourId, TuningLookAndFeel::inputBg());
    refInput.setColour(juce::TextEditor::textColourId,       TuningLookAndFeel::textActive());
    refInput.setColour(juce::TextEditor::outlineColourId,    TuningLookAndFeel::panelBorder());
    refInput.onReturnKey = [this] { onRefInputChanged(); };
    refInput.onFocusLost = [this] { onRefInputChanged(); };
    addAndMakeVisible(refInput);

    int id = 1;
    for (const auto& name : Constants::TIMBRE_NAMES) timbreCombo.addItem(name, id++);
    timbreCombo.setSelectedId(4, juce::dontSendNotification);
    timbreCombo.onChange = [this] { processor.setTimbre(timbreCombo.getText().toStdString()); };
    addAndMakeVisible(timbreCombo);
}

void GlobalSettingsComponent::paint(juce::Graphics& g) {
    g.setColour(TuningLookAndFeel::panel());
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 10.f);
    g.setColour(TuningLookAndFeel::panelBorder());
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(0.5f), 10.f, 1.f);
    g.setColour(TuningLookAndFeel::accent());
    g.setFont(juce::Font(juce::FontOptions().withHeight(12.f).withStyle("Bold")));
    g.drawText("GLOBAL SETTINGS", getLocalBounds().removeFromTop(36).reduced(12, 0),
               juce::Justification::bottomLeft);
}

void GlobalSettingsComponent::resized() {
    auto a = getLocalBounds().reduced(12); a.removeFromTop(28);
    rootLabel.setBounds(a.removeFromTop(16));
    rootCombo.setBounds(a.removeFromTop(28).reduced(0, 2));
    a.removeFromTop(8);
    refLabel.setBounds(a.removeFromTop(16));
    auto row = a.removeFromTop(26); const int bw = row.getWidth() / 5;
    for (auto& b : refPresets) b.setBounds(row.removeFromLeft(bw).reduced(2, 0));
    a.removeFromTop(4);
    refInput.setBounds(a.removeFromTop(26).reduced(0, 2));
    a.removeFromTop(8);
    timbreLabel.setBounds(a.removeFromTop(16));
    timbreCombo.setBounds(a.removeFromTop(28).reduced(0, 2));
}

void GlobalSettingsComponent::buildRootOptions() {
    for (int midi = 48; midi <= 71; ++midi) {
        const int pc  = ((midi - 60) % 12 + 12) % 12;
        const int oct = 4 + (midi - 60) / 12;
        rootCombo.addItem(Constants::NOTE_NAMES[pc] + std::to_string(oct), midi - 47);
    }
}

void GlobalSettingsComponent::onRefPresetClicked(double hz) {
    refInput.setText(juce::String(hz, 2), juce::dontSendNotification);
    processor.setRefPitch(hz);
}

void GlobalSettingsComponent::onRefInputChanged() {
    const double v = refInput.getText().getDoubleValue();
    if (v > 300.0 && v < 600.0) processor.setRefPitch(v);
}
