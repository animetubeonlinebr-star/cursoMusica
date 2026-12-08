#pragma once

#include <memory>

#include "Data/Bootstrap.h"
#include "Data/DataStore.h"

namespace cursomusica::data
{

// Chooses where the app keeps its data, once, and hands the result to everyone
// else (ADR 0010).
//
// PostgreSQL is the central store: the installer writes a bootstrap with a
// server address, and from then on no student data is read from or written to
// a local file. Without a server (developer machine, unit tests) the app falls
// back to the historical settings file.
class Storage
{
public:
    Storage();
    ~Storage();

    DataStore& getStore() noexcept { return *store; }
    Bootstrap& getBootstrap() noexcept { return *bootstrap; }

    bool isOpen() const noexcept { return openError.isEmpty(); }

    // Message to show when the server could not be reached; empty when fine.
    const juce::String& getOpenError() const noexcept { return openError; }

    // Human readable destination ("PostgreSQL host:port/db" or the file name).
    juce::String describe() const;

    // Rebuilds the store after the connection settings changed. Returns true
    // when the new store opened.
    bool reopen();

private:
    void build();

    std::unique_ptr<Bootstrap> bootstrap;
    std::unique_ptr<DataStore> store;
    juce::String openError;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Storage)
};

} // namespace cursomusica::data
