#include "Data/ProgressDatabase.h"

#ifdef CURSOMUSICA_HAS_POSTGRES
 #include <libpq-fe.h>
#endif

#include <cstring>

namespace cursomusica::data
{

namespace
{
    // The account name is the row identity, so it has to obey the same rule the
    // login screen enforces: lower case, 3..24 characters.
    juce::String canonicalise (const juce::String& raw)
    {
        auto name = raw.trim().toLowerCase();

        if (name.length() > 24)
            name = name.substring (0, 24);

        return name.length() < 3 ? juce::String ("local") : name;
    }
}

ProgressDatabase::ProgressDatabase() = default;
ProgressDatabase::~ProgressDatabase() { disconnect(); }

juce::String ProgressDatabase::canonicalUsername (const juce::String& username)
{
    return canonicalise (username);
}

bool ProgressDatabase::isCompiledIn() noexcept
{
   #ifdef CURSOMUSICA_HAS_POSTGRES
    return true;
   #else
    return false;
   #endif
}

void ProgressDatabase::disconnect()
{
   #ifdef CURSOMUSICA_HAS_POSTGRES
    if (connection != nullptr)
    {
        PQfinish (static_cast<PGconn*> (connection));
        connection = nullptr;
    }
   #endif
}

bool ProgressDatabase::connect (const PostgresConfig& newConfig)
{
    config = newConfig;
    error.clear();

   #ifndef CURSOMUSICA_HAS_POSTGRES
    error = "built without libpq";
    return false;
   #else
    disconnect();

    // Keyword/value arrays rather than a single connection string: a password
    // with spaces or quotes cannot corrupt the parameters, and nothing sensitive
    // is ever concatenated into a string we might log.
    std::vector<const char*> keywords { "host", "port", "user", "dbname", "connect_timeout", "application_name" };
    std::vector<const char*> values   { config.host.toRawUTF8(),
                                        config.port.toRawUTF8(),
                                        config.user.toRawUTF8(),
                                        config.dbname.toRawUTF8(),
                                        "5",
                                        "CursoMusica" };

    // An empty password lets libpq use PGPASSWORD, the pgpass file or trust
    // authentication (docs/POSTGRESQL.md); it is never stored by the app.
    if (config.password.isNotEmpty())
    {
        keywords.insert (keywords.begin() + 3, "password");
        values.insert (values.begin() + 3, config.password.toRawUTF8());
    }

    if (config.sslmode.isNotEmpty())
    {
        keywords.push_back ("sslmode");
        values.push_back (config.sslmode.toRawUTF8());
    }

    keywords.push_back (nullptr);
    values.push_back (nullptr);

    connection = PQconnectdbParams (keywords.data(), values.data(), 0);

    if (connection == nullptr)
    {
        error = "out of memory while connecting";
        return false;
    }

    if (PQstatus (static_cast<PGconn*> (connection)) != CONNECTION_OK)
    {
        error = PQerrorMessage (static_cast<PGconn*> (connection));
        disconnect();
        return false;
    }

    return true;
   #endif
}

juce::String ProgressDatabase::schemaIdent()
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    return {};
   #else
    if (connection == nullptr)
        return {};

    char* escaped = PQescapeIdentifier (static_cast<PGconn*> (connection),
                                        config.schema.toRawUTF8(),
                                        (size_t) config.schema.getNumBytesAsUTF8());
    if (escaped == nullptr)
    {
        error = "invalid schema name";
        return {};
    }

    const juce::String result (escaped);
    PQfreemem (escaped);
    return result;
   #endif
}

