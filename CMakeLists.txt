
cmake_minimum_required(VERSION 3.22)

project(DirtyMoneyAutoTune VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(DirtyMoneyAutoTune
    COMPANY_NAME "DirtyMoney"
    PLUGIN_MANUFACTURER_CODE Dmny
    PLUGIN_CODE DmAT
    FORMATS VST3
    PRODUCT_NAME "DirtyMoney AutoTune"
    DESCRIPTION "Advanced Vocal Pitch Correction"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(DirtyMoneyAutoTune)

target_sources(DirtyMoneyAutoTune
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

target_compile_definitions(DirtyMoneyAutoTune
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)
target_link_libraries(DirtyMoneyAutoTune
    PRIVATE
        juce::juce_dsp
)
