#include "TemperamentComponent.h"
#include "../Constants/Temperaments.h"

TemperamentComponent::TemperamentComponent(TuningExplorerProcessor& p) : processor(p) {
    for (const auto& name : Constants::TEMPERAMENT_NAMES) {
        auto* btn = buttons.add(std::make_unique<juce::TextButton>(name));
        btn->setToggleState(name == selectedName, juce::dontSendNotification);
        const std::string n = name;
        btn->onClick = [this, n] {
            selectedName = n; processor.setTemperament(n);
            for (auto* b : buttons)
                b->setToggleState(b->getButtonText().toStdString() == n, juce::dontSendNotification);
            updateRatioDisplay(); repaint();
        };
        addAndMakeVisible(btn);
    }
    for (int i = 0; i < 12; ++i) {
        auto* l = ratioLabels.add(std::make_unique<juce::Label>());
        l->setFont(juce::Font(juce::FontOptions().withHeight(10.f)));
        l->setColour(juce::Label::textColourId, TuningLookAndFeel::textMuted());
        addAndMakeVisible(l);
    }
    updateRatioDisplay();
}

void TemperamentComponent::paint(juce::Graphics& g) {
    g.setColour(TuningLookAndFeel::panel());
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 10.f);
    g.setColour(TuningLookAndFeel::panelBorder());
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(0.5f), 10.f, 1.f);
    g.setColour(TuningLookAndFeel::accent());
    g.setFont(juce::Font(juce::FontOptions().withHeight(12.f).withStyle("Bold")));
    g.drawText("TEMPERAMENT", getLocalBounds().removeFromTop(36).reduced(12, 0),
               juce::Justification::bottomLeft);
}

void TemperamentComponent::resized() {
    auto a = getLocalBounds().reduced(12); a.removeFromTop(28);
    for (auto* b : buttons) b->setBounds(a.removeFromTop(22).reduced(0, 1));
    a.removeFromTop(8);
    const int cw = a.getWidth() / 2;
    auto left = a.removeFromLeft(cw), right = a;
    for (int i = 0; i < 12; ++i) {
        auto& col = (i < 6) ? left : right;
        ratioLabels[i]->setBounds(col.removeFromTop(14));
    }
}

void TemperamentComponent::updateRatioDisplay() {
    const auto& ratios = Constants::TEMPERAMENTS.at(selectedName);
    for (int i = 0; i < 12; ++i)
        ratioLabels[i]->setText(Constants::NOTE_NAMES[i] + ": " + juce::String(ratios[i], 5),
                                juce::dontSendNotification);
}
