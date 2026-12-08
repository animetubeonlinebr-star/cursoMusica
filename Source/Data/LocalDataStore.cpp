#include "Data/LocalDataStore.h"

namespace cursomusica::data
{

namespace
{
    constexpr const char* accountPrefix = "auth/users/";
    constexpr const char* highestPassedKey = "course/highestPassedModule";
    constexpr const char* exercisePrefix = "exercise/";
}

LocalDataStore::LocalDataStore (juce::PropertiesFile& storage)
    : properties (storage)
{
}

juce::String LocalDataStore::open()
{
    return {};
}

void LocalDataStore::close()
{
    properties.saveIfNeeded();
}

juce::String LocalDataStore::describe() const
{
    return "Arquivo local (" + properties.getFile().getFileName() + ")";
}

std::vector<AccountRecord> LocalDataStore::loadAccounts()
{
    std::vector<AccountRecord> accounts;
    const auto& all = properties.getAllProperties();

    for (const auto& key : all.getAllKeys())
    {
        if (! key.startsWith (accountPrefix) || ! key.endsWith ("/salt"))
            continue;

        const auto username = key.fromFirstOccurrenceOf (accountPrefix, false, false)
                                 .upToFirstOccurrenceOf ("/", false, false);

        if (username.isEmpty())
            continue;

        const auto field = [this, &username] (const char* name)
        {
            return properties.getValue (accountPrefix + username + "/" + name);
        };

        AccountRecord account;
        account.username = username;
        account.displayName = field ("display");
        account.salt = field ("salt");
        account.hash = field ("hash");
        account.iterations = field ("iterations").getIntValue();
        accounts.push_back (account);
    }

    return accounts;
}

bool LocalDataStore::saveAccount (const AccountRecord& account)
{
    const auto base = juce::String (accountPrefix) + account.username + "/";

    properties.setValue (base + "salt", account.salt);
    properties.setValue (base + "iterations", juce::String (account.iterations));
    properties.setValue (base + "hash", account.hash);
    properties.setValue (base + "display", account.displayName);
    properties.saveIfNeeded();

    return true;
}

bool LocalDataStore::removeAccount (const juce::String& username)
{
    const auto base = juce::String (accountPrefix) + username + "/";

    for (const auto* field : { "salt", "iterations", "hash", "display" })
        properties.removeValue (base + field);

    properties.saveIfNeeded();
    return true;
}

juce::String LocalDataStore::progressPrefix (const juce::String& profile) const
{
    return profile.isEmpty() ? juce::String() : "user/" + profile + "/";
}

int LocalDataStore::loadHighestPassed (const juce::String& profile)
{
    return (int) properties.getIntValue (progressPrefix (profile) + highestPassedKey, 0);
}

void LocalDataStore::recordGateResult (const juce::String& profile, int module, bool passed)
{
    if (passed && module > loadHighestPassed (profile))
    {
        properties.setValue (progressPrefix (profile) + highestPassedKey, module);
        properties.saveIfNeeded();
    }
}

std::map<juce::String, int> LocalDataStore::loadExerciseAccuracy (const juce::String& profile)
{
    std::map<juce::String, int> result;
    const auto prefix = progressPrefix (profile) + exercisePrefix;
    const auto& all = properties.getAllProperties();

    for (const auto& key : all.getAllKeys())
        if (key.startsWith (prefix))
            result[key.fromFirstOccurrenceOf (prefix, false, false)]
                = (int) all.getValue (key, {}).getIntValue();

    return result;
}

void LocalDataStore::recordExerciseResult (const juce::String& profile,
                                           const juce::String& exerciseId,
                                           int accuracyPercent)
{
    if (exerciseId.isEmpty())
        return;

    properties.setValue (progressPrefix (profile) + exercisePrefix + exerciseId, accuracyPercent);
    properties.saveIfNeeded();
}

void LocalDataStore::clearProgress (const juce::String& profile)
{
    const auto prefix = progressPrefix (profile);

    properties.removeValue (prefix + highestPassedKey);

    juce::StringArray toRemove;
    const auto& all = properties.getAllProperties();

    for (const auto& key : all.getAllKeys())
        if (key.startsWith (prefix + exercisePrefix))
            toRemove.add (key);

    for (const auto& key : toRemove)
        properties.removeValue (key);

    properties.saveIfNeeded();
}

juce::String LocalDataStore::getSetting (const juce::String& key, const juce::String& fallback)
{
    return properties.getValue (key, fallback);
}

void LocalDataStore::setSetting (const juce::String& key, const juce::String& value)
{
    properties.setValue (key, value);
    properties.saveIfNeeded();
}

void LocalDataStore::flush()
{
    properties.saveIfNeeded();
}

} // namespace cursomusica::data
