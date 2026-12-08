#include "Data/PostgresDataStore.h"

#include <functional>

namespace cursomusica::data
{

// One background thread owns the connection for writes. The queue is drained in
// order, so a gate result is never overtaken by a later wipe.
class PostgresDataStore::Writer final : private juce::Thread
{
public:
    Writer (PostgresDataStore& storeToUse, ProgressDatabase& db)
        : juce::Thread ("cursomusica-postgres-writer"), owner (storeToUse), database (db)
    {
        startThread (juce::Thread::Priority::normal);
    }

    ~Writer() override
    {
        stop();
    }

    void enqueue (std::function<void (ProgressDatabase&)> job)
    {
        {
            const juce::ScopedLock sl (queueLock);

            // Counted before the push, so the counter never dips while a job is
            // being executed and flush() cannot return early.
            pending.fetch_add (1);
            jobs.push_back (std::move (job));
        }

        wake.signal();
    }

    void flush()
    {
        const auto deadline = juce::Time::getMillisecondCounterHiRes() + 5000.0;

        while (pending.load() > 0)
        {
            wake.signal();
            juce::Thread::sleep (2);

            if (juce::Time::getMillisecondCounterHiRes() > deadline)
                break;
        }
    }

    void stop()
    {
        if (isThreadRunning())
        {
            flush();
            signalThreadShouldExit();
            wake.signal();
            stopThread (3000);
        }
    }

private:
    bool hasPending()
    {
        const juce::ScopedLock sl (queueLock);
        return ! jobs.empty();
    }

    void run() override
    {
        while (! threadShouldExit())
        {
            std::function<void (ProgressDatabase&)> job;

            {
                const juce::ScopedLock sl (queueLock);

                if (jobs.empty())
                {
                    job = {};
                }
                else
                {
                    job = std::move (jobs.front());
                    jobs.erase (jobs.begin());
                }
            }

            if (job)
            {
                job (database);
                pending.fetch_sub (1);

                if (database.lastError().isNotEmpty())
                    owner.noteError (database.lastError());
            }
            else
            {
                wake.wait (100);
            }
        }
    }

