#pragma once

#include <juce_core/juce_core.h>

#include <map>
#include <vector>

namespace cursomusica::data
{

// One student account. The password itself is never part of it: only the salt,
// the iteration count and the PBKDF2 digest (docs/SECURITY.md, ADR 0009).
struct AccountRecord
{
    juce::String username;    // canonical: trimmed, lower case
    juce::String displayName; // the spelling the student typed
    juce::String salt;        // Base64, 16 random bytes
    juce::String hash;        // Base64, PBKDF2-HMAC-SHA256
    int iterations = 0;       // cost used to build `hash`
};

// Where the app keeps everything it persists (docs/DATA-MODEL.md).
//
// Two implementations:
//
//   LocalDataStore     the CursoMusica.settings XML file, key by key
//   PostgresDataStore  the relational schema (student, module_attempt,
//                      exercise_progress, app_setting), centralised
//
// The rest of the app only sees this interface, so the storage decision is made
// once, in `Storage`, and never leaks into the course or the audio code.
//
// Contract: reads are cheap and safe on the message thread; writes may be
// queued and reach the backing store later (`flush()` waits for them). Nothing
// here is called from the audio thread (AGENTS.md §1).
class DataStore
{
public:
    virtual ~DataStore() = default;

    // Prepares the store. Empty string on success, otherwise the message to
    // show the student.
    virtual juce::String open() = 0;
    virtual void close() = 0;

    // Human readable destination, for the settings screen and logs. Never
    // contains a password.
    virtual juce::String describe() const = 0;
    virtual bool isRemote() const noexcept = 0;

    // Accounts (REQ-025)
    virtual std::vector<AccountRecord> loadAccounts() = 0;
    virtual bool saveAccount (const AccountRecord& account) = 0;
    virtual bool removeAccount (const juce::String& username) = 0;

    // Progress (REQ-002/REQ-009). `profile` is the canonical account name.
    virtual int loadHighestPassed (const juce::String& profile) = 0;
    virtual void recordGateResult (const juce::String& profile, int module, bool passed) = 0;
    virtual std::map<juce::String, int> loadExerciseAccuracy (const juce::String& profile) = 0;
    virtual void recordExerciseResult (const juce::String& profile,
                                       const juce::String& exerciseId,
                                       int accuracyPercent) = 0;
    virtual void clearProgress (const juce::String& profile) = 0;

    // Preferences that are neither an account nor progress: tuner reference,
    // audio device selection, VST3 folders and the plugin cache.
    virtual juce::String getSetting (const juce::String& key,
                                     const juce::String& fallback = {}) = 0;
    virtual void setSetting (const juce::String& key, const juce::String& value) = 0;

    // Waits until every queued write has landed.
    virtual void flush() = 0;
};

} // namespace cursomusica::data
