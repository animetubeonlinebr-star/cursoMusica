#include "Course/ProgressStore.h"

namespace cursomusica::course
{

ProgressStore::ProgressStore (data::DataStore& storeToUse, const juce::String& profileToUse)
    : store (storeToUse),
      profile (profileToUse.trim().toLowerCase())
{
    load();

   #ifdef TEST_UNLOCK_ALL
    // Test build (REQ-013, ADR 0003 item 7): every module is reachable for
    // inspection. This never touches the real progress record.
    unlockAll = true;
   #endif
}

ProgressStore::~ProgressStore() = default;

void ProgressStore::load()
{
    highestPassedModule.store (store.loadHighestPassed (profile));

    const auto stored = store.loadExerciseAccuracy (profile);

    const juce::ScopedLock lock (exerciseLock);
    exerciseAccuracy.clear();

    for (const auto& entry : stored)
        exerciseAccuracy[entry.first] = entry.second;
}

bool ProgressStore::isModuleUnlocked (int moduleNumber) const noexcept
{
    return unlockAll.load() || progress::isUnlocked (moduleNumber, highestPassedModule.load());
}

void ProgressStore::recordGateResult (int moduleNumber, bool passed)
{
    if (passed && moduleNumber > highestPassedModule.load())
        highestPassedModule.store (moduleNumber);

    store.recordGateResult (profile, moduleNumber, passed);
}

void ProgressStore::recordExerciseResult (const juce::String& exerciseId, double accuracyPercent)
{
    if (exerciseId.isEmpty())
        return;

    const int value = juce::jlimit (0, 100, juce::roundToInt (accuracyPercent));

    {
        const juce::ScopedLock lock (exerciseLock);
        exerciseAccuracy[exerciseId] = value;
    }

    store.recordExerciseResult (profile, exerciseId, value);
}

int ProgressStore::getExerciseAccuracy (const juce::String& exerciseId) const
{
    if (exerciseId.isEmpty())
        return -1;

    const juce::ScopedLock lock (exerciseLock);

    if (const auto it = exerciseAccuracy.find (exerciseId); it != exerciseAccuracy.end())
        return it->second;

    return -1;
}

void ProgressStore::reset()
{
    highestPassedModule.store (0);

    {
        const juce::ScopedLock lock (exerciseLock);
        exerciseAccuracy.clear();
    }

    store.clearProgress (profile);
}

juce::String ProgressStore::getRemoteStatus() const
{
    return store.describe();
}

} // namespace cursomusica::course
