#include "Data/Storage.h"

#include "Data/AppSettings.h"
#include "Data/LocalDataStore.h"
#include "Data/PostgresDataStore.h"

namespace cursomusica::data
{

Storage::Storage()
    : bootstrap (std::make_unique<Bootstrap>())
{
    build();
}

Storage::~Storage()
{
    if (store != nullptr)
    {
        store->flush();
        store->close();
    }
}

void Storage::build()
{
    openError.clear();

    if (bootstrap->usesPostgres() && ProgressDatabase::isCompiledIn())
    {
        auto remote = std::make_unique<PostgresDataStore> (bootstrap->getDatabaseConfig());
        openError = remote->open();

        if (openError.isNotEmpty())
        {
            // No silent fallback: mixing a central database with a local file
            // would split the student's data in two (ADR 0010).
            store = std::move (remote);
            return;
        }

        store = std::move (remote);
        return;
    }

    store = std::make_unique<LocalDataStore> (AppSettings::get());
    openError = store->open();
}

juce::String Storage::describe() const
{
    return store != nullptr ? store->describe() : juce::String ("indisponível");
}

bool Storage::reopen()
{
    if (store != nullptr)
    {
        store->flush();
        store->close();
    }

    store.reset();
    build();
    return isOpen();
}

} // namespace cursomusica::data
