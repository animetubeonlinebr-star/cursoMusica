/*
    CursoMusicaMigrator — moves everything the app used to keep in
    CursoMusica.settings into the central PostgreSQL schema (ADR 0010), and can
    put the original file back byte for byte.

    Usage:
      CursoMusicaMigrator [options]

      --settings <file>   settings file to import (default: the app's own)
      --host <h>          PostgreSQL host   (default: bootstrap / PGHOST)
      --port <p>          PostgreSQL port   (default: 5432)
      --user <u>          PostgreSQL user   (default: bootstrap / PGUSER)
      --database <d>      database name     (default: curso-musica)
      --schema <s>        schema name       (default: curso-musica)
      --dry-run           read and report, write nothing
      --export <file>     write the latest snapshot back to <file> and stop
      --archive           rename the imported settings file to .imported
      --help

    Exit codes: 0 ok, 1 connection/schema error, 2 nothing to import.
*/
#include <juce_core/juce_core.h>
#include <juce_data_structures/juce_data_structures.h>

#include <cstdlib>
#include <cstdio>
#include <iostream>
#include <string>

#ifdef _WIN32
 #include <conio.h>
 #include <io.h>
#else
 #include <termios.h>
 #include <unistd.h>
#endif

#include "Data/Bootstrap.h"
#include "Data/ProgressDatabase.h"

namespace
{
    using namespace cursomusica::data;

    struct Options
    {
        juce::String settingsFile;
        juce::String exportFile;
        PostgresConfig config;
        bool dryRun = false;
        bool archive = false;
        bool help = false;
        juce::String error;
    };

    void printUsage()
    {
        std::cout << "CursoMusicaMigrator: importa CursoMusica.settings para o PostgreSQL\n"
                     "  --settings <arquivo>  arquivo a importar (padrao: o do app)\n"
                     "  --host <h> --port <p> --user <u> --database <d> --schema <s>\n"
                     "  --dry-run             nao grava nada, so relata\n"
                     "  --export <arquivo>    devolve o ultimo snapshot ao formato original\n"
                     "  --archive             renomeia o arquivo importado para .imported\n"
                     "  --help\n"
                     "\n"
                     "Sem PGPASSWORD/pgpass, o terminal pede a senha; ela nao e gravada.\n";
    }

    bool stdinIsTerminal()
    {
#ifdef _WIN32
        return _isatty (_fileno (stdin)) != 0;
#else
        return isatty (STDIN_FILENO) != 0;
#endif
    }

    juce::String readPassword()
    {
        std::cout << "Senha PostgreSQL (nao sera gravada): " << std::flush;

        std::string value;

#ifdef _WIN32
        for (;;)
        {
            const int ch = _getch();

            if (ch == '\r' || ch == '\n')
                break;

            if (ch == 3)
            {
                std::cout << "\n";
                std::exit (1);
            }

            if (ch == 8)
            {
                if (! value.empty())
                {
                    value.pop_back();
                    std::cout << "\b \b" << std::flush;
                }
                continue;
            }

            if (ch >= 32 && ch < 127)
            {
                value.push_back (static_cast<char> (ch));
                std::cout << '*' << std::flush;
            }
        }
        std::cout << "\n";
#else
        termios oldSettings {};

        if (tcgetattr (STDIN_FILENO, &oldSettings) == 0)
        {
            auto newSettings = oldSettings;
            newSettings.c_lflag &= ~static_cast<tcflag_t> (ECHO);
            tcsetattr (STDIN_FILENO, TCSANOW, &newSettings);
            std::getline (std::cin, value);
            tcsetattr (STDIN_FILENO, TCSANOW, &oldSettings);
        }
        else
        {
            std::getline (std::cin, value);
        }

        std::cout << "\n";
#endif

        return juce::String::fromUTF8 (value.c_str());
    }

    juce::File defaultSettingsFile()
    {
        juce::PropertiesFile::Options options;
        options.applicationName = "CursoMusica";
        options.filenameSuffix = ".settings";
        options.folderName = "CursoMusica";
        options.osxLibrarySubFolder = "Application Support";
        options.storageFormat = juce::PropertiesFile::storeAsXML;

        return options.getDefaultFile();
    }