bool ProgressDatabase::query (const juce::String& sql, const std::vector<juce::String>& params,
                              std::vector<std::vector<juce::String>>& rows)
{
    rows.clear();

   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (sql, params);
    error = "built without libpq";
    return false;
   #else
    if (connection == nullptr)
    {
        error = "not connected";
        return false;
    }

    std::vector<const char*> values;
    values.reserve (params.size());

    for (const auto& param : params)
        values.push_back (param.toRawUTF8());

    PGresult* result = PQexecParams (static_cast<PGconn*> (connection), sql.toRawUTF8(),
                                     (int) values.size(), nullptr,
                                     values.empty() ? nullptr : values.data(),
                                     nullptr, nullptr, 0);

    const auto status = PQresultStatus (result);

    if (status != PGRES_TUPLES_OK && status != PGRES_COMMAND_OK)
    {
        error = PQresultErrorMessage (result);
        PQclear (result);
        return false;
    }

    const int rowCount = PQntuples (result);
    const int fieldCount = PQnfields (result);

    for (int row = 0; row < rowCount; ++row)
    {
        std::vector<juce::String> fields;
        fields.reserve ((size_t) fieldCount);

        for (int field = 0; field < fieldCount; ++field)
            fields.push_back (juce::String::fromUTF8 (PQgetvalue (result, row, field)));

        rows.push_back (std::move (fields));
    }

    PQclear (result);
    return true;
   #endif
}

bool ProgressDatabase::command (const juce::String& sql, const std::vector<juce::String>& params)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (sql, params);
    error = "built without libpq";
    return false;
   #else
    std::vector<std::vector<juce::String>> ignored;
    return query (sql, params, ignored);
   #endif
}

bool ProgressDatabase::execScript (const juce::String& sql)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (sql);
    error = "built without libpq";
    return false;
   #else
    if (connection == nullptr)
    {
        error = "not connected";
        return false;
    }

    PGresult* result = PQexec (static_cast<PGconn*> (connection), sql.toRawUTF8());
    const auto status = PQresultStatus (result);
    const bool ok = status == PGRES_COMMAND_OK || status == PGRES_TUPLES_OK;

    if (! ok)
        error = PQresultErrorMessage (result);

    PQclear (result);
    return ok;
   #endif
}

