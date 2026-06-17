cmake_minimum_required(VERSION 3.22)
project(emu VERSION 0.1.0)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        7.0.9)
FetchContent_MakeAvailable(JUCE)

juce_add_gui_app(emu
    PRODUCT_NAME "Emu Tone Matrix"
    BUNDLE_ID    "com.emu.tonematrix")

juce_generate_juce_header(emu)

target_sources(emu PRIVATE
    Source/Main.cpp
    Source/MainComponent.cpp)

target_compile_definitions(emu PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_APPLICATION_NAME_STRING="$<TARGET_PROPERTY:emu,JUCE_PRODUCT_NAME>"
    JUCE_APPLICATION_VERSION_STRING="$<TARGET_PROPERTY:emu,JUCE_VERSION>")

target_link_libraries(emu PRIVATE
    juce::juce_audio_basics
    juce::juce_audio_devices
    juce::juce_audio_utils
    juce::juce_core
    juce::juce_events
    juce::juce_graphics
    juce::juce_gui_basics
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags)
