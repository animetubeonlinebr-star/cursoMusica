#pragma once

#include <juce_core/juce_core.h>

#include <atomic>
#include <unordered_map>

#include "Course/ProgressionRule.h"
#include "Data/DataStore.h"

namespace cursomusica::course
{

// Persists the student's progress through the linear course: the highest module
// passed. The gate result of a module (>= 90%, REQ-009) is recorded here and
// unlocks the next one. The test override of ADR 0003 (item 7) opens every
// module without touching the real record.
//
// It also remembers the last accuracy of every exercise, so reopening one shows
// the student their previous percentage.
//
// The store decides where that lands (ADR 0010): PostgreSQL when the machine is
// pointed at a server — the gate result becomes a row in `module_attempt` and
// the highest module is derived by the view — or the settings file otherwise.
// Either way the values are cached here, so the UI never waits for storage.
class ProgressStore
{
public:
    // `profile` is the signed-in student (REQ-025): it is the row identity, so
    // two accounts never share progress. Empty maps to the legacy profile.
    ProgressStore (data::DataStore& store, const juce::String& profile = {});
    ~ProgressStore();

    // True when the module can be opened: either it is unlocked by the linear
    // rule or the test override is active.
    bool isModuleUnlocked (int moduleNumber) const noexcept;

    // Records the gate result for a module; a pass unlocks the next one.
    void recordGateResult (int moduleNumber, bool passed);

    int getHighestPassedModule() const noexcept { return highestPassedModule.load(); }

    // Records the accuracy (0..100) of one exercise attempt.
    void recordExerciseResult (const juce::String& exerciseId, double accuracyPercent);

    // Last accuracy (0..100) of the exercise, or -1 when it was never attempted.
    int getExerciseAccuracy (const juce::String& exerciseId) const;

    // ADR 0003, item 7: release builds on the test branch open everything.
    void setUnlockAll (bool shouldUnlockAll) noexcept { unlockAll = shouldUnlockAll; }
    bool isUnlockAll() const noexcept { return unlockAll.load(); }

    // Wipes the student's progress: the gate history and the per-exercise
    // percentages. The account itself stays.
    void reset();

    // Where the progress is being stored, for the settings screen.
    juce::String getRemoteStatus() const;

private:
    void load();

    data::DataStore& store;
    juce::String profile;

    std::atomic<int> highestPassedModule { 0 };
    std::atomic<bool> unlockAll { false };

    mutable juce::CriticalSection exerciseLock;
    std::unordered_map<juce::String, int> exerciseAccuracy;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ProgressStore)
};

} // namespace cursomusica::course
