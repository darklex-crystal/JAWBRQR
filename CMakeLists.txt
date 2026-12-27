cmake_minimum_required(VERSION 3.22)

project(JAWBRQR VERSION 2.2.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

if(NOT JUCE_DIR)
    set(JUCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/JUCE")
endif()

add_subdirectory(${JUCE_DIR} JUCE_BINARY_DIR EXCLUDE_FROM_ALL)

# En compilation croisée, l'outil juce_vst3_helper (qui génère moduleinfo.json)
# ne peut pas s'exécuter sur la machine hôte : on l'ignore. Le plugin reste
# parfaitement fonctionnel, moduleinfo.json est un fichier d'information.
if(CMAKE_CROSSCOMPILING)
    set(JAWBRQR_AUTO_MANIFEST FALSE)
else()
    set(JAWBRQR_AUTO_MANIFEST TRUE)
endif()

juce_add_plugin(JAWBRQR
    COMPANY_NAME "Lex Audio"
    BUNDLE_ID "com.lexaudio.jawbrqr"
    PLUGIN_MANUFACTURER_CODE LexA
    PLUGIN_CODE Jwbq
    PRODUCT_NAME "JAWBRQR"
    DESCRIPTION "JAWBRQR - Lex Edition : synthetiseur de basses brutal"
    FORMATS VST3 Standalone
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_CATEGORIES Instrument Synth
    VST3_AUTO_MANIFEST ${JAWBRQR_AUTO_MANIFEST}
    AU_MAIN_TYPE kAudioUnitType_MusicDevice
)

juce_generate_juce_header(JAWBRQR)

target_sources(JAWBRQR PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/dsp/JawbrqrDSP.h
    Source/dsp/JawbrqrFX.h
    Source/dsp/JawbrqrEngine.h
    Source/dsp/JawbrqrParams.h
    Source/dsp/JawbrqrPresets.h
    Source/ui/NeonLookAndFeel.h
    Source/ui/NeonWidgets.h
    Source/ui/NeonWidgets.cpp
    Source/ui/MascotComponent.h
    Source/ui/MascotComponent.cpp
)

# Compatibilité MinGW (compilation croisée depuis Linux) uniquement
if (WIN32 AND NOT MSVC)
    target_sources(JAWBRQR PRIVATE Source/MinGwCompat.cpp)
endif()

target_compile_definitions(JAWBRQR PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
    JUCE_REPORT_APP_USAGE=0
    JUCE_STRICT_REFCOUNTEDPOINTER=1
    JUCE_MODAL_LOOPS_PERMITTED=1
    JUCE_USE_WINDOWS_MEDIA_FORMAT=0
    JUCE_USE_CDBURNER=0
)

target_link_libraries(JAWBRQR
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# --- Bibliothèques système Windows -------------------------------------------
# MSVC les récupère via #pragma comment(lib, ...) ; les autres compilateurs
# (clang-cl, MinGW) ont besoin de les lister explicitement.
if (WIN32 AND NOT MSVC)
    # lier statiquement les runtimes C/C++ pour ne dépendre d'aucune DLL tierce
    # (les cibles finales sont créées par juce_add_plugin)
    foreach(_t JAWBRQR_Standalone JAWBRQR_VST3)
        if (TARGET ${_t})
            target_link_options(${_t} PRIVATE -static -static-libgcc)
        endif()
    endforeach()
endif()

if (WIN32)
    target_link_libraries(JAWBRQR PRIVATE
        user32 gdi32 ole32 oleaut32 uuid comdlg32 comctl32 shell32 shlwapi
        version winmm ws2_32 wininet crypt32 dbghelp imm32 opengl32
        rstrtmgr uxtheme d2d1 dwrite shcore d3d11 dxgi dcomp dwmapi sapi)
endif()

