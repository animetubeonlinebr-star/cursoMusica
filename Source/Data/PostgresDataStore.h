#pragma once

#include "Data/DataStore.h"
#include "Data/ProgressDatabase.h"

#include <memory>

namespace cursomusica::data
{

// Central storage: everything the app persists lives in the PostgreSQL schema
// described by docs/DATA-MODEL.md (ADR 0010).
//
// Reads come from an in-memory cache filled when the store opens, so the UI
// never waits for the network. Writes update the cache and are appended to a
// queue drained by one background thread, so the audio callback and the message
// thread never block on the connection (AGENTS.md §1).
class PostgresDataStore final : public DataStore
{
public:
    explicit PostgresDataStore (const PostgresConfig& config);
    ~PostgresDataStore() override;

    juce::String open() override;
    void close() override;
    juce::String describe() const override;
    bool isRemote() const noexcept override { return true; }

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

    // Last connection or query error, for the settings screen. No secrets.
    juce::String getLastError() const;

private:
    class Writer;

    struct ProfileState
    {
        bool loaded = false;
        int highestPassed = 0;
        std::map<juce::String, int> exercises;
    };

    void loadProfileIfNeeded (const juce::String& profile);
    void noteError (const juce::String& message);

    PostgresConfig config;
    ProgressDatabase database;   // owned by the writer thread
    ProgressDatabase reader;     // message thread only
    std::unique_ptr<Writer> writer;

    mutable juce::CriticalSection lock;
    std::vector<AccountRecord> accounts;
    std::map<juce::String, juce::String> settings;
    std::map<juce::String, ProfileState> profiles;
    juce::String lastError;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PostgresDataStore)
};

} // namespace cursomusica::data
