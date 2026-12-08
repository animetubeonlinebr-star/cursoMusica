#include "Data/Bootstrap.h"

#include "Data/AppSettings.h"

namespace cursomusica::data
{

namespace
{
    constexpr const char* modeKey    = "storage/mode";
    constexpr const char* hostKey    = "database/host";
    constexpr const char* portKey    = "database/port";
    constexpr const char* userKey    = "database/user";
    constexpr const char* nameKey    = "database/name";
    constexpr const char* schemaKey  = "database/schema";
    constexpr const char* sslModeKey = "database/sslmode";
    constexpr const char* lastUserKey    = "session/lastUser";
    constexpr const char* currentUserKey = "session/currentUser";
}

PostgresConfig PostgresConfig::fromEnvironment()
{
    PostgresConfig config;

    config.host   = juce::SystemStats::getEnvironmentVariable ("PGHOST", {});
    config.port   = juce::SystemStats::getEnvironmentVariable ("PGPORT", "5432");
    config.user   = juce::SystemStats::getEnvironmentVariable ("PGUSER", {});
    config.password = juce::SystemStats::getEnvironmentVariable ("PGPASSWORD", {});
    config.dbname = juce::SystemStats::getEnvironmentVariable ("PGDATABASE", "curso-musica");
    config.schema = juce::SystemStats::getEnvironmentVariable ("CURSOMUSICA_PG_SCHEMA", "curso-musica");
    config.sslmode = juce::SystemStats::getEnvironmentVariable ("PGSSLMODE", {});
    config.disabled = juce::SystemStats::getEnvironmentVariable ("CURSOMUSICA_PG_DISABLE", {}) == "1";

    return config;
}

juce::String PostgresConfig::describe() const
{
    if (! isEnabled())
        return "PostgreSQL (não configurado)";

    return "PostgreSQL " + host + ":" + port + "/" + dbname + " (schema " + schema + ")";
}

namespace
{
    juce::PropertiesFile::Options bootstrapOptions()
    {
        juce::PropertiesFile::Options options;
        options.applicationName = "CursoMusica";
        options.filenameSuffix = ".bootstrap";
        options.folderName = "CursoMusica";
        options.osxLibrarySubFolder = "Application Support";
        options.storageFormat = juce::PropertiesFile::storeAsXML;
        return options;
    }
}

Bootstrap::Bootstrap (const juce::File& explicitFile)
{
    file = std::make_unique<juce::PropertiesFile> (explicitFile, bootstrapOptions());
}

Bootstrap::Bootstrap()
{
    file = std::make_unique<juce::PropertiesFile> (bootstrapOptions());

    // Upgrade path: before the data moved to the server, the connection was
    // configured inside CursoMusica.settings. Adopt it once so an existing
    // install keeps pointing at the same database.
    if (! file->containsKey (hostKey))
    {
        auto& legacy = AppSettings::get();

        if (legacy.containsKey (hostKey))
        {
            for (const auto* key : { hostKey, portKey, userKey, nameKey, schemaKey })
                file->setValue (key, legacy.getValue (key));

            file->setValue (modeKey, "postgres");
            file->saveIfNeeded();
        }
    }
}

juce::String Bootstrap::getFilePath() const
{
    return file->getFile().getFullPathName();
}

bool Bootstrap::usesPostgres() const
{
    const auto mode = file->getValue (modeKey);

    if (mode.isNotEmpty())
        return mode == "postgres";

    // No explicit choice: centralised storage wins as soon as a server is
    // configured (the installer writes one), otherwise the app stays local.
    return getDatabaseConfig().isEnabled();
}

void Bootstrap::setUsesPostgres (bool shouldUsePostgres)
{
    file->setValue (modeKey, shouldUsePostgres ? "postgres" : "local");
    file->saveIfNeeded();
}

PostgresConfig Bootstrap::getDatabaseConfig() const
{
    PostgresConfig config;

    config.host    = file->getValue (hostKey);
    config.port    = file->getValue (portKey, "5432");
    config.user    = file->getValue (userKey);
    config.dbname  = file->getValue (nameKey, "curso-musica");
    config.schema  = file->getValue (schemaKey, "curso-musica");
    config.sslmode = file->getValue (sslModeKey);

    // The password is never persisted (docs/SECURITY.md); libpq also reads
    // PGPASSWORD and the standard pgpass file when it is left empty.
    config.password = juce::SystemStats::getEnvironmentVariable ("PGPASSWORD", {});

    return config;
}

void Bootstrap::setDatabaseConfig (const PostgresConfig& config)
{
    file->setValue (hostKey, config.host);
    file->setValue (portKey, config.port);
    file->setValue (userKey, config.user);
    file->setValue (nameKey, config.dbname);
    file->setValue (schemaKey, config.schema);
    file->setValue (sslModeKey, config.sslmode);
    file->saveIfNeeded();
}

juce::String Bootstrap::getLastUsername() const
{
    return file->getValue (lastUserKey);
}

void Bootstrap::setLastUsername (const juce::String& username)
{
    file->setValue (lastUserKey, username);
    file->saveIfNeeded();
}

juce::String Bootstrap::getCurrentUsername() const
{
    return file->getValue (currentUserKey);
}

void Bootstrap::setCurrentUsername (const juce::String& username)
{
    file->setValue (currentUserKey, username);
    file->saveIfNeeded();
}

} // namespace cursomusica::data