    bool parseOptions (int argc, char** argv, Options& options)
    {
        const auto bootstrap = Bootstrap().getDatabaseConfig();
        options.config = bootstrap;

        const auto fromEnv = PostgresConfig::fromEnvironment();

        if (options.config.host.isEmpty())
            options.config = fromEnv;

        for (int i = 1; i < argc; ++i)
        {
            const juce::String arg (argv[i]);
            const auto next = [&] () -> juce::String
            {
                return i + 1 < argc ? juce::String (argv[++i]) : juce::String();
            };

            if (arg == "--help" || arg == "-h") options.help = true;
            else if (arg == "--dry-run") options.dryRun = true;
            else if (arg == "--archive") options.archive = true;
            else if (arg == "--settings") options.settingsFile = next();
            else if (arg == "--export") options.exportFile = next();
            else if (arg == "--host") options.config.host = next();
            else if (arg == "--port") options.config.port = next();
            else if (arg == "--user") options.config.user = next();
            else if (arg == "--database") options.config.dbname = next();
            else if (arg == "--schema") options.config.schema = next();
            else
            {
                options.error = "argumento desconhecido: " + arg;
                return false;
            }
        }

        return true;
    }

    // Reads the settings XML as a flat key/value map, exactly as the app wrote it.
    std::map<juce::String, juce::String> readSettings (const juce::File& file)
    {
        std::map<juce::String, juce::String> values;

        const auto xml = juce::XmlDocument::parse (file);

        if (xml == nullptr)
            return values;

        for (auto* element : xml->getChildIterator())
            if (element->hasTagName ("VALUE"))
                values[element->getStringAttribute ("name")] = element->getStringAttribute ("val");

        return values;
    }

    struct Counters
    {
        int accounts = 0;
        int modules = 0;
        int exercises = 0;
        int settings = 0;
    };

    bool import (ProgressDatabase& db, const std::map<juce::String, juce::String>& values,
                 bool dryRun, Counters& counters)
    {
        // Accounts: the same salt and digest move as they are, so every password
        // keeps working without ever being known by this tool.
        std::map<juce::String, AccountRecord> accounts;

        for (const auto& entry : values)
        {
            if (! entry.first.startsWith ("auth/users/") || ! entry.first.endsWith ("/hash"))
                continue;

            const auto username = entry.first.fromFirstOccurrenceOf ("auth/users/", false, false)
                                            .upToFirstOccurrenceOf ("/", false, false);

            if (username.isEmpty())
                continue;

            const auto field = [&values, &username] (const char* name)
            {
                const auto it = values.find ("auth/users/" + username + "/" + name);
                return it != values.end() ? it->second : juce::String();
            };

            AccountRecord account;
            account.username = ProgressDatabase::canonicalUsername (username);
            account.displayName = field ("display").isNotEmpty() ? field ("display") : username;
            account.salt = field ("salt");
            account.iterations = field ("iterations").getIntValue();
            account.hash = entry.second;

            if (account.hash.isEmpty())
                continue;

            accounts[account.username] = account;
        }

        // Progress: the per-profile keys, plus the legacy unprefixed ones that
        // predate the login screen (they belong to the "local" profile).
        std::map<juce::String, int> highest;
        std::map<juce::String, std::map<juce::String, int>> exercises;

        for (const auto& entry : values)
        {
            juce::String profile;
            juce::String key = entry.first;

            if (key.startsWith ("user/"))
            {
                key = key.fromFirstOccurrenceOf ("user/", false, false);
                profile = key.upToFirstOccurrenceOf ("/", false, false);
                key = key.fromFirstOccurrenceOf ("/", false, false);
            }
            else if (key.startsWith ("auth/") || key.startsWith ("database/")
                     || key.startsWith ("storage/"))
            {
                continue;
            }

            const auto canonical = ProgressDatabase::canonicalUsername (profile);

            if (key == "course/highestPassedModule")
                highest[canonical] = entry.second.getIntValue();
            else if (key.startsWith ("exercise/"))
                exercises[canonical][key.fromFirstOccurrenceOf ("exercise/", false, false)]
                    = entry.second.getIntValue();
        }

        for (const auto& account : accounts)
        {
            if (! dryRun && ! db.saveAccount (account.second))
                return false;

            ++counters.accounts;
        }

        for (const auto& entry : highest)
        {
            const auto profile = entry.first;

            if (accounts.count (profile) == 0)
            {
                AccountRecord placeholder;
                placeholder.username = profile;
                placeholder.displayName = profile;

                if (! dryRun && ! db.saveAccount (placeholder))
                    return false;
            }

            // One synthetic attempt per passed module keeps the number the
            // student earned and records where it came from.
            for (int module = 1; module <= entry.second; ++module)
            {
                if (! dryRun && ! db.recordModuleAttempt (profile, module, true, "migrated"))
                    return false;

                ++counters.modules;
            }
        }

        for (const auto& profile : exercises)
            for (const auto& exercise : profile.second)
            {
                if (! dryRun && ! db.saveExerciseResult (profile.first, exercise.first, exercise.second))
                    return false;

                ++counters.exercises;
            }

        // Everything else is a preference (tuner reference, audio device, VST3
        // folders and plugin cache).
        for (const auto& entry : values)
        {
            if (entry.first.startsWith ("auth/") || entry.first.startsWith ("user/")
                || entry.first.startsWith ("database/") || entry.first.startsWith ("storage/"))
                continue;

            if (! dryRun && ! db.saveSetting (entry.first, entry.second))
                return false;

            ++counters.settings;
        }

        return true;
    }
}

