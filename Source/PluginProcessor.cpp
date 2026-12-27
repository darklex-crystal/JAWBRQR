/*
    JAWBRQR — LEX EDITION
    PluginProcessor.cpp
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

using namespace juce;

//------------------------------------------------------------------
static StringArray choiceLabelsFor (int paramIndex)
{
    // v2.1 : source unique dans JawbrqrParams.h (partagée avec l'éditeur,
    // qui doit peupler ses ComboBox lui-même — voir NeonChoice).
    const auto list = jw::choiceListForParam (paramIndex);
    StringArray a;
    for (int i = 0; i < list.count; ++i) a.add (list.names[i]);
    return a;
}

//------------------------------------------------------------------
// Interrupteurs réels (0 / 1). Les autres paramètres 0..1 restent continus.
static bool isSwitchParam (int index)
{
    switch (index)
    {
        case jw::P_DIST_ON: case jw::P_BIT_ON: case jw::P_CHORUS_ON: case jw::P_PHASER_ON:
        case jw::P_EQ_ON: case jw::P_COMP_ON: case jw::P_DELAY_ON: case jw::P_REVERB_ON:
        case jw::P_DELAY_SYNC: case jw::P_DELAY_PINGPONG: case jw::P_LFO1_SYNC: case jw::P_LFO2_SYNC:
        case jw::P_SUB_PROTECT: case jw::P_BYPASS_FX: case jw::P_ARP_LATCH: case jw::P_ACID_MODE:
        case jw::P_CHORD_ON: case jw::P_GLIDE_LEGATO: case jw::P_SEQ_PLAY:
            return true;
        default: return false;
    }
}

//------------------------------------------------------------------
JawbrqrProcessor::JawbrqrProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Sidechain", AudioChannelSet::stereo(), true)
                        .withOutput ("Output",    AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "JAWBRQR", createLayout())
{
    fftRe.assign ((size_t) kFftSize, 0.0f);
    fftIm.assign ((size_t) kFftSize, 0.0f);
    spectrumSnapshot.assign ((size_t) kFftSize / 2, 0.0f);
    scopeRingL.assign ((size_t) kScopeRing, 0.0f);
    scopeRingR.assign ((size_t) kScopeRing, 0.0f);
    loadPreset (0);
    startTimerHz (8);
}

JawbrqrProcessor::~JawbrqrProcessor() = default;

//------------------------------------------------------------------
AudioProcessorValueTreeState::ParameterLayout JawbrqrProcessor::createLayout()
{
    AudioProcessorValueTreeState::ParameterLayout layout;
    const jw::ParamInfo* table = jw::paramTable();

    for (int i = 0; i < jw::numParams(); ++i)
    {
        const auto& info = table[i];
        const String id = info.id;
        const String name = info.name;

        const auto choices = choiceLabelsFor (i);
        if (! choices.isEmpty())
        {
            layout.add (std::make_unique<AudioParameterChoice> (ParameterID { id, 1 }, name, choices, (int) info.defaultValue));
        }
        else if (isSwitchParam (i))
        {
            layout.add (std::make_unique<AudioParameterBool> (ParameterID { id, 1 }, name, info.defaultValue > 0.5f));
        }
        else
        {
            const float range = info.maxValue - info.minValue;
            NormalisableRange<float> nr (info.minValue, info.maxValue, range / 10000.0f);
            if (info.skew != 1.0f)
                nr.setSkewForCentre (info.minValue + range * (info.skew < 0.5f ? 0.16f : 0.5f));
            layout.add (std::make_unique<AudioParameterFloat> (ParameterID { id, 1 }, name, nr, info.defaultValue));
        }
    }
    return layout;
}

//------------------------------------------------------------------
void JawbrqrProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    lastSampleRate.store (sampleRate);
    engine.prepare (sampleRate, samplesPerBlock);
    monoScratch.resize (static_cast<size_t>(std::max(64, samplesPerBlock)));
    updateEngineParams();
}

void JawbrqrProcessor::releaseResources()
{
    requestPanic();
}

bool JawbrqrProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto mainOut = layouts.getMainOutputChannelSet();
    if (mainOut != AudioChannelSet::stereo() && mainOut != AudioChannelSet::mono())
        return false;

    const auto mainIn = layouts.getMainInputChannelSet();
    if (! mainIn.isDisabled() && mainIn != AudioChannelSet::stereo() && mainIn != AudioChannelSet::mono())
        return false;

    return true;
}

//------------------------------------------------------------------
void JawbrqrProcessor::updateEngineParams()
{
    for (int i = 0; i < jw::numParams(); ++i)
    {
        if (auto* p = apvts.getRawParameterValue (jw::paramTable()[i].id))
        {
            const float v = p->load();
            // les paramètres de choix sont stockés en entier
            engine.params[i] = v;
        }
    }
}

//------------------------------------------------------------------
void JawbrqrProcessor::processBlock (AudioBuffer<float>& buffer, MidiBuffer& midi)
{
    ScopedNoDenormals noDenormals;
    const int numSamples = buffer.getNumSamples();
    if (numSamples <= 0) return;

    const double startTicks = Time::getHighResolutionTicks();

    updateEngineParams();

    //--- transport ------------------------------------------------
    hostIsPlaying = false;
    hostPpq = 0.0;
    hostBpm = 120.0f;
    if (auto* ph = getPlayHead())
    {
        if (auto pos = ph->getPosition())
        {
            hostIsPlaying = pos->getIsPlaying();
            if (auto ppq = pos->getPpqPosition()) hostPpq = *ppq;
            if (auto bpm = pos->getBpm())         hostBpm = (float) *bpm;
        }
    }
    if (hostBpm < 20.0f || hostBpm > 300.0f) hostBpm = 120.0f;

    if (pendingPanic.exchange(false)) engine.panic();
    const float wheel = pendingModWheel.exchange(-1.0f);
    if (wheel >= 0) { engine.modWheel = wheel; uiModWheel.store(wheel); }
    const float pitch = pendingPitch.exchange(2.0f);
    if (pitch <= 1.0f) engine.bendSemis = pitch * engine.params[jw::P_BEND_RANGE];

    //--- MIDI -----------------------------------------------------
    // clavier virtuel -> flux MIDI
    keyboardState.processNextMidiBuffer (midi, 0, numSamples, true);

    auto output = getBusBuffer (buffer, false, 0);
    auto input = getBusBuffer (buffer, true, 0);
    float* outL = output.getWritePointer(0);
    float* outR = output.getNumChannels() > 1 ? output.getWritePointer(1) : nullptr;
    const float* scL = input.getNumChannels() ? input.getReadPointer(0) : nullptr;
    const float* scR = input.getNumChannels() > 1 ? input.getReadPointer(1) : scL;

    auto renderRange = [&](int start, int end)
    {
        // Small control-rate chunks keep LFOs/arp responsive and respect MIDI offsets.
        for (int off = start; off < end;)
        {
            const int n = std::min (64, end-off);
            float* r = outR ? outR + off : monoScratch.data();
            engine.process (outL + off, r, n, hostBpm,
                hostPpq + (double)off * hostBpm / (60.0 * getSampleRate()), hostIsPlaying,
                scL ? scL + off : nullptr, scR ? scR + off : nullptr);
            if (!outR)
                for (int i=0;i<n;++i) outL[off+i] = .5f * (outL[off+i] + r[i]);
            off += n;
        }
    };

    int cursor = 0;
    for (const auto meta : midi)
    {
        const int pos = jlimit (cursor, numSamples, meta.samplePosition);
        renderRange (cursor, pos);
        cursor = pos;
        const auto msg = meta.getMessage();
        if (msg.isNoteOn()) engine.noteOn (msg.getNoteNumber(), msg.getFloatVelocity());
        else if (msg.isNoteOff()) engine.noteOff (msg.getNoteNumber());
        else if (msg.isPitchWheel())
            engine.bendSemis = ((float) msg.getPitchWheelValue() - 8192.0f) / 8192.0f * engine.params[jw::P_BEND_RANGE];
        else if (msg.isChannelPressure()) engine.aftertouch = (float) msg.getChannelPressureValue() / 127.0f;
        else if (msg.isAftertouch()) engine.aftertouch = (float) msg.getAfterTouchValue() / 127.0f;
        else if (msg.isAllSoundOff()) engine.panic();
        else if (msg.isAllNotesOff()) engine.allNotesOff();
        else if (msg.isController())
        {
            const int cc = msg.getControllerNumber();
            if (cc == 1) { engine.modWheel = (float) msg.getControllerValue() / 127.0f; uiModWheel.store(engine.modWheel); }
            if (cc == 64) engine.setSustain (msg.getControllerValue() >= 64);
            if (cc == 123) engine.allNotesOff();
        }
    }
    renderRange(cursor, numSamples);

    //--- mesures ---------------------------------------------------
    meterPeak.store (std::max (engine.peakL, engine.peakR));
    uiJawMeter.store (engine.work.jawAmount);
    // v2.1 : playhead = pas DANS le pattern (0..len-1), pas un compteur absolu.
    uiStepIndex.store (engine.playheadStep);

    captureScope (buffer);
    // v2.1 : plus de coupure « ECO » qui éteignait l'analyseur sans prévenir.
    if (editorOpen)
        pushSpectrum (buffer);

    const double elapsed = Time::highResolutionTicksToSeconds (Time::getHighResolutionTicks() - startTicks);
    const double blockBudget = (double) numSamples / std::max (1.0, getSampleRate());
    if (blockBudget > 0.0)
    {
        const float load = (float) (elapsed / blockBudget);
        measuredCpu = measuredCpu * 0.9f + load * 0.1f;
    }
}

//------------------------------------------------------------------
void JawbrqrProcessor::captureScope (const AudioBuffer<float>& buffer)
{
    // Écrit toujours (même éditeur fermé) : le scope est correct dès l'ouverture.
    const int n = buffer.getNumSamples();
    if (n <= 0) return;
    const float* l = buffer.getReadPointer (0);
    const float* r = buffer.getNumChannels() > 1 ? buffer.getReadPointer (1) : l;

    const ScopedLock sl (scopeLock);
    const int take = jmin (n, kScopeRing);
    const float* srcL = l + (n - take);
    const float* srcR = r + (n - take);
    for (int i = 0; i < take; ++i)
    {
        scopeRingL[(size_t) scopeWritePos] = srcL[i];
        scopeRingR[(size_t) scopeWritePos] = srcR[i];
        scopeWritePos = (scopeWritePos + 1) % kScopeRing;
    }
}

void JawbrqrProcessor::copyScope (float* destL, float* destR, int numBins) const
{
    if (destL == nullptr || numBins <= 0) return;
    const ScopedLock sl (scopeLock);
    const int n = jmin (numBins, kScopeRing);
    // les n derniers échantillons, du plus ancien au plus récent
    const int start = ((scopeWritePos - n) % kScopeRing + kScopeRing) % kScopeRing;
    for (int i = 0; i < n; ++i)
    {
        const int idx = (start + i) % kScopeRing;
        destL[i] = scopeRingL[(size_t) idx];
        destR[i] = scopeRingR[(size_t) idx];
    }
    for (int i = n; i < numBins; ++i) { destL[i] = 0.0f; destR[i] = 0.0f; }
}

void JawbrqrProcessor::pushSpectrum (const AudioBuffer<float>& buffer)
{
    computeFftMagnitudes (buffer);

    const ScopedLock sl (spectrumLock);
    const int bins = kFftSize / 2;
    for (int i = 0; i < bins; ++i)
    {
        const float mag = Decibels::gainToDecibels (fftRe[(size_t) i], -100.0f);
        const float norm = jlimit (0.0f, 1.0f, (mag + 88.0f) / 88.0f);
        spectrumSnapshot[(size_t) i] = std::max (norm, spectrumSnapshot[(size_t) i] * 0.80f);
    }
}

// FFT radix-2 complexe (Cooley-Tukey itératif), magnitudes dans fftRe[0..N/2).
// v2.1 : remplace l'ancienne transformée « réelle seulement » qui jetait la
// partie imaginaire à chaque papillon et produisait un spectre faux.
void JawbrqrProcessor::computeFftMagnitudes (const AudioBuffer<float>& buffer)
{
    const int n = kFftSize;
    const int avail = buffer.getNumSamples();
    const float* l = buffer.getReadPointer (0);
    const float* r = buffer.getNumChannels() > 1 ? buffer.getReadPointer (1) : l;

    for (int i = 0; i < n; ++i)
    {
        float s = 0.0f;
        if (i < avail) s = 0.5f * (l[i] + r[i]);   // mono-mix L+R
        // fenêtre de Hann
        const float w = 0.5f - 0.5f * std::cos (MathConstants<float>::twoPi * (float) i / (float) (n - 1));
        fftRe[(size_t) i] = s * w;
        fftIm[(size_t) i] = 0.0f;
    }

    // bit-reversal
    for (int i = 1, j = 0; i < n; ++i)
    {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j)
        {
            std::swap (fftRe[(size_t) i], fftRe[(size_t) j]);
            std::swap (fftIm[(size_t) i], fftIm[(size_t) j]);
        }
    }

    // papillons
    for (int len = 2; len <= n; len <<= 1)
    {
        const double ang = -2.0 * MathConstants<double>::pi / (double) len;
        const double wlenR = std::cos (ang), wlenI = std::sin (ang);
        for (int i = 0; i < n; i += len)
        {
            double wr = 1.0, wi = 0.0;
            for (int k = 0; k < len / 2; ++k)
            {
                const int a = i + k, b = i + k + len / 2;
                const double ur = fftRe[(size_t) a], ui = fftIm[(size_t) a];
                const double vr = fftRe[(size_t) b], vi = fftIm[(size_t) b];
                const double tr = vr * wr - vi * wi;
                const double ti = vr * wi + vi * wr;
                fftRe[(size_t) a] = (float) (ur + tr);
                fftIm[(size_t) a] = (float) (ui + ti);
                fftRe[(size_t) b] = (float) (ur - tr);
                fftIm[(size_t) b] = (float) (ui - ti);
                const double nwr = wr * wlenR - wi * wlenI;
                const double nwi = wr * wlenI + wi * wlenR;
                wr = nwr; wi = nwi;
            }
        }
    }

    // magnitudes normalisées (gain cohérent Hann ~0.5, allez-retour mono 0.5)
    const float scale = 2.0f / (float) n;
    for (int i = 0; i < n; ++i)
    {
        const float re = fftRe[(size_t) i] * scale;
        const float im = fftIm[(size_t) i] * scale;
        fftRe[(size_t) i] = std::sqrt (re * re + im * im);
        fftIm[(size_t) i] = 0.0f;
    }
}

void JawbrqrProcessor::copySpectrum (float* dest, int numBins) const
{
    if (dest == nullptr || numBins <= 0) return;
    const ScopedLock sl (spectrumLock);
    const int bins = (int) spectrumSnapshot.size();
    if (bins <= 0) { std::fill (dest, dest + numBins, 0.0f); return; }

    // v2.1 : mapping logarithmique (20 Hz -> Nyquist) avec max par bande.
    // L'ancien mapping linéaire écrasait tout le grave — inadapté aux basses.
    const double sr = std::max (8000.0, lastSampleRate.load());
    const double fMin = 20.0, fMax = sr * 0.5;
    for (int i = 0; i < numBins; ++i)
    {
        const double t0 = (double) i / (double) numBins;
        const double t1 = (double) (i + 1) / (double) numBins;
        const double fa = fMin * std::pow (fMax / fMin, t0);
        const double fb = fMin * std::pow (fMax / fMin, t1);
        int b0 = (int) std::floor (fa / sr * (double) kFftSize);
        int b1 = (int) std::floor (fb / sr * (double) kFftSize);
        b0 = jlimit (1, bins - 1, b0);
        b1 = jmax (b0, jlimit (b0, bins - 1, b1));
        float peak = 0.0f;
        for (int b = b0; b <= b1; ++b) peak = std::max (peak, spectrumSnapshot[(size_t) b]);
        dest[i] = peak;
    }
}

//------------------------------------------------------------------
void JawbrqrProcessor::timerCallback()
{
    engine.decayMeters();
}

//------------------------------------------------------------------
void JawbrqrProcessor::loadPreset (int index)
{
    index = ((index % jw::numPresets()) + jw::numPresets()) % jw::numPresets();
    currentPreset = index;

    jw::Params p;
    jw::applyPreset (index, p);

    for (int i = 0; i < jw::numParams(); ++i)
    {
        if (auto* param = apvts.getParameter (jw::paramTable()[i].id))
        {
            const float value01 = param->convertTo0to1 (p[i]);
            param->setValueNotifyingHost (value01);
        }
    }
    requestPanic();
}

void JawbrqrProcessor::loadInitPreset()
{
    currentPreset = -1;
    jw::Params p;
    jw::applyInitPreset (p);
    for (int i = 0; i < jw::numParams(); ++i)
        if (auto* param = apvts.getParameter (jw::paramTable()[i].id))
            param->setValueNotifyingHost (param->convertTo0to1 (p[i]));
    requestPanic();
}

String JawbrqrProcessor::getCurrentPresetName() const
{
    return currentPreset < 0 ? String("INIT") : String (jw::presetName (currentPreset));
}

void JawbrqrProcessor::nextPreset (int delta)
{
    loadPreset (currentPreset + delta);
}

void JawbrqrProcessor::setCurrentProgram (int index) { loadPreset (index); }

const String JawbrqrProcessor::getProgramName (int index)
{
    return String (jw::presetName (jlimit (0, jw::numPresets() - 1, index)));
}

void JawbrqrProcessor::changeProgramName (int, const String&) {}

//------------------------------------------------------------------
jw::Step& JawbrqrProcessor::stepRef (int pattern, int index)
{
    pattern = jlimit (0, jw::kNumPatterns - 1, pattern);
    index = jlimit (0, jw::kNumSteps - 1, index);
    return engine.patterns[pattern].steps[index];
}

//------------------------------------------------------------------
void JawbrqrProcessor::getStateInformation (MemoryBlock& destData)
{
    auto state = apvts.copyState();

    // séquence
    ValueTree seqTree ("SEQUENCER");
    for (int p = 0; p < jw::kNumPatterns; ++p)
    {
        ValueTree pat ("PATTERN");
        pat.setProperty ("index", p, nullptr);
        pat.setProperty ("length", engine.patterns[p].length, nullptr);
        for (int s = 0; s < jw::kNumSteps; ++s)
        {
            const auto& st = engine.patterns[p].steps[s];
            ValueTree step ("STEP");
            step.setProperty ("i", s, nullptr);
            step.setProperty ("on", st.on, nullptr);
            step.setProperty ("note", st.note, nullptr);
            step.setProperty ("vel", st.vel, nullptr);
            step.setProperty ("gate", st.gate, nullptr);
            step.setProperty ("acc", st.accent, nullptr);
            step.setProperty ("sld", st.slide, nullptr);
            step.setProperty ("rat", st.ratchet, nullptr);
            pat.addChild (step, -1, nullptr);
        }
        seqTree.addChild (pat, -1, nullptr);
    }
    if (auto old = state.getChildWithName("SEQUENCER"); old.isValid()) state.removeChild(old,nullptr);
    state.addChild (seqTree, -1, nullptr);
    state.setProperty ("presetIndex", currentPreset, nullptr);

    std::unique_ptr<XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void JawbrqrProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml == nullptr) return;

    auto state = ValueTree::fromXml (*xml);
    if (! state.isValid()) return;

    auto seqTree = state.getChildWithName ("SEQUENCER");
    if (seqTree.isValid())
    {
        for (int c = 0; c < seqTree.getNumChildren(); ++c)
        {
            auto pat = seqTree.getChild (c);
            const int p = (int) pat.getProperty ("index", 0);
            if (p < 0 || p >= jw::kNumPatterns) continue;
            engine.patterns[p].length = (int) pat.getProperty ("length", 16);
            for (int s = 0; s < pat.getNumChildren(); ++s)
            {
                auto step = pat.getChild (s);
                const int i = (int) step.getProperty ("i", s);
                if (i < 0 || i >= jw::kNumSteps) continue;
                auto& st = engine.patterns[p].steps[i];
                st.on      = (bool) step.getProperty ("on", false);
                st.note    = (float) (double) step.getProperty ("note", 0.0);
                st.vel     = (float) (double) step.getProperty ("vel", 0.8);
                st.gate    = (float) (double) step.getProperty ("gate", 0.6);
                st.accent  = (bool) step.getProperty ("acc", false);
                st.slide   = (bool) step.getProperty ("sld", false);
                st.ratchet = (int) step.getProperty ("rat", 1);
            }
        }
        state.removeChild (seqTree, nullptr);
    }

    currentPreset = (int) state.getProperty ("presetIndex", 0);
    if (currentPreset < -1 || currentPreset >= jw::numPresets()) currentPreset = -1;
    requestPanic();
    apvts.replaceState (state);
}

//------------------------------------------------------------------
void JawbrqrProcessor::saveUserPreset (const File& file)
{
    MemoryBlock block;
    getStateInformation (block);
    file.replaceWithData (block.getData(), block.getSize());
}

bool JawbrqrProcessor::loadUserPreset (const File& file)
{
    MemoryBlock block;
    if (! file.loadFileAsData (block)) return false;
    setStateInformation (block.getData(), (int) block.getSize());
    return true;
}

//------------------------------------------------------------------
void JawbrqrProcessor::createAudioFileForTest (const File& file)
{
    const double sr = 44100.0;
    const int numSamples = (int) (sr * 4.0);
    AudioBuffer<float> buffer (2, numSamples);
    buffer.clear();

    jw::Engine local;
    for (int i=0;i<jw::numParams();++i) if (auto* v=apvts.getRawParameterValue(jw::paramTable()[i].id)) local.params[i]=v->load();
    local.prepare (sr, 512);
    local.patterns[0] = engine.patterns[0];
    local.noteOn (36, 1.0f);
    for (int off=0;off<numSamples;off+=64) local.process (buffer.getWritePointer(0,off),buffer.getWritePointer(1,off),std::min(64,numSamples-off),120.0f,0.0,false,nullptr,nullptr);

    WavAudioFormat wav;
    file.deleteFile();
    if (auto stream = std::unique_ptr<FileOutputStream> (file.createOutputStream()))
    {
        if (auto writer = std::unique_ptr<AudioFormatWriter> (wav.createWriterFor (stream.get(), sr, 2, 24, {}, 0)))
        {
            stream.release();
            writer->writeFromAudioSampleBuffer (buffer, 0, numSamples);
        }
    }
}

//------------------------------------------------------------------
AudioProcessorEditor* JawbrqrProcessor::createEditor()
{
    editorOpen = true;
    return new JawbrqrEditor (*this);
}

//------------------------------------------------------------------
// Point d'entrée attendu par JUCE (Standalone et VST3)
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new JawbrqrProcessor();
}

