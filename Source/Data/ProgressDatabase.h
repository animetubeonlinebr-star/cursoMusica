#pragma once

#include <juce_core/juce_core.h>

#include <utility>
#include <vector>

#include "Data/Bootstrap.h"
#include "Data/DataStore.h"

namespace cursomusica::data
{

// Thin, synchronous client for the central schema (docs/DATA-MODEL.md, ADR 0010):
//
//   student            one row per account: name, salt, PBKDF2 digest
//   module_attempt     append-only history of gate results
//   exercise_progress  last accuracy per exercise
//   app_setting        tuner reference, audio device, VST3 folders and cache
//   settings_snapshot  the original settings file, kept as bytes for rollback
//   v_student_progress view: highest passed module, derived from the attempts
//
// The class is deliberately low-level and synchronous: the caller decides the
// thread. PostgresDataStore calls it from a writer thread so neither the audio
// nor the UI thread ever blocks on the network (AGENTS.md §1).
//
// When the build has no libpq (CURSOMUSICA_HAS_POSTGRES undefined), every method
// degrades to a no-op and the app runs on the local file.
class ProgressDatabase
{
public:
    ProgressDatabase();
    ~ProgressDatabase();

    // True when this build was compiled against libpq.
    static bool isCompiledIn() noexcept;

    // Opens the connection. Returns false and sets lastError() on failure.
    bool connect (const PostgresConfig& config);
    void disconnect();
    bool isConnected() const noexcept { return connection != nullptr; }

    // Creates the schema, the tables and the view if they do not exist, and
    // migrates the v1 tables when they are present (idempotent).
    bool ensureSchema();

    // Round trip used by the settings window ("Testar conexão").
    bool testConnection();

    // Accounts (REQ-025)
    std::vector<AccountRecord> loadAccounts();
    bool saveAccount (const AccountRecord& account);
    bool removeAccount (const juce::String& username);

    // Progress (REQ-002/REQ-009)
    int loadHighestPassed (const juce::String& username);
    bool recordModuleAttempt (const juce::String& username, int module, bool passed,
                              const juce::String& source = "gate");
    std::vector<std::pair<juce::String, int>> loadExerciseResults (const juce::String& username);
    bool saveExerciseResult (const juce::String& username, const juce::String& exerciseId,
                             int accuracyPercent);
    bool clearProgress (const juce::String& username);

    // Preferences (tuner, audio device, VST3)
    std::vector<std::pair<juce::String, juce::String>> loadSettings();
    juce::String loadSetting (const juce::String& key);
    bool saveSetting (const juce::String& key, const juce::String& value);

    // The whole settings file as bytes, so a migration can be undone exactly
    // (ADR 0010: "converter em array de bytes e devolver ao formato original").
    bool saveSnapshot (const juce::MemoryBlock& payload, const juce::String& source);
    juce::MemoryBlock loadLatestSnapshot();

    // Canonical account name used as the row identity (lower case, 3..24 chars).
    static juce::String canonicalUsername (const juce::String& username);

    const juce::String& lastError() const noexcept { return error; }
    const PostgresConfig& getConfig() const noexcept { return config; }

private:
    bool query (const juce::String& sql, const std::vector<juce::String>& params,
                std::vector<std::vector<juce::String>>& rows);
    bool command (const juce::String& sql, const std::vector<juce::String>& params = {});

    // Multi-statement scripts (DDL, migration): PQexec, not PQexecParams.
    bool execScript (const juce::String& sql);
    bool ensureStudent (const juce::String& username, juce::int64& id);
    juce::String schemaIdent();

    // PGconn* kept opaque so this header needs no libpq include; that keeps the
    // no-libpq build and the unit tests able to compile it.
    void* connection = nullptr;
    PostgresConfig config;
    juce::String error;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ProgressDatabase)
};

} // namespace cursomusica::data
