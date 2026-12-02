/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 swtdr34mz (SÜDPOL 1A) */
/* SÜDPOL 1A as a plugin (VST3, AU on the Mac) and a standalone app: the engine (dsp/nique.h), all its parameters for
 * the host (automation, saved with the project), its programs as the host's programs (the factory's, then your own:
 * files in Documents/SUEDPOL 1A/Presets), MIDI in (notes, pitch bend, the mod wheel, sustain, CC 120/121/123), the
 * host's tempo and position (MST CLK). And the sound's own tools: INIT, MUTATE, RANDOMIZE, LIKE. */
#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include <atomic>
#include "nique.h"
#include "SwtdRemote.h"

class NiqueProcessor : public juce::AudioProcessor
{
public:
    NiqueProcessor();
    ~NiqueProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout &layouts) const override;
    void processBlock(juce::AudioBuffer<float> &, juce::MidiBuffer &) override;

    juce::AudioProcessorEditor *createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 8.0; }

    /* A VST3 host (Cubase, FL Studio) sizes its program parameter when the plugin opens: a patch saved later lay
     * past that size, so the host answered the save with another patch. The VST3 host is told a fixed number
     * of slots instead; the slots past the real patches are empty. */
    static constexpr int HOST_PROGRAMS = 1024;
    int getNumPrograms() override { return wrapperType == wrapperType_VST3 ? juce::jmax(HOST_PROGRAMS, programCount()) : programCount(); }
    int programCount() const { return nq::numPresets() + (int)userPresets.size(); }
    int getCurrentProgram() override { return program; }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int, const juce::String &) override {}

    void getStateInformation(juce::MemoryBlock &destData) override;
    void setStateInformation(const void *data, int sizeInBytes) override;

    /* your own programs */
    struct UserPreset {
        juce::String name;
        std::vector<float> v;
    };
    std::vector<UserPreset> userPresets;
    static juce::File presetFolder();
    void loadUserPresets();
    /* the folder read again (after an import): the sound playing keeps its number */
    void rescanUser()
    {
        auto cur = getProgramName(program);
        loadUserPresets();
        if (getProgramName(program) != cur)
            for (int i = programCount(); --i >= 0;)
                if (getProgramName(i) == cur) {
                    program = i;
                    break;
                }
        updateHostDisplay(ChangeDetails().withProgramChanged(true));
    }
    int writePreset(const juce::String &name);   /* the sound as it is, kept under this name: its program number */
    std::vector<float> programValues(int index);

    /* the sound's own tools (message thread); morph: 0 the sound, 1 the wheel's morph, 2 velocity's */
    void initSound();
    void mutate(int morph);
    void randomize(int morph);
    void clearMorph(int morph);
    /* LIKE: up to 50 versions of the sound while it is made (kept with the project) */
    void like();
    void recallLike(int k);
    int numLikes() const { return (int)likes.size(); }
    int likePos = -1;

    std::vector<float> values();         /* the sound as it is now */
    void setValues(const std::vector<float> &v);

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    static juce::String paramId(int i) { return nq::PARAMS[i].id; }

    /* the panel's wheel and stick (-1: untouched), and what the panel shows */
    std::atomic<float> uiWheel{-1.0f}, uiBend{-1.0f};
    std::atomic<float> wheelPos{0.0f}, bendPos{0.5f}, lfoLevel{0.0f}, outLevel{0.0f};
    std::atomic<int> voices{0};
    std::atomic<int> uiLayout{0};          /* 0 NORMAL (wide), 1 4:3 */
    std::atomic<int> uiPalette{0};         /* 0 SIGNAL ORANGE, 1 PETROL */
    std::atomic<float> uiScale{-1.0f};    /* the window's size (-1: never set: as large as the screen allows) */
    std::atomic<bool> panicRequest{false};

private:
    nq::Engine engine;
    std::vector<std::atomic<float> *> raw;
    float sent[nq::NPARAMS] = {};
    bool fresh = true;
    int program = 0;
    float lastWheelUi = -1.0f, lastBendUi = -1.0f;
    std::vector<std::vector<float>> likes;
    uint32_t seed = 1;
    void handleMidi(const juce::MidiMessage &m);

public:
    /* the phone remote (swtd-remote/): the main controls from a phone on the Wi-Fi */
    swtd::remote::Remote remote{juce::String(juce::CharPointer_UTF8("S\xc3\x9c" "DPOL 1A")), juce::Colour(0xffe46a1c), this};

private:
    void setupRemote();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(NiqueProcessor)
};
