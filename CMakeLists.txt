cmake_minimum_required(VERSION 3.22)
project(TuningExplorer VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(JUCE)

juce_add_plugin(TuningExplorer
    COMPANY_NAME         "YourName"
    PLUGIN_MANUFACTURER_CODE  "Ynme"
    PLUGIN_CODE          "TuEx"
    FORMATS              VST3
    PRODUCT_NAME         "Tuning Explorer"
    IS_SYNTH             TRUE
    NEEDS_MIDI_INPUT     TRUE
    NEEDS_MIDI_OUTPUT    FALSE
    IS_MIDI_EFFECT       FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES      "Instrument|Synth"
)

target_sources(TuningExplorer PRIVATE
    Source/Tuning/TuningEngine.cpp
    Source/Audio/AdditiveVoice.cpp
    Source/Audio/IBAnalyser.cpp
    Source/Audio/ChordPlayer.cpp
    Source/UI/TuningLookAndFeel.cpp
    Source/UI/GlobalSettingsComponent.cpp
    Source/UI/TemperamentComponent.cpp
    Source/UI/InharmonicityComponent.cpp
    Source/UI/IBAComponent.cpp
    Source/UI/ChordProgressionComponent.cpp
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_include_directories(TuningExplorer PRIVATE Source)

target_compile_definitions(TuningExplorer PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(TuningExplorer PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_extra
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
