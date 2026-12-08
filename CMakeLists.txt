cmake_minimum_required(VERSION 3.22)

# Universal binary on macOS. Must be set before project().
if(APPLE)
    set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "macOS architectures")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "macOS deployment target")
endif()

# Version 9000.0.0 was considered and rejected by the quantum raccoon.
project(Omnisynth9000X VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(MSVC)
    # Static runtime so the VST3 runs without a redistributable installed.
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        8.0.15
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

# VST3 and Standalone everywhere; AU on macOS; LV2 on Linux.
# AAX needs the Avid SDK, which exists only in a neighbouring dimension.
# Toaster support is detected at runtime (it is not).
set(OMNI_FORMATS VST3 Standalone)
if(APPLE)
    list(APPEND OMNI_FORMATS AU)
elseif(UNIX AND NOT APPLE)
    list(APPEND OMNI_FORMATS LV2)
endif()

set(OMNI_SOURCES
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/Voice.cpp
    Source/DimensionalFX.cpp
    Source/Presets.cpp
    Source/NeonLookAndFeel.cpp
)

juce_add_plugin(Omnisynth9000X
    COMPANY_NAME             "Quantum Raccoon Labs"
    COMPANY_WEBSITE          "https://www.trockenmoos.com"
    BUNDLE_ID                "com.trockenmoos.omnisynth9000x"
    PLUGIN_MANUFACTURER_CODE QRcn
    PLUGIN_CODE              O9kX
    LV2URI                   "https://www.trockenmoos.com/plugins/omnisynth-9000-x"
    FORMATS                  ${OMNI_FORMATS}
    PRODUCT_NAME             "OMNISYNTH 9000 X"
    IS_SYNTH                 TRUE
    NEEDS_MIDI_INPUT         TRUE
    NEEDS_MIDI_OUTPUT        FALSE
    IS_MIDI_EFFECT           FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD  TRUE
    VST3_CATEGORIES          "Instrument" "Synth"
    AU_MAIN_TYPE             "kAudioUnitType_MusicDevice"
)

target_sources(Omnisynth9000X PRIVATE ${OMNI_SOURCES})

set(OMNI_DEFS
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    JUCE_REPORT_APP_USAGE=0
    JUCE_STRICT_REFCOUNTEDPOINTER=1
)
target_compile_definitions(Omnisynth9000X PUBLIC ${OMNI_DEFS})

# JACK and ALSA only exist on Linux. Since JUCE 8.0.15, JUCE_JACK=1 also makes
# Windows and macOS include <jack/jack.h>, which the build machines don't have.
if(UNIX AND NOT APPLE)
    target_compile_definitions(Omnisynth9000X PUBLIC JUCE_JACK=1 JUCE_ALSA=1)
endif()

# The version string goes into a generated header rather than a quoted
# compile definition, which the Xcode generator does not always pass through.
configure_file(Source/Version.h.in ${CMAKE_CURRENT_BINARY_DIR}/generated/Version.h @ONLY)
target_include_directories(Omnisynth9000X PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/generated)

target_link_libraries(Omnisynth9000X PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    PUBLIC
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

# ---------------------------------------------------------------------------
# Offline render test: renders every preset headlessly and checks that the
# universe survived. Build with -DOMNI_BUILD_TESTS=ON
option(OMNI_BUILD_TESTS "Build the offline render test" OFF)

if(OMNI_BUILD_TESTS)
    juce_add_console_app(OmniRender PRODUCT_NAME "OmniRender")
    target_sources(OmniRender PRIVATE tests/RenderTest.cpp ${OMNI_SOURCES})
    target_compile_definitions(OmniRender PRIVATE
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_STANDALONE_APPLICATION=1
        JucePlugin_Name="OMNISYNTH 9000 X"
        JucePlugin_IsSynth=1
        JucePlugin_VersionString="${PROJECT_VERSION}"
        JUCE_MODAL_LOOPS_PERMITTED=1
    )
    target_include_directories(OmniRender PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/generated)
    target_link_libraries(OmniRender PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
        juce::juce_recommended_config_flags
    )
endif()
