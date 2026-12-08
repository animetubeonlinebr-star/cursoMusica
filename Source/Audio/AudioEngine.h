#pragma once

#include <juce_audio_utils/juce_audio_utils.h>

#include <array>
#include <atomic>
#include <vector>

#include "Audio/PitchDetector.h"
#include "Audio/PluginChain.h"
#include "Audio/BackingTrack.h"
#include "Audio/Metronome.h"
#include "Audio/TonePlayer.h"
#include "Course/ExerciseEvaluator.h"
#include "Course/NoteMath.h"
#include "Data/DataStore.h"

namespace cursomusica
{

// Handles device I/O and the real-time audio path.
//
// Real-time rules enforced by the callback in this class:
//   - no heap allocation, no locks, no I/O on the audio thread;
//   - UI <-> audio communication uses atomics and a lock-free FIFO only.
//
// Pitch detection is deliberately kept off the audio thread: the callback
// pushes samples into a lock-free FIFO and a dedicated analysis thread runs
// YIN on them. This keeps the callback bounded regardless of detector cost.
class AudioEngine final : public juce::AudioIODeviceCallback,
                          private juce::ChangeListener,
                          private juce::Thread
{
public:
    explicit AudioEngine (data::DataStore& store);
    ~AudioEngine() override;

    // Prepares the device manager and opens the device the student last chose,
    // or the most suitable one when there is no usable saved choice.
    void initialise();
    void shutdown();

    juce::AudioDeviceManager& getDeviceManager() noexcept { return deviceManager; }
    PluginChain& getPluginChain() noexcept { return pluginChain; }
    Metronome& getMetronome() noexcept { return metronome; }
    TonePlayer& getTonePlayer() noexcept { return tonePlayer; }
    BackingTrack& getBackingTrack() noexcept { return backingTrack; }

    // Drains the detected-note queue into `out` (message thread only). Each
    // event carries the time (seconds since the last reset) it was detected.
    void drainNoteEvents (std::vector<course::NoteEvent>& out);

    // Clears the note queue and the time origin (call when starting an exercise).
    void resetNoteCapture();

    // Re-prepares the plugin chain for the current device settings.
    void preparePluginChain();

    // Tries to open an input device, preferring low-latency backends and small buffers.
    juce::String openBestInputDevice();

    // Applies a buffer size to the current device. Returns an error string on failure.
    juce::String applyBufferSize (int samplesPerBlock);

    // Applies a sample rate to the current device. Returns an error string on failure.
    juce::String applySampleRate (double newSampleRate);

    // Snapshot values, safe to read from the UI thread.
    float getInputLevelDb() const noexcept { return inputLevelDb.load(); }
    float getDetectedFrequencyHz() const noexcept { return detectedFrequencyHz.load(); }
    double getCurrentSampleRate() const noexcept { return currentSampleRate.load(); }
    int getCurrentBlockSize() const noexcept { return currentBlockSize.load(); }
    double getEstimatedLatencyMs() const noexcept { return estimatedLatencyMs.load(); }
    bool isRunning() const noexcept { return running.load(); }
    juce::String getActiveBackendName() const;

    // Monitoring: whether the captured (plugin-processed) input is also sent to
    // the output, so the student hears what they play (client, 2026-11-18: "o
    // aluno precisa ouvir o que está tocando"). On by default; the switch exists
    // so speakers can be used without feedback. Message thread.
    void setMonitoring (bool shouldMonitor) noexcept { monitoring.store (shouldMonitor); }
    bool isMonitoring() const noexcept { return monitoring.load(); }
    void setMonitorGain (float linearGain) noexcept { monitorGain.store (juce::jlimit (0.0f, 2.0f, linearGain)); }
    float getMonitorGain() const noexcept { return monitorGain.load(); }

    // Restarts the metronome and the backing track together, on the same sample,
    // so beat 1 and the first chord always land on the same instant. Without it
    // each kept its own phase from the previous run and the chord changes did
    // not fall on the click (client: "as bases precisam acompanhar o andamento
    // do metrônomo"). Message thread; applied at the top of the next callback.
    void restartTransport() noexcept { transportRestart.store (true); }

    void audioDeviceIOCallbackWithContext (const float* const* inputChannelData,
                                           int numInputChannels,
                                           float* const* outputChannelData,
                                           int numOutputChannels,
                                           int numSamples,
                                           const juce::AudioIODeviceCallbackContext& context) override;

    void audioDeviceAboutToStart (juce::AudioIODevice* device) override;
    void audioDeviceStopped() override;

private:
    void pushSamplesToFifo (const float* data, int numSamples) noexcept;
    void publishDetectedNote (float frequencyHz) noexcept; // analysis thread
    void run() override; // analysis thread: reads the FIFO, runs YIN

    // Opens the device the student chose in Settings, if it can still be
    // reopened; returns false when there is no usable saved choice.
    bool restoreSavedDevice();

    // Records the device now open, so the next launch reopens exactly what
    // Settings left selected. Does nothing when no device is open.
    void saveCurrentDevice();

    data::DataStore& store;

    void changeListenerCallback (juce::ChangeBroadcaster* source) override;

    juce::AudioDeviceManager deviceManager;

    // Peak level published as dB, updated from the audio thread.
    std::atomic<float> inputLevelDb { -100.0f };
    std::atomic<float> detectedFrequencyHz { 0.0f };
    std::atomic<double> currentSampleRate { 0.0 };
    std::atomic<int> currentBlockSize { 0 };
    std::atomic<double> estimatedLatencyMs { 0.0 };
    std::atomic<bool> running { false };
    std::atomic<bool> monitoring { true };
    std::atomic<bool> transportRestart { false };
    std::atomic<float> monitorGain { 0.8f };

    // Lock-free handoff of input audio to the UI/analysis side.
    static constexpr int fifoSize = 1 << 14;
    juce::AbstractFifo audioFifo { fifoSize };
    std::array<float, fifoSize> fifoBuffer {};

    PitchDetector pitchDetector;
    PluginChain pluginChain;
    Metronome metronome;
    TonePlayer tonePlayer;
    BackingTrack backingTrack;

    // Detected-note queue. Single-producer (analysis thread) / single-consumer
    // (message thread), so the atomic indices are enough.
    static constexpr int noteQueueSize = 256;
    std::array<course::NoteEvent, noteQueueSize> noteQueue {};
    std::atomic<int> noteWriteIndex { 0 };
    std::atomic<int> noteReadIndex { 0 };
    std::atomic<double> elapsedSeconds { 0.0 };

    // Tracks the currently sounding note so one note is not queued repeatedly.
    int lastQueuedMidi = -1;
    double lastNoteTime = 0.0;

    // Scratch buffer for the plugin chain, allocated once in audioDeviceAboutToStart.
    juce::AudioBuffer<float> pluginBuffer;
    juce::MidiBuffer pluginMidi;

    // Smooths the published level so the meter does not jump around.
    float levelSmoothingCoefficient = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioEngine)
};

} // namespace cursomusica
