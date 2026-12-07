#pragma once

#include <juce_data_structures/juce_data_structures.h>

#include <atomic>
#include <memory>
#include <unordered_map>

#include "Course/ProgressionRule.h"
#include "Data/AppSettings.h"
#include "Data/ProgressDatabase.h"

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
// Storage is offline-first (ADR 0006): the local PropertiesFile is the fast,
// always-available source, and a background thread mirrors every result to a
// PostgreSQL database (schema "curso-musica" by default). Neither the audio nor
// the UI thread ever touches the network. If the database is unreachable the
// app keeps working locally and reconnects on the next write.
class ProgressStore
{
public:
    // `profile` is the signed-in student (REQ-025). It namespaces the local
    // keys (`user/<profile>/...`) and names the row in the database mirror, so
    // two accounts on the same machine never share progress. Empty keeps the
    // legacy single-profile keys.
    explicit ProgressStore (const juce::String& profile = {});
    ~ProgressStore();

    // True when the module can be opened: either it is unlocked by the linear
    // rule or the test override is active.
    bool isModuleUnlocked (int moduleNumber) const noexcept;

    // Records the gate result for a module; a pass unlocks the next one and is
    // mirrored to the database in the background.
    void recordGateResult (int moduleNumber, bool passed);

    int getHighestPassedModule() const noexcept { return highestPassedModule.load(); }

    // Records the accuracy (0..100) of one exercise attempt. Mirrored to the
    // database in the background, like the module gate.
    void recordExerciseResult (const juce::String& exerciseId, double accuracyPercent);

    // Last accuracy (0..100) of the exercise, or -1 when it was never attempted.
    // Falls back to the database value when this profile has no local record
    // (progress made on another machine).
    int getExerciseAccuracy (const juce::String& exerciseId) const;

    // ADR 0003, item 7: release builds on the test branch open everything.
    void setUnlockAll (bool shouldUnlockAll) noexcept { unlockAll = shouldUnlockAll; }
    bool isUnlockAll() const noexcept { return unlockAll.load(); }

    // Wipes the student's progress: the local record and, when the mirror is
    // configured, the database rows too (docs/DATA.md). Without the remote wipe
    // the next reconcile would bring the old record back.
    void reset();

    // Diagnostics (no secrets): whether remote storage is configured in this
    // environment and whether the background thread currently holds a live
    // connection. Used by logs and the settings screen.
    bool isRemoteConfigured() const noexcept { return remoteConfigured; }
    bool isRemoteConnected() const noexcept { return remoteConnected.load(); }
    juce::String getRemoteStatus() const;

private:
    class SyncThread;

    void load();
    void save() const;
    void enqueueRemote (int moduleNumber, bool passed);
    void enqueueRemoteExercise (const juce::String& exerciseId, double accuracyPercent);
    void enqueueRemoteWipe();

    // The key is "<prefix>exercise/<id>", the value is the accuracy in percent.
    juce::String exerciseKey (const juce::String& exerciseId) const;

    std::atomic<int> highestPassedModule { 0 };
    std::atomic<bool> unlockAll { false };
    std::atomic<bool> remoteConnected { false };
    bool remoteConfigured = false;

    // A reset must clear the mirror too; until that wipe lands, the background
    // reconcile must not raise the local record from the still-stale remote row
    // (otherwise the erased progress would come straight back). recordLock
    // serialises reset() against that reconcile.
    juce::CriticalSection recordLock;
    std::atomic<bool> remoteWipePending { false };

    // Shared with every other persisting component (see AppSettings): a second
    // PropertiesFile over the same file would drop the keys it never loaded.
    juce::PropertiesFile& properties;
    juce::String keyPrefix;
    juce::String highestPassedKey;
    data::PostgresConfig config;
    std::unique_ptr<SyncThread> sync;

    // Last accuracy per exercise, mirrored to the local file on every write.
    mutable juce::CriticalSection exerciseLock;
    std::unordered_map<juce::String, int> exerciseAccuracy;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ProgressStore)
};

} // namespace cursomusica::course
