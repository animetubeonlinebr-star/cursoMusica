#pragma once

#include <juce_core/juce_core.h>
#include <juce_data_structures/juce_data_structures.h>

namespace cursomusica::data
{

// Local student accounts: a user name and a password, nothing else.
//
// The account exists for two reasons only: keep one student's progress apart
// from another's on the same machine, and name the row in the PostgreSQL mirror
// (ADR 0006). No e-mail, no birth date, no personal data (ADR 0009).
//
// The password is never stored. The settings file keeps a random salt and a
// PBKDF2-HMAC-SHA256 digest, so a copy of `CursoMusica.settings` does not reveal
// any password (docs/SECURITY.md).
class UserAccounts
{
public:
    explicit UserAccounts (juce::PropertiesFile& storage);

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

    bool hasUsers() const;
    juce::String getLastUsername() const;

    // Session: the account signed in right now, empty when signed out. It
    // namespaces the local progress and names the student row in the mirror.
    void setCurrentUser (const juce::String& username);
    juce::String getCurrentUser() const;

    // Removes every account (tests and a fresh start); the session goes with it.
    void clearAll();

private:
    static juce::String canonical (const juce::String& username);
    static juce::String makeSalt();
    static juce::String hashPassword (const juce::String& password,
                                      const juce::String& salt,
                                      int iterations);
    static bool equalsConstantTime (const juce::String& a, const juce::String& b);

    juce::String keyFor (const juce::String& canonicalName, const char* field) const;

    juce::PropertiesFile& properties;
    int iterations = defaultIterations;
};

} // namespace cursomusica::data
