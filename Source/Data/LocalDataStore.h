#pragma once

#include <juce_data_structures/juce_data_structures.h>

#include "Data/DataStore.h"

namespace cursomusica::data
{

// The original storage: one PropertiesFile (`CursoMusica.settings`), key by key.
//
// Kept as the fallback for a machine without a server and as the backend the
// unit tests use. The key layout is the historical one, so a settings file
// written by an older version still reads back unchanged.
class LocalDataStore final : public DataStore
{
public:
    explicit LocalDataStore (juce::PropertiesFile& storage);

    juce::String open() override;
    void close() override;
    juce::String describe() const override;
    bool isRemote() const noexcept override { return false; }

    std::vector<AccountRecord> loadAccounts() override;
    bool saveAccount (const AccountRecord& account) override;
    bool removeAccount (const juce::String& username) override;

    int loadHighestPassed (const juce::String& profile) override;
    void recordGateResult (const juce::String& profile, int module, bool passed) override;
    std::map<juce::String, int> loadExerciseAccuracy (const juce::String& profile) override;
    void recordExerciseResult (const juce::String& profile,
                               const juce::String& exerciseId,
                               int accuracyPercent) override;
    void clearProgress (const juce::String& profile) override;

    juce::String getSetting (const juce::String& key,
                             const juce::String& fallback = {}) override;
    void setSetting (const juce::String& key, const juce::String& value) override;

    void flush() override;

private:
    juce::String progressPrefix (const juce::String& profile) const;

    juce::PropertiesFile& properties;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LocalDataStore)
};

} // namespace cursomusica::data
