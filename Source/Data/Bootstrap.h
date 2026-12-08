#pragma once

#include <juce_data_structures/juce_data_structures.h>

namespace cursomusica::data
{

// Connection settings for the PostgreSQL database (ADR 0006, ADR 0010).
//
// Since the data is centralised, the app has to know where the server is before
// it can read anything: that single fact — and the machine-local session — is
// all that stays in a local file (see Bootstrap).
struct PostgresConfig
{
    juce::String host;
    juce::String port { "5432" };
    juce::String user;
    juce::String password; // only from the environment / pgpass, never stored
    juce::String dbname { "curso-musica" };
    juce::String schema { "curso-musica" };
    juce::String sslmode;
    bool disabled = false;

    static PostgresConfig fromEnvironment();

    // Remote storage is only attempted when a host is set and the build was not
    // told to stay local. The password is optional (peer/trust auth, pgpass).
    bool isEnabled() const noexcept { return host.isNotEmpty() && ! disabled; }

    juce::String describe() const;
};

// The only local file the app still owns: how to reach the server, and who is
// signed in on this machine.
//
// It is deliberately tiny and contains no student data (no progress, no
// password hash, no audio preference) — those live in PostgreSQL once the
// database is configured (ADR 0010). Keeping the session here is what makes
// "last user" a per-machine fact instead of a shared one.
class Bootstrap
{
public:
    Bootstrap();

    // Explicit file, for the tests and the migrator: the default constructor
    // always uses the application's own bootstrap file.
    explicit Bootstrap (const juce::File& file);

    juce::PropertiesFile& properties() noexcept { return *file; }
    juce::String getFilePath() const;

    bool usesPostgres() const;
    void setUsesPostgres (bool shouldUsePostgres);

    PostgresConfig getDatabaseConfig() const;
    void setDatabaseConfig (const PostgresConfig& config);

    juce::String getLastUsername() const;
    void setLastUsername (const juce::String& username);

    juce::String getCurrentUsername() const;
    void setCurrentUsername (const juce::String& username);

private:
    std::unique_ptr<juce::PropertiesFile> file;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Bootstrap)
};

} // namespace cursomusica::data
