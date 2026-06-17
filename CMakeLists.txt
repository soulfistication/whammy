cmake_minimum_required(VERSION 3.22)

project(DigitalWhammy VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.6
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(DigitalWhammy
    COMPANY_NAME "DigitalWhammy"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Dwmy
    PLUGIN_CODE Dwmy
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "Digital Whammy"
    BUNDLE_ID com.digitalwhammy.plugin
)

juce_generate_juce_header(DigitalWhammy)

target_sources(DigitalWhammy
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/PitchShifter.cpp
)

target_compile_definitions(DigitalWhammy
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(DigitalWhammy
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
