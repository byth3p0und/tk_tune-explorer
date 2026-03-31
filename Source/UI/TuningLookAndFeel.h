#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class TuningLookAndFeel : public juce::LookAndFeel_V4 {
public:
    TuningLookAndFeel();
    static juce::Colour background()  { return juce::Colour(0xff0f0f13); }
    static juce::Colour panel()       { return juce::Colour(0xff16161f); }
    static juce::Colour panelBorder() { return juce::Colour(0xff2a2a3a); }
    static juce::Colour accent()      { return juce::Colour(0xffc8b4ff); }
    static juce::Colour textActive()  { return juce::Colour(0xffe0e0e0); }
    static juce::Colour textMuted()   { return juce::Colour(0xff888888); }
    static juce::Colour green()       { return juce::Colour(0xff6bffb8); }
    static juce::Colour red()         { return juce::Colour(0xffff6b6b); }
    static juce::Colour amber()       { return juce::Colour(0xffffd166); }
    static juce::Colour inputBg()     { return juce::Colour(0xff1a1a2a); }

    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
    void drawButtonText       (juce::Graphics&, juce::TextButton&, bool, bool) override;
    void drawComboBox         (juce::Graphics&, int, int, bool, int, int, int, int, juce::ComboBox&) override;
    void drawLinearSlider     (juce::Graphics&, int, int, int, int, float, float, float,
                               juce::Slider::SliderStyle, juce::Slider&) override;
    juce::Font getLabelFont   (juce::Label&) override;
    juce::Font getComboBoxFont(juce::ComboBox&) override;

private:
    juce::Font pluginFont;
};
