#pragma once

#include <juce_core/juce_core.h>

#include <map>

#include "Data/Bootstrap.h"
#include "Data/DataStore.h"

namespace cursomusica::data
{

// Local student accounts: a user name and a password, nothing else.
//
// The account exists for two reasons only: keep one student's progress apart
// from another's, and name the row that owns the progress in the store (ADR
// 0009, ADR 0010). No e-mail, no birth date, no personal data.
//
// The password is never stored. What is stored is a random salt and a
// PBKDF2-HMAC-SHA256 digest, so a copy of the database does not reveal any
// password (docs/SECURITY.md).
//
// Which session is open on this machine lives in the bootstrap file, not in the
// shared store: two computers pointed at the same server must not share "who is
// signed in".
class UserAccounts
{
public:
    UserAccounts (DataStore& store, Bootstrap& bootstrap);

    // Hashing cost. Stored with each digest, so raising the default later keeps
    // the accounts created before it verifying.
    static constexpr int defaultIterations = 120000;

    // Tests lower the cost to keep the suite fast; the value used is persisted.
    void setIterationsForTesting (int newIterations) noexcept { iterations = juce::jmax (1, newIterations); }

    // Empty string when valid, otherwise the message to show the student.
    static juce::String validateUsername (const juce::String& username);
    static juce::String validatePassword (const juce::String& password);

    // Creates the account and signs it in. Empty string on success, otherwise
    // the message to show (invalid name, weak password, mismatched
    // confirmation, name already taken).
    juce::String registerUser (const juce::String& username,
                               const juce::String& password,
                               const juce::String& confirmation);

    bool authenticate (const juce::String& username, const juce::String& password) const;

    bool hasUsers() const { return ! accounts.empty(); }
    juce::String getLastUsername() const;

    // Session: the account signed in right now, empty when signed out. It
    // namespaces the progress, so two accounts never share it.
    void setCurrentUser (const juce::String& username);
    juce::String getCurrentUser() const;

    // Removes every account (tests and a fresh start); the session goes with it.
    void clearAll();

    // Re-reads the account list from the store (another machine may have added
    // one while this one was open).
    void reload();

private:
    static juce::String canonical (const juce::String& username);
    static juce::String makeSalt();
    static juce::String hashPassword (const juce::String& password,
                                      const juce::String& salt,
                                      int iterations);
    static bool equalsConstantTime (const juce::String& a, const juce::String& b);

    DataStore& store;
    Bootstrap& bootstrap;
    std::map<juce::String, AccountRecord> accounts;
    int iterations = defaultIterations;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (UserAccounts)
};

} // namespace cursomusica::data