bool ProgressDatabase::ensureSchema()
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    error = "built without libpq";
    return false;
   #else
    if (connection == nullptr)
    {
        error = "not connected";
        return false;
    }

    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return false;

    // v2 (docs/DATA-MODEL.md): one row per student, an append-only gate history,
    // the last accuracy per exercise, the preferences and the byte snapshot of
    // the old settings file. The highest passed module is derived by the view,
    // so the same fact is never stored twice.
    const juce::String ddl =
        "CREATE SCHEMA IF NOT EXISTS " + schema + " AUTHORIZATION CURRENT_USER;"

        "CREATE TABLE IF NOT EXISTS " + schema + ".student ("
        "  id bigint GENERATED ALWAYS AS IDENTITY PRIMARY KEY,"
        "  username text NOT NULL UNIQUE"
        "    CHECK (username = lower(username) AND length(username) BETWEEN 3 AND 24),"
        "  display_name text NOT NULL,"
        "  salt text NOT NULL DEFAULT '',"
        "  hash text NOT NULL DEFAULT '',"
        "  iterations integer NOT NULL DEFAULT 0,"
        "  created_at timestamptz NOT NULL DEFAULT now()"
        ");"

        "CREATE TABLE IF NOT EXISTS " + schema + ".module_attempt ("
        "  id bigint GENERATED ALWAYS AS IDENTITY PRIMARY KEY,"
        "  student_id bigint NOT NULL REFERENCES " + schema + ".student (id) ON DELETE CASCADE,"
        "  module_id smallint NOT NULL CHECK (module_id BETWEEN 1 AND 20),"
        "  passed boolean NOT NULL,"
        "  source text NOT NULL DEFAULT 'gate',"
        "  recorded_at timestamptz NOT NULL DEFAULT now()"
        ");"

        "CREATE INDEX IF NOT EXISTS module_attempt_student_idx"
        "  ON " + schema + ".module_attempt (student_id);"

        "CREATE TABLE IF NOT EXISTS " + schema + ".exercise_progress ("
        "  student_id bigint NOT NULL REFERENCES " + schema + ".student (id) ON DELETE CASCADE,"
        "  exercise_id text NOT NULL CHECK (exercise_id LIKE 'EX-%'),"
        "  accuracy smallint NOT NULL CHECK (accuracy BETWEEN 0 AND 100),"
        "  updated_at timestamptz NOT NULL DEFAULT now(),"
        "  PRIMARY KEY (student_id, exercise_id)"
        ");"

        "CREATE TABLE IF NOT EXISTS " + schema + ".app_setting ("
        "  key text PRIMARY KEY,"
        "  value text NOT NULL,"
        "  updated_at timestamptz NOT NULL DEFAULT now()"
        ");"

        "CREATE TABLE IF NOT EXISTS " + schema + ".settings_snapshot ("
        "  id bigint GENERATED ALWAYS AS IDENTITY PRIMARY KEY,"
        "  taken_at timestamptz NOT NULL DEFAULT now(),"
        "  source text NOT NULL,"
        "  payload bytea NOT NULL"
        ");"

        "CREATE OR REPLACE VIEW " + schema + ".v_student_progress AS"
        " SELECT s.id AS student_id,"
        "        COALESCE(max(a.module_id) FILTER (WHERE a.passed), 0)::smallint"
        "          AS highest_passed_module,"
        "        COALESCE(max(a.recorded_at), s.created_at) AS updated_at"
        "   FROM " + schema + ".student s"
        "   LEFT JOIN " + schema + ".module_attempt a ON a.student_id = s.id"
        "  GROUP BY s.id, s.created_at;";

    // Run each statement on its own: PostgreSQL rolls back the whole PQexec
    // transaction if any later statement fails, which used to leave the schema
    // without any table when only the optional index/view was rejected.
    const auto statements = juce::StringArray::fromTokens (ddl, ";", "");

    for (auto statement : statements)
    {
        statement = statement.trim();

        if (statement.isEmpty())
            continue;

        if (! execScript (statement))
        {
            error = "DDL falhou: " + statement.substring (0, 120) + " -- " + error;
            return false;
        }
    }

    std::vector<std::vector<juce::String>> privileges;

    if (query ("SELECT has_schema_privilege(current_user, $1, 'CREATE');",
               { config.schema }, privileges)
        && ! privileges.empty() && ! privileges[0].empty()
        && privileges[0][0] != "t")
    {
        error = "sem permissao CREATE no schema " + config.schema
              + "; como postgres: GRANT USAGE, CREATE ON SCHEMA "
              + schema + " TO " + schema;
        return false;
    }

    // v1 -> v2, only when the old tables are still around. Every step is guarded
    // so a second run neither duplicates the history nor loses a row.
    const juce::String migration =
        "DO $do$ BEGIN"
        " IF to_regclass('" + config.schema + ".progress') IS NOT NULL THEN"

        "  INSERT INTO " + schema + ".student (username, display_name)"
        "    SELECT DISTINCT lower(student_id), student_id FROM " + schema + ".progress"
        "    ON CONFLICT (username) DO NOTHING;"
        "  INSERT INTO " + schema + ".student (username, display_name)"
        "    SELECT DISTINCT lower(student_id), student_id FROM " + schema + ".module_result"
        "    ON CONFLICT (username) DO NOTHING;"
        "  INSERT INTO " + schema + ".student (username, display_name)"
        "    SELECT DISTINCT lower(student_id), student_id FROM " + schema + ".exercise_result"
        "    ON CONFLICT (username) DO NOTHING;"

        "  INSERT INTO " + schema + ".module_attempt"
        "      (student_id, module_id, passed, source, recorded_at)"
        "    SELECT s.id, g.module_id, true, 'migrated', p.updated_at"
        "      FROM " + schema + ".progress p"
        "      JOIN " + schema + ".student s ON s.username = lower(p.student_id)"
        "      CROSS JOIN LATERAL generate_series(1, p.highest_passed_module) AS g(module_id)"
        "     WHERE NOT EXISTS (SELECT 1 FROM " + schema + ".module_attempt a"
        "                        WHERE a.student_id = s.id);"

        "  INSERT INTO " + schema + ".module_attempt"
        "      (student_id, module_id, passed, source, recorded_at)"
        "    SELECT s.id, m.module_id, m.passed, 'migrated', m.recorded_at"
        "      FROM " + schema + ".module_result m"
        "      JOIN " + schema + ".student s ON s.username = lower(m.student_id)"
        "     WHERE NOT EXISTS (SELECT 1 FROM " + schema + ".module_attempt a"
        "                        WHERE a.student_id = s.id"
        "                          AND a.module_id = m.module_id"
        "                          AND a.recorded_at = m.recorded_at);"

        "  INSERT INTO " + schema + ".exercise_progress"
        "      (student_id, exercise_id, accuracy, updated_at)"
        "    SELECT s.id, e.exercise_id, e.accuracy, e.recorded_at"
        "      FROM " + schema + ".exercise_result e"
        "      JOIN " + schema + ".student s ON s.username = lower(e.student_id)"
        "    ON CONFLICT (student_id, exercise_id) DO UPDATE"
        "      SET accuracy = EXCLUDED.accuracy, updated_at = EXCLUDED.updated_at;"
        " END IF;"
        "END $do$;";

    return execScript (migration);
   #endif
}

