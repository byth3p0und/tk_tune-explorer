#include "TuningLookAndFeel.h"

TuningLookAndFeel::TuningLookAndFeel() {
    pluginFont = juce::Font(juce::FontOptions().withHeight(13.f));
    setColour(juce::ResizableWindow::backgroundColourId,      background());
    setColour(juce::TextButton::buttonColourId,               panelBorder());
    setColour(juce::TextButton::buttonOnColourId,             accent());
    setColour(juce::TextButton::textColourOffId,              textMuted());
    setColour(juce::TextButton::textColourOnId,               juce::Colours::black);
    setColour(juce::ComboBox::backgroundColourId,             panelBorder());
    setColour(juce::ComboBox::textColourId,                   textActive());
    setColour(juce::ComboBox::outlineColourId,                panelBorder());
    setColour(juce::ComboBox::arrowColourId,                  textMuted());
    setColour(juce::Slider::trackColourId,                    accent());
    setColour(juce::Slider::thumbColourId,                    accent());
    setColour(juce::Slider::backgroundColourId,               panelBorder());
    setColour(juce::Label::textColourId,                      textActive());
    setColour(juce::PopupMenu::backgroundColourId,            panel());
    setColour(juce::PopupMenu::textColourId,                  textActive());
    setColour(juce::PopupMenu::highlightedBackgroundColourId, accent());
    setColour(juce::PopupMenu::highlightedTextColourId,       juce::Colours::black);
}

void TuningLookAndFeel::drawButtonBackground(juce::Graphics& g, juce::Button& btn,
                                              const juce::Colour&, bool hl, bool down) {
    auto b = btn.getLocalBounds().toFloat().reduced(0.5f);
    auto c = btn.getToggleState() ? accent() : panelBorder();
    if (hl)   c = c.brighter(0.1f);
    if (down) c = c.darker(0.1f);
    g.setColour(c);
    g.fillRoundedRectangle(b, 6.f);
}

void TuningLookAndFeel::drawButtonText(juce::Graphics& g, juce::TextButton& btn, bool, bool) {
    g.setFont(pluginFont);
    g.setColour(btn.getToggleState() ? juce::Colours::black : textMuted());
    g.drawFittedText(btn.getButtonText(), btn.getLocalBounds(), juce::Justification::centred, 1);
}

void TuningLookAndFeel::drawComboBox(juce::Graphics& g, int w, int h, bool,
                                      int, int, int, int, juce::ComboBox&) {
    auto b = juce::Rectangle<float>(0, 0, (float)w, (float)h);
    g.setColour(panelBorder()); g.fillRoundedRectangle(b, 6.f);
    g.setColour(panelBorder().brighter(0.3f)); g.drawRoundedRectangle(b.reduced(0.5f), 6.f, 1.f);
    juce::Path arrow;
    arrow.addTriangle(w - 18.f, h * 0.5f - 3.f, w - 10.f, h * 0.5f - 3.f, w - 14.f, h * 0.5f + 3.f);
    g.setColour(textMuted()); g.fillPath(arrow);
}

void TuningLookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int w, int h,
                                          float pos, float, float,
                                          juce::Slider::SliderStyle, juce::Slider&) {
    const float th = 4.f, ty = y + (h - th) * 0.5f;
    g.setColour(panelBorder()); g.fillRoundedRectangle((float)x, ty, (float)w, th, 2.f);
    g.setColour(accent());      g.fillRoundedRectangle((float)x, ty, pos - x, th, 2.f);
    const float r = 7.f;
    g.fillEllipse(pos - r, y + (h - r * 2) * 0.5f, r * 2, r * 2);
}

juce::Font TuningLookAndFeel::getLabelFont(juce::Label&)      { return pluginFont; }
juce::Font TuningLookAndFeel::getComboBoxFont(juce::ComboBox&) { return pluginFont; }
