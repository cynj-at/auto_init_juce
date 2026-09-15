cmake_minimum_required(VERSION 3.15)

# Projektname und Version
project(MyPluginProject VERSION 1.0.0) # Rename your project

# Optional: C++-Standard setzen
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optional: Generiert Gruppen in IDEs wie Xcode / Visual Studio
set(JUCE_ENABLE_MODULE_SOURCE_GROUPS ON)

# Plugin-Name-Definition
set(PLUGIN_NAME {myPlugin})        # set new name

add_subdirectory(submodules/juce)

# disable vst2
set(JUCE_BUILD_VST2 OFF CACHE BOOL "" FORCE)
set(JUCE_ENABLE_VST2 OFF CACHE BOOL "" FORCE)

# Plugin-Ziel hinzufügen – wichtigster Block
juce_add_plugin(${PLUGIN_NAME}            # Rename your Plugin
    COMPANY_NAME "my company"
    IS_SYNTH FALSE                  # TRUE für Synths ohne Audio Input
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE    # Kopiert Plugin nach erfolgreichem Build
    PLUGIN_MANUFACTURER_CODE Juce   # 4-Zeichen-Code
    PLUGIN_CODE MyPl                # 4-Zeichen-Code (z. B. für VST3-ID)
    FORMATS VST3 AU Standalone      # Weitere Formate: AAX, LV2 (wenn supported)
    PRODUCT_NAME ${PLUGIN_NAME}         # Anzeigename im Plugin-Host
)

# disable vst2
target_compile_definitions(${PLUGIN_NAME} PRIVATE
    JUCE_VST3_CAN_REPLACE_VST2=0
)

# Linux/Arch: GTK/WebKit/CURL/ALSA discovery via pkg-config
if(UNIX AND NOT APPLE)
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
    include(FindLinuxDependencies OPTIONAL)
    if(COMMAND target_link_linux_dependencies)
        target_link_linux_dependencies(${PLUGIN_NAME})
    endif()
endif()


# example for adding binary data
# juce_add_binary_data(MyBinaryData
#     SOURCES
#         assets/final-70.png
# )

juce_generate_juce_header(${PLUGIN_NAME})

# Plugin-Quellen angeben
target_sources(${PLUGIN_NAME} PRIVATE     # change to your plugin name
    src/PluginProcessor.cpp
    src/PluginProcessor.h
    src/PluginEditor.cpp
    src/PluginEditor.h
    # add your source files as well
)

# JUCE-Module einbinden – je nach benötigter Funktionalität
target_link_libraries(${PLUGIN_NAME} PRIVATE # change to your plugin name
    # juce::juce_analytics
    # juce::juce_animation
    juce::juce_audio_basics
    # juce::juce_audio_devices
    juce::juce_audio_formats
    juce::juce_audio_plugin_client
    juce::juce_audio_processors
    juce::juce_audio_utils
    # juce::juce_box2d
    juce::juce_core
    # juce::juce_cryptography
    # juce::juce_data_structures
    juce::juce_dsp
    juce::juce_events
    juce::juce_graphics
    juce::juce_gui_basics
    juce::juce_gui_extra
    # juce::juce_javascript
    # juce::juce_midi_ci
    juce::juce_opengl
    # juce::juce_osc
    # juce::juce_product_unlocking
    # juce::juce_video
    # MyBinaryData (if existing)
)

# If no MIDI:
set(JUCE_PLUGIN_WANTS_MIDI_INPUT FALSE)
set(JUCE_PLUGIN_PRODUCES_MIDI_OUTPUT FALSE)
set(JUCE_PLUGIN_IS_MIDI_EFFECT FALSE)

# for jumping
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Optional: Output-Verzeichnisse setzen
set_target_properties(${PLUGIN_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG   "${CMAKE_BINARY_DIR}/bin"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin"
)