int main (int argc, char** argv)
{
    Options options;

    if (! parseOptions (argc, argv, options))
    {
        std::cerr << options.error << "\n";
        return 1;
    }

    if (options.help)
    {
        printUsage();
        return 0;
    }

    if (! options.config.isEnabled())
    {
        std::cerr << "Nenhum servidor PostgreSQL configurado. Use --host/--user/--database "
                     "ou configure o app uma vez.\n";
        return 1;
    }

    if (options.config.password.isEmpty() && stdinIsTerminal())
        options.config.password = readPassword();

    ProgressDatabase db;

    if (! db.connect (options.config))
    {
        std::cerr << "Falha ao conectar: " << db.lastError() << "\n";
        return 1;
    }

    if (! db.ensureSchema())
    {
        std::cerr << "Falha ao preparar o schema: " << db.lastError() << "\n";
        return 1;
    }

    if (options.exportFile.isNotEmpty())
    {
        const auto payload = db.loadLatestSnapshot();

        if (payload.isEmpty())
        {
            std::cerr << "Nenhum snapshot guardado no banco.\n";
            return 2;
        }

        const juce::File target (juce::File::getCurrentWorkingDirectory()
                                     .getChildFile (options.exportFile));
        target.deleteFile();

        if (! target.replaceWithData (payload.getData(), payload.getSize()))
        {
            std::cerr << "Nao foi possivel escrever " << target.getFullPathName() << "\n";
            return 1;
        }

        std::cout << "Snapshot restaurado em " << target.getFullPathName()
                  << " (" << (int) payload.getSize() << " bytes)\n";
        return 0;
    }

    const juce::File settingsFile = options.settingsFile.isNotEmpty()
                                        ? juce::File (options.settingsFile)
                                        : defaultSettingsFile();

    if (! settingsFile.existsAsFile())
    {
        std::cerr << "Arquivo de configuracoes nao encontrado: "
                  << settingsFile.getFullPathName() << "\n";
        return 2;
    }

    const auto values = readSettings (settingsFile);

    if (values.empty())
    {
        std::cerr << "Nada para importar em " << settingsFile.getFullPathName() << "\n";
        return 2;
    }

    // The raw file goes to the database as bytes, so the migration can be undone
    // exactly (`--export`).
    if (! options.dryRun)
    {
        juce::MemoryBlock raw;
        settingsFile.loadFileAsData (raw);

        if (! db.saveSnapshot (raw, "migrator"))
        {
            std::cerr << "Falha ao guardar o snapshot: " << db.lastError() << "\n";
            return 1;
        }
    }

    Counters counters;

    if (! import (db, values, options.dryRun, counters))
    {
        std::cerr << "Falha na importacao: " << db.lastError() << "\n";
        return 1;
    }

    std::cout << (options.dryRun ? "[dry-run] " : "")
              << "importado: " << counters.accounts << " conta(s), "
              << counters.modules << " gate(s), "
              << counters.exercises << " exercicio(s), "
              << counters.settings << " preferencia(s)\n";

    if (options.archive && ! options.dryRun)
    {
        const auto archived = settingsFile.getNonexistentSibling (false)
                                  .getSiblingFile (settingsFile.getFileName() + ".imported");
        settingsFile.moveFileTo (archived);
        std::cout << "Arquivo original guardado em " << archived.getFullPathName() << "\n";
    }

    return 0;
}
