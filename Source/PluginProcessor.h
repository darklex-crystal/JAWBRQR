/*
    JAWBRQR — LEX EDITION
    PluginProcessor.h — processeur audio (VST3 + Standalone)
*/

#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "dsp/JawbrqrEngine.h"
#include "dsp/JawbrqrPresets.h"

class JawbrqrProcessor : public juce::AudioProcessor,
                         private juce::Timer
{
public:
    JawbrqrProcessor();
    ~JawbrqrProcessor() override;

    //=== AudioProcessor ===========================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "JAWBRQR"; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 4.0; }

    int getNumPrograms() override { return jw::numPresets(); }
    int getCurrentProgram() override { return currentPreset; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    //=== Accès projet =============================================
    juce::AudioProcessorValueTreeState apvts;
    jw::Engine engine;

    // NOTE v2.1 : l'ancien membre « seq » (copie morte des patterns)
    // a été supprimé. La source unique des patterns est engine.patterns.

    //=== Presets ==================================================
    void loadPreset (int index);
    void loadInitPreset();
    int  getCurrentPreset() const { return currentPreset; }
    juce::String getCurrentPresetName() const;
    void nextPreset (int delta);
    void saveUserPreset (const juce::File& file);
    bool loadUserPreset (const juce::File& file);

    //=== Édition de séquence (utilisée par l'éditeur) =============
    jw::Step& stepRef (int pattern, int index);
    void createAudioFileForTest (const juce::File& file); // rendu hors ligne (diagnostic)

    //=== Mesures pour l'interface =================================
    float getCpuLoad() const noexcept { return measuredCpu; }
    float getPeak() const noexcept { return meterPeak.load(); }
    int   getActiveVoices() const noexcept { return engine.activeVoiceCount; }

    //=== Analyseur (spectre + oscilloscope + stéréo) ==============
    static constexpr int kFftOrder = 11;                 // 2048 points
    static constexpr int kFftSize  = 1 << kFftOrder;
    static constexpr int kScopeSize = 2048;              // points de scope exposés
    static constexpr int kScopeRing = 4096;              // anneau interne
    void copySpectrum (float* destL, int numBins) const;
    // Remplit destL/destR avec les numBins DERNIERS échantillons audio
    // (ordre chronologique), valeurs brutes -1..+1. Source du SCOPE et du mode STEREO.
    void copyScope (float* destL, float* destR, int numBins) const;

    //=== État divers ==============================================
    bool  hostIsPlaying = false;
    double hostPpq = 0.0;
    float hostBpm = 120.0f;
    std::atomic<bool> editorOpen { false };
    std::atomic<float> uiModWheel { 0.0f }, pendingModWheel { -1.0f }, pendingPitch { 2.0f };
    std::atomic<bool> pendingPanic { false };
    void requestPanic() noexcept { pendingPanic.store(true); }

    juce::MidiKeyboardState keyboardState;

    std::atomic<float> uiJawMeter { 0.0f };
    std::atomic<int>   uiStepIndex { 0 };

private:
    void timerCallback() override;
    void updateEngineParams();
    void pushSpectrum (const juce::AudioBuffer<float>& buffer);
    void captureScope (const juce::AudioBuffer<float>& buffer);
    juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    int currentPreset = 0;
    std::vector<float> monoScratch;
    float measuredCpu = 0.0f;
    std::atomic<float> meterPeak { 0.0f };

    // FFT radix-2 complexe maison (aucune dépendance juce::dsp).
    // v2.1 : l'ancienne implémentation n'opérait que sur la partie réelle
    // (partie imaginaire ignorée) -> magnitudes fausses. fftRe/fftIm sont
    // pré-alloués, jamais d'allocation sur le thread audio.
    void computeFftMagnitudes (const juce::AudioBuffer<float>& buffer);
    std::vector<float> fftRe, fftIm;
    mutable juce::CriticalSection spectrumLock;
    std::vector<float> spectrumSnapshot;
    // oscilloscope : anneau écrit par processBlock, lu par l'éditeur
    std::vector<float> scopeRingL, scopeRingR;
    int scopeWritePos = 0;
    mutable juce::CriticalSection scopeLock;
    std::atomic<double> lastSampleRate { 44100.0 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (JawbrqrProcessor)
};

