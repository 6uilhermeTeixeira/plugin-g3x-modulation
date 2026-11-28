cmake_minimum_required(VERSION 3.22)
project(G3XModulation VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(G3X_BUILD_PLUGIN "Build JUCE plugin" ON)
option(G3X_BUILD_TESTS "Build DSP tests" ON)
add_library(G3XModulationDSP STATIC src/Engine.cpp)
target_include_directories(G3XModulationDSP PUBLIC src)
set_target_properties(G3XModulationDSP PROPERTIES CXX_VISIBILITY_PRESET hidden)
if(MSVC)
  target_compile_options(G3XModulationDSP PRIVATE /W4 /permissive-)
else()
  target_compile_options(G3XModulationDSP PRIVATE -Wall -Wextra -Wpedantic)
endif()
if(G3X_BUILD_PLUGIN)
  include(FetchContent)
  FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 9.0.1 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(JUCE)
  juce_add_plugin(G3XModulation COMPANY_NAME "G3X Audio"
    BUNDLE_ID "com.g3xaudio.modulation"
    PLUGIN_MANUFACTURER_CODE G3Xa PLUGIN_CODE Modu
    FORMATS VST3 Standalone PRODUCT_NAME "G3X Modulation"
    IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE COPY_PLUGIN_AFTER_BUILD FALSE)
  target_sources(G3XModulation PRIVATE src/PluginProcessor.cpp src/PluginProcessor.hpp src/PluginEditor.cpp src/PluginEditor.hpp)
  target_include_directories(G3XModulation PRIVATE src)
  target_compile_definitions(G3XModulation PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
  target_link_libraries(G3XModulation PRIVATE G3XModulationDSP juce::juce_audio_utils)
endif()
if(G3X_BUILD_TESTS)
  enable_testing()
  add_executable(G3XModulationTests tests/EngineTests.cpp)
  target_link_libraries(G3XModulationTests PRIVATE G3XModulationDSP)
  add_test(NAME G3XModulationDSP COMMAND G3XModulationTests)
endif()