bool ProgressDatabase::testConnection()
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    error = "built without libpq";
    return false;
   #else
    std::vector<std::vector<juce::String>> rows;
    return query ("SELECT 1;", {}, rows);
   #endif
}

bool ProgressDatabase::ensureStudent (const juce::String& username, juce::int64& id)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (username);
    id = 0;
    error = "built without libpq";
    return false;
   #else
    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return false;

    std::vector<std::vector<juce::String>> rows;
    const auto sql = "INSERT INTO " + schema + ".student (username, display_name)"
                     " VALUES ($1, $1)"
                     " ON CONFLICT (username) DO UPDATE SET username = EXCLUDED.username"
                     " RETURNING id;";

    if (! query (sql, { canonicalise (username) }, rows) || rows.empty() || rows[0].empty())
        return false;

    id = rows[0][0].getLargeIntValue();
    return true;
   #endif
}

std::vector<AccountRecord> ProgressDatabase::loadAccounts()
{
    std::vector<AccountRecord> accounts;

   #ifdef CURSOMUSICA_HAS_POSTGRES
    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return accounts;

    std::vector<std::vector<juce::String>> rows;
    const auto sql = "SELECT username, display_name, salt, hash, iterations FROM "
                     + schema + ".student ORDER BY username;";

    if (! query (sql, {}, rows))
        return accounts;

    for (const auto& row : rows)
    {
        if (row.size() < 5)
            continue;

        AccountRecord account;
        account.username = row[0];
        account.displayName = row[1];
        account.salt = row[2];
        account.hash = row[3];
        account.iterations = row[4].getIntValue();
        accounts.push_back (account);
    }
   #endif

    return accounts;
}

bool ProgressDatabase::saveAccount (const AccountRecord& account)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (account);
    error = "built without libpq";
    return false;
   #else
    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return false;

    const auto sql = "INSERT INTO " + schema + ".student"
                     " (username, display_name, salt, hash, iterations)"
                     " VALUES ($1, $2, $3, $4, $5)"
                     " ON CONFLICT (username) DO UPDATE"
                     "   SET display_name = EXCLUDED.display_name,"
                     "       salt = EXCLUDED.salt,"
                     "       hash = EXCLUDED.hash,"
                     "       iterations = EXCLUDED.iterations;";

    return command (sql, { canonicalise (account.username),
                           account.displayName.isNotEmpty() ? account.displayName : account.username,
                           account.salt,
                           account.hash,
                           juce::String (account.iterations) });
   #endif
}

