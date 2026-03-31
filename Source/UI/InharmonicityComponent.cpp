#include "InharmonicityComponent.h"
#include "../Tuning/TuningEngine.h"
#include "../Constants/Temperaments.h"
#include <cmath>

InharmonicityComponent::InharmonicityComponent(TuningExplorerProcessor& p) : processor(p) {
    for (auto [btn, val, lbl] : std::initializer_list<std::tuple<juce::TextButton*, double, const char*>>{
            {&presetOff, 0., "Off"}, {&presetSlight, 1., "Slight"},
            {&presetPiano, 3., "Piano"}, {&presetHeavy, 6., "Heavy"}}) {
        btn->setButtonText(lbl);
        const double v = val; btn->onClick = [this, v] { setStretch(v); };
        addAndMakeVisible(btn);
    }
    stretchSlider.setRange(0., 8., 0.1);
    stretchSlider.setValue(0., juce::dontSendNotification);
    stretchSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    stretchSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    stretchSlider.addListener(this);
    addAndMakeVisible(stretchSlider);
    stretchLabel.setText("Stretch = 0.0  |  Pure", juce::dontSendNotification);
    stretchLabel.setFont(juce::Font(juce::FontOptions().withHeight(11.f)));
    stretchLabel.setColour(juce::Label::textColourId, TuningLookAndFeel::textActive());
    addAndMakeVisible(stretchLabel);
}

void InharmonicityComponent::setStretch(double v) { stretchSlider.setValue(v, juce::sendNotification); }

void InharmonicityComponent::sliderValueChanged(juce::Slider*) {
    const double v = stretchSlider.getValue();
    processor.setStretch(v);
    juce::String d = v == 0. ? "Pure" : v < 2. ? "Subtle" : v < 4. ? "Piano-like" : "Heavy";
    stretchLabel.setText("Stretch = " + juce::String(v, 1) + "  |  " + d, juce::dontSendNotification);
    repaint();
}

void InharmonicityComponent::paint(juce::Graphics& g) {
    g.setColour(TuningLookAndFeel::panel());
    g.fillRoundedRectangle(getLocalBounds().toFloat(), 10.f);
    g.setColour(TuningLookAndFeel::panelBorder());
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(0.5f), 10.f, 1.f);
    g.setColour(TuningLookAndFeel::accent());
    g.setFont(juce::Font(juce::FontOptions().withHeight(12.f).withStyle("Bold")));
    g.drawText("INHARMONICITY", getLocalBounds().removeFromTop(36).reduced(12, 0),
               juce::Justification::bottomLeft);
    drawGraph(g);
}

void InharmonicityComponent::drawGraph(juce::Graphics& g) const {
    if (graphBounds.isEmpty()) return;
    const auto gb = graphBounds.toFloat();
    const float gx = gb.getX(), gy = gb.getY(), gw = gb.getWidth(), gh = gb.getHeight();
    g.setColour(TuningLookAndFeel::inputBg()); g.fillRoundedRectangle(gb, 4.f);
    const auto& eq = Constants::TEMPERAMENTS.at("Equal");
    const auto& engine = processor.getTuningEngine();
    std::vector<float> cents; cents.reserve(44);
    for (int midi = 21; midi <= 108; midi += 2) {
        const int s = midi - 60, oct = (int)std::floor((double)s / 12.), pc = ((s % 12) + 12) % 12;
        const double fP = (440. / eq[9]) * eq[pc] * std::pow(2., (double)oct);
        cents.push_back((float)(1200. * std::log2(engine.calcFund(midi) / fP)));
    }
    const float lo = std::min(*std::min_element(cents.begin(), cents.end()), -2.f);
    const float hi = std::max(*std::max_element(cents.begin(), cents.end()),  2.f);
    const float rng = hi - lo;
    auto toX = [&](int i) { return gx + (i / (float)(cents.size() - 1)) * gw; };
    auto toY = [&](float c) { return gy + gh - 8.f - ((c - lo) / rng) * (gh - 16.f); };
    g.setColour(TuningLookAndFeel::panelBorder());
    g.drawHorizontalLine((int)toY(0.f), gx, gx + gw);
    juce::Path curve;
    curve.startNewSubPath(toX(0), toY(cents[0]));
    for (int i = 1; i < (int)cents.size(); ++i) curve.lineTo(toX(i), toY(cents[i]));
    g.setColour(TuningLookAndFeel::accent());
    g.strokePath(curve, juce::PathStrokeType(2.f, juce::PathStrokeType::curved));
    g.setFont(juce::Font(juce::FontOptions().withHeight(9.f)));
    g.setColour(TuningLookAndFeel::textMuted());
    g.drawText("A0", {(int)gx, (int)(gy + gh - 12), 20, 12}, juce::Justification::left);
    g.drawText("C8", {(int)(gx + gw - 20), (int)(gy + gh - 12), 20, 12}, juce::Justification::right);
}

void InharmonicityComponent::resized() {
    auto a = getLocalBounds().reduced(12); a.removeFromTop(28);
    auto row = a.removeFromTop(24); const int bw = row.getWidth() / 4;
    presetOff   .setBounds(row.removeFromLeft(bw).reduced(2, 0));
    presetSlight.setBounds(row.removeFromLeft(bw).reduced(2, 0));
    presetPiano .setBounds(row.removeFromLeft(bw).reduced(2, 0));
    presetHeavy .setBounds(row.reduced(2, 0));
    a.removeFromTop(6);
    stretchSlider.setBounds(a.removeFromTop(22));
    stretchLabel .setBounds(a.removeFromTop(18));
    a.removeFromTop(6);
    graphBounds = a.removeFromTop(std::min(a.getHeight(), 110));
}