    PostgresDataStore& owner;
    ProgressDatabase& database;
    juce::CriticalSection queueLock;
    std::vector<std::function<void (ProgressDatabase&)>> jobs;
    std::atomic<int> pending { 0 };
    juce::WaitableEvent wake { false };
};

PostgresDataStore::PostgresDataStore (const PostgresConfig& newConfig)
    : config (newConfig)
{
}

PostgresDataStore::~PostgresDataStore()
{
    close();
}

juce::String PostgresDataStore::open()
{
    if (! ProgressDatabase::isCompiledIn())
        return "Este build nao tem suporte a PostgreSQL (libpq ausente).";

    if (! config.isEnabled())
        return "Nenhum servidor PostgreSQL configurado.";

    if (! database.connect (config))
        return "Nao foi possivel conectar ao PostgreSQL: " + database.lastError();

    if (! database.ensureSchema())
        return "Nao foi possivel preparar o schema: " + database.lastError();

    // A second connection for the message thread. One PGconn cannot be used by
    // two threads at once, and the writer owns the other one.
    if (! reader.connect (config))
        return "Nao foi possivel abrir a conexao de leitura: " + reader.lastError();

    {
        const juce::ScopedLock sl (lock);
        accounts = reader.loadAccounts();

        settings.clear();
        for (auto& entry : reader.loadSettings())
            settings[entry.first] = entry.second;
    }

    writer = std::make_unique<Writer> (*this, database);
    return {};
}

void PostgresDataStore::close()
{
    if (writer != nullptr)
    {
        writer->stop();
        writer.reset();
    }

    reader.disconnect();
    database.disconnect();
}

juce::String PostgresDataStore::describe() const
{
    return config.describe();
}

juce::String PostgresDataStore::getLastError() const
{
    const juce::ScopedLock sl (lock);
    return lastError;
}

void PostgresDataStore::noteError (const juce::String& message)
{
    const juce::ScopedLock sl (lock);
    lastError = message;
}

std::vector<AccountRecord> PostgresDataStore::loadAccounts()
{
    const juce::ScopedLock sl (lock);
    return accounts;
}

bool PostgresDataStore::saveAccount (const AccountRecord& account)
{
    const auto canonical = ProgressDatabase::canonicalUsername (account.username);

    {
        const juce::ScopedLock sl (lock);
        bool replaced = false;

        for (auto& existing : accounts)
        {
            if (existing.username == canonical)
            {
                existing = account;
                existing.username = canonical;
                replaced = true;
                break;
            }
        }

        if (! replaced)
        {
            auto copy = account;
            copy.username = canonical;
            accounts.push_back (copy);
        }
    }

    auto record = account;
    record.username = canonical;

    writer->enqueue ([record] (ProgressDatabase& db) { db.saveAccount (record); });
    return true;
}

bool PostgresDataStore::removeAccount (const juce::String& username)
{
    const auto canonical = ProgressDatabase::canonicalUsername (username);

    {
        const juce::ScopedLock sl (lock);
        accounts.erase (std::remove_if (accounts.begin(), accounts.end(),
                                        [&canonical] (const AccountRecord& a)
                                        { return a.username == canonical; }),
                        accounts.end());
        profiles.erase (canonical);
    }

    writer->enqueue ([canonical] (ProgressDatabase& db) { db.removeAccount (canonical); });
    return true;
}

void PostgresDataStore::loadProfileIfNeeded (const juce::String& profile)
{
    const auto canonical = ProgressDatabase::canonicalUsername (profile);

    {
        const juce::ScopedLock sl (lock);

        if (profiles[canonical].loaded)
            return;
    }

    // One small query per profile, on the first access (right after sign-in),
    // on the reader connection: the writer is busy with the other one.
    ProfileState state;
    state.highestPassed = reader.loadHighestPassed (canonical);

    for (const auto& entry : reader.loadExerciseResults (canonical))
        state.exercises[entry.first] = entry.second;

    state.loaded = true;

    const juce::ScopedLock sl (lock);
    profiles[canonical] = state;
}

int PostgresDataStore::loadHighestPassed (const juce::String& profile)
{
    loadProfileIfNeeded (profile);

    const juce::ScopedLock sl (lock);
    return profiles[ProgressDatabase::canonicalUsername (profile)].highestPassed;
}

void PostgresDataStore::recordGateResult (const juce::String& profile, int module, bool passed)
{
    const auto canonical = ProgressDatabase::canonicalUsername (profile);

    loadProfileIfNeeded (canonical);

    {
        const juce::ScopedLock sl (lock);

        auto& state = profiles[canonical];

        if (passed && module > state.highestPassed)
            state.highestPassed = module;
    }

    writer->enqueue ([canonical, module, passed] (ProgressDatabase& db)
                     { db.recordModuleAttempt (canonical, module, passed); });
}

std::map<juce::String, int> PostgresDataStore::loadExerciseAccuracy (const juce::String& profile)
{
    const auto canonical = ProgressDatabase::canonicalUsername (profile);

    loadProfileIfNeeded (canonical);

    const juce::ScopedLock sl (lock);
    return profiles[canonical].exercises;
}

void PostgresDataStore::recordExerciseResult (const juce::String& profile,
                                              const juce::String& exerciseId,
                                              int accuracyPercent)
{
    if (exerciseId.isEmpty())
        return;

    const auto canonical = ProgressDatabase::canonicalUsername (profile);
    const auto value = juce::jlimit (0, 100, accuracyPercent);

    loadProfileIfNeeded (canonical);

    {
        const juce::ScopedLock sl (lock);
        profiles[canonical].exercises[exerciseId] = value;
    }

    writer->enqueue ([canonical, exerciseId, value] (ProgressDatabase& db)
                     { db.saveExerciseResult (canonical, exerciseId, value); });
}

void PostgresDataStore::clearProgress (const juce::String& profile)
{
    const auto canonical = ProgressDatabase::canonicalUsername (profile);

    {
        const juce::ScopedLock sl (lock);
        profiles[canonical] = ProfileState { true, 0, {} };
    }

    writer->enqueue ([canonical] (ProgressDatabase& db) { db.clearProgress (canonical); });
}

juce::String PostgresDataStore::getSetting (const juce::String& key, const juce::String& fallback)
{
    const juce::ScopedLock sl (lock);
    const auto it = settings.find (key);
    return it != settings.end() ? it->second : fallback;
}

void PostgresDataStore::setSetting (const juce::String& key, const juce::String& value)
{
    {
        const juce::ScopedLock sl (lock);
        settings[key] = value;
    }

    writer->enqueue ([key, value] (ProgressDatabase& db) { db.saveSetting (key, value); });
}

void PostgresDataStore::flush()
{
    if (writer != nullptr)
        writer->flush();
}

} // namespace cursomusica::data