bool ProgressDatabase::removeAccount (const juce::String& username)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (username);
    error = "built without libpq";
    return false;
   #else
    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return false;

    // The cascade takes the progress with the account.
    return command ("DELETE FROM " + schema + ".student WHERE username = $1;",
                    { canonicalise (username) });
   #endif
}

int ProgressDatabase::loadHighestPassed (const juce::String& username)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (username);
    return 0;
   #else
    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return 0;

    std::vector<std::vector<juce::String>> rows;
    const auto sql = "SELECT v.highest_passed_module"
                     "  FROM " + schema + ".v_student_progress v"
                     "  JOIN " + schema + ".student s ON s.id = v.student_id"
                     " WHERE s.username = $1;";

    if (! query (sql, { canonicalise (username) }, rows) || rows.empty() || rows[0].empty())
        return 0;

    return rows[0][0].getIntValue();
   #endif
}

bool ProgressDatabase::recordModuleAttempt (const juce::String& username, int module, bool passed,
                                            const juce::String& source)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (username, module, passed, source);
    error = "built without libpq";
    return false;
   #else
    juce::int64 id = 0;

    if (! ensureStudent (username, id))
        return false;

    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return false;

    const auto sql = "INSERT INTO " + schema + ".module_attempt"
                     " (student_id, module_id, passed, source)"
                     " VALUES ($1, $2, $3, $4);";

    return command (sql, { juce::String (id),
                           juce::String (module),
                           passed ? juce::String ("true") : juce::String ("false"),
                           source });
   #endif
}

std::vector<std::pair<juce::String, int>> ProgressDatabase::loadExerciseResults (const juce::String& username)
{
    std::vector<std::pair<juce::String, int>> results;

   #ifdef CURSOMUSICA_HAS_POSTGRES
    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return results;

    std::vector<std::vector<juce::String>> rows;
    const auto sql = "SELECT e.exercise_id, e.accuracy"
                     "  FROM " + schema + ".exercise_progress e"
                     "  JOIN " + schema + ".student s ON s.id = e.student_id"
                     " WHERE s.username = $1;";

    if (! query (sql, { canonicalise (username) }, rows))
        return results;

    for (const auto& row : rows)
        if (row.size() >= 2)
            results.emplace_back (row[0], row[1].getIntValue());
   #endif

    return results;
}

bool ProgressDatabase::saveExerciseResult (const juce::String& username, const juce::String& exerciseId,
                                           int accuracyPercent)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (username, exerciseId, accuracyPercent);
    error = "built without libpq";
    return false;
   #else
    if (exerciseId.isEmpty())
        return true;

    juce::int64 id = 0;

    if (! ensureStudent (username, id))
        return false;

    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return false;

    const auto sql = "INSERT INTO " + schema + ".exercise_progress"
                     " (student_id, exercise_id, accuracy, updated_at)"
                     " VALUES ($1, $2, $3, now())"
                     " ON CONFLICT (student_id, exercise_id) DO UPDATE"
                     "   SET accuracy = EXCLUDED.accuracy, updated_at = now();";

    return command (sql, { juce::String (id),
                           exerciseId,
                           juce::String (juce::jlimit (0, 100, accuracyPercent)) });
   #endif
}

bool ProgressDatabase::clearProgress (const juce::String& username)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (username);
    error = "built without libpq";
    return false;
   #else
    juce::int64 id = 0;

    if (! ensureStudent (username, id))
        return false;

    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return false;

    // Progress only: the account (and its password) stays.
    return command ("DELETE FROM " + schema + ".module_attempt WHERE student_id = $1;",
                    { juce::String (id) })
           && command ("DELETE FROM " + schema + ".exercise_progress WHERE student_id = $1;",
                       { juce::String (id) });
   #endif
}

std::vector<std::pair<juce::String, juce::String>> ProgressDatabase::loadSettings()
{
    std::vector<std::pair<juce::String, juce::String>> settings;

   #ifdef CURSOMUSICA_HAS_POSTGRES
    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return settings;

    std::vector<std::vector<juce::String>> rows;

    if (! query ("SELECT key, value FROM " + schema + ".app_setting;", {}, rows))
        return settings;

    for (const auto& row : rows)
        if (row.size() >= 2)
            settings.emplace_back (row[0], row[1]);
   #endif

    return settings;
}

juce::String ProgressDatabase::loadSetting (const juce::String& key)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (key);
    return {};
   #else
    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return {};

    std::vector<std::vector<juce::String>> rows;

    if (! query ("SELECT value FROM " + schema + ".app_setting WHERE key = $1;", { key }, rows)
        || rows.empty() || rows[0].empty())
        return {};

    return rows[0][0];
   #endif
}

bool ProgressDatabase::saveSetting (const juce::String& key, const juce::String& value)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (key, value);
    error = "built without libpq";
    return false;
   #else
    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return false;

    const auto sql = "INSERT INTO " + schema + ".app_setting (key, value, updated_at)"
                     " VALUES ($1, $2, now())"
                     " ON CONFLICT (key) DO UPDATE SET value = EXCLUDED.value, updated_at = now();";

    return command (sql, { key, value });
   #endif
}

bool ProgressDatabase::saveSnapshot (const juce::MemoryBlock& payload, const juce::String& source)
{
   #ifndef CURSOMUSICA_HAS_POSTGRES
    juce::ignoreUnused (payload, source);
    error = "built without libpq";
    return false;
   #else
    if (connection == nullptr)
    {
        error = "not connected";
        return false;
    }

    const auto schema = schemaIdent();

    if (schema.isEmpty())
        return false;

    const juce::String sql = "INSERT INTO " + schema + ".settings_snapshot (source, payload)"
                             " VALUES ($1, $2);";

    const char* values[] = { source.toRawUTF8(),
                             static_cast<const char*> (payload.getData()) };
    const int lengths[] = { 0, (int) payload.getSize() };
    const int formats[] = { 0, 1 }; // text, binary

    PGresult* result = PQexecParams (static_cast<PGconn*> (connection), sql.toRawUTF8(),
                                     2, nullptr, values, lengths, formats, 0);

    const auto status = PQresultStatus (result);
    const bool ok = status == PGRES_COMMAND_OK;

    if (! ok)
        error = PQresultErrorMessage (result);

    PQclear (result);
    return ok;
   #endif
}

juce::MemoryBlock ProgressDatabase::loadLatestSnapshot()
{
    juce::MemoryBlock payload;

   #ifdef CURSOMUSICA_HAS_POSTGRES
    const auto schema = schemaIdent();

    if (schema.isEmpty() || connection == nullptr)
        return payload;

    const juce::String sql = "SELECT payload FROM " + schema + ".settings_snapshot"
                             " ORDER BY id DESC LIMIT 1;";

    PGresult* result = PQexec (static_cast<PGconn*> (connection), sql.toRawUTF8());
    const auto status = PQresultStatus (result);

    if (status != PGRES_TUPLES_OK || PQntuples (result) < 1 || PQgetisnull (result, 0, 0))
    {
        if (status != PGRES_TUPLES_OK)
            error = PQresultErrorMessage (result);

        PQclear (result);
        return payload;
    }

    size_t size = 0;
    unsigned char* raw = PQunescapeBytea (
        reinterpret_cast<const unsigned char*> (PQgetvalue (result, 0, 0)), &size);

    if (raw != nullptr)
    {
        payload.setSize (size);

        if (size > 0)
            std::memcpy (payload.getData(), raw, size);

        PQfreemem (raw);
    }

    PQclear (result);
   #endif

    return payload;
}

} // namespace cursomusica::data
