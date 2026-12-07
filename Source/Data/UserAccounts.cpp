#include "Data/UserAccounts.h"

#include <juce_cryptography/juce_cryptography.h>

#include <cstring>

namespace cursomusica::data
{

namespace
{
    juce::MemoryBlock sha256 (const void* data, size_t numBytes)
    {
        return juce::SHA256 (data, numBytes).getRawData();
    }

    juce::MemoryBlock hmacSha256 (const juce::MemoryBlock& key, const juce::MemoryBlock& message)
    {
        juce::uint8 keyBlock[64] = {};

        if (key.getSize() > sizeof (keyBlock))
        {
            const auto hashed = sha256 (key.getData(), key.getSize());
            std::memcpy (keyBlock, hashed.getData(), hashed.getSize());
        }
        else if (key.getSize() > 0)
        {
            std::memcpy (keyBlock, key.getData(), key.getSize());
        }

        juce::MemoryBlock inner (sizeof (keyBlock) + message.getSize());
        auto* innerBytes = static_cast<juce::uint8*> (inner.getData());

        for (size_t i = 0; i < sizeof (keyBlock); ++i)
            innerBytes[i] = (juce::uint8) (keyBlock[i] ^ 0x36);

        if (message.getSize() > 0)
            std::memcpy (innerBytes + sizeof (keyBlock), message.getData(), message.getSize());

        const auto innerHash = sha256 (inner.getData(), inner.getSize());

        juce::uint8 outer[sizeof (keyBlock) + 32];

        for (size_t i = 0; i < sizeof (keyBlock); ++i)
            outer[i] = (juce::uint8) (keyBlock[i] ^ 0x5c);

        std::memcpy (outer + sizeof (keyBlock), innerHash.getData(), innerHash.getSize());
        return sha256 (outer, sizeof (outer));
    }

    // One 32-byte block of PBKDF2-HMAC-SHA256: enough for a 256-bit digest, so
    // the counter never goes past 1 and the loop is just the iteration chain.
    juce::MemoryBlock pbkdf2 (const juce::String& password, const juce::String& salt, int iterations)
    {
        const auto* passwordText = password.toRawUTF8();
        const juce::MemoryBlock key (passwordText, std::strlen (passwordText));

        juce::MemoryBlock saltAndCounter (salt.toRawUTF8(), salt.getNumBytesAsUTF8());
        const juce::uint8 counter[4] { 0, 0, 0, 1 };
        saltAndCounter.append (counter, sizeof (counter));

        auto block = hmacSha256 (key, saltAndCounter);
        juce::uint8 result[32];
        std::memcpy (result, block.getData(), sizeof (result));

        for (int i = 1; i < iterations; ++i)
        {
            block = hmacSha256 (key, block);
            const auto* bytes = static_cast<const juce::uint8*> (block.getData());

            for (size_t b = 0; b < sizeof (result); ++b)
                result[b] = (juce::uint8) (result[b] ^ bytes[b]);
        }

        return juce::MemoryBlock (result, sizeof (result));
    }
}

UserAccounts::UserAccounts (juce::PropertiesFile& storage)
    : properties (storage)
{
}

juce::String UserAccounts::validateUsername (const juce::String& username)
{
    const auto trimmed = username.trim();

    if (trimmed.isEmpty())
        return juce::String::fromUTF8 ("Informe um nome de usuário.");

    if (trimmed.length() < 3 || trimmed.length() > 24)
        return juce::String::fromUTF8 ("O nome de usuário precisa ter de 3 a 24 caracteres.");

    for (int i = 0; i < trimmed.length(); ++i)
    {
        const auto character = trimmed[i];

        if (! (juce::CharacterFunctions::isLetterOrDigit (character)
               || character == '.' || character == '_' || character == '-'))
            return juce::String::fromUTF8 ("Use apenas letras sem acento, números, ponto, hífen ou sublinhado.");
    }

    return {};
}

juce::String UserAccounts::validatePassword (const juce::String& password)
{
    if (password.isEmpty())
        return juce::String::fromUTF8 ("Informe uma senha.");

    if (password.length() < 6)
        return juce::String::fromUTF8 ("A senha precisa ter pelo menos 6 caracteres.");

    if (password.length() > 64)
        return juce::String::fromUTF8 ("A senha pode ter no máximo 64 caracteres.");

    return {};
}

juce::String UserAccounts::registerUser (const juce::String& username,
                                         const juce::String& password,
                                         const juce::String& confirmation)
{
    if (const auto error = validateUsername (username); error.isNotEmpty())
        return error;

    if (const auto error = validatePassword (password); error.isNotEmpty())
        return error;

    if (password != confirmation)
        return juce::String::fromUTF8 ("As senhas não conferem.");

    const auto name = canonical (username);

    if (properties.containsKey (keyFor (name, "hash")))
        return juce::String::fromUTF8 ("Já existe uma conta com esse nome de usuário.");

    const auto salt = makeSalt();
    const auto display = username.trim();

    properties.setValue (keyFor (name, "salt"), salt);
    properties.setValue (keyFor (name, "iterations"), iterations);
    properties.setValue (keyFor (name, "hash"), hashPassword (password, salt, iterations));
    properties.setValue (keyFor (name, "display"), display);
    properties.setValue ("auth/lastUser", display);
    properties.saveIfNeeded();

    setCurrentUser (display);
    return {};
}

bool UserAccounts::authenticate (const juce::String& username, const juce::String& password) const
{
    const auto name = canonical (username);
    const auto salt = properties.getValue (keyFor (name, "salt"));
    const auto storedHash = properties.getValue (keyFor (name, "hash"));

    if (salt.isEmpty() || storedHash.isEmpty())
        return false;

    const auto storedIterations = (int) properties.getIntValue (keyFor (name, "iterations"),
                                                                defaultIterations);
    return equalsConstantTime (hashPassword (password, salt, storedIterations), storedHash);
}

bool UserAccounts::hasUsers() const
{
    const auto& all = properties.getAllProperties();

    for (const auto& key : all.getAllKeys())
        if (key.startsWith ("auth/users/") && key.endsWith ("/hash"))
            return true;

    return false;
}

juce::String UserAccounts::getLastUsername() const
{
    return properties.getValue ("auth/lastUser");
}

void UserAccounts::setCurrentUser (const juce::String& username)
{
    if (username.trim().isEmpty())
        properties.removeValue ("auth/currentUser");
    else
        properties.setValue ("auth/currentUser", canonical (username));

    properties.saveIfNeeded();
}

juce::String UserAccounts::getCurrentUser() const
{
    return properties.getValue ("auth/currentUser");
}

void UserAccounts::clearAll()
{
    const auto& all = properties.getAllProperties();
    juce::StringArray keys;

    for (const auto& key : all.getAllKeys())
        if (key.startsWith ("auth/"))
            keys.add (key);

    for (const auto& key : keys)
        properties.removeValue (key);

    properties.saveIfNeeded();
}

juce::String UserAccounts::canonical (const juce::String& username)
{
    return username.trim().toLowerCase();
}

juce::String UserAccounts::makeSalt()
{
    juce::uint8 bytes[16] = {};
    juce::Random::getSystemRandom().fillBitsRandomly (bytes, sizeof (bytes));
    return juce::Base64::toBase64 (bytes, sizeof (bytes));
}

juce::String UserAccounts::hashPassword (const juce::String& password,
                                         const juce::String& salt,
                                         int iterations)
{
    const auto digest = pbkdf2 (password, salt, juce::jmax (1, iterations));
    return juce::Base64::toBase64 (digest.getData(), digest.getSize());
}

bool UserAccounts::equalsConstantTime (const juce::String& a, const juce::String& b)
{
    const auto length = juce::jmax (a.length(), b.length());
    int difference = a.length() ^ b.length();

    for (int i = 0; i < length; ++i)
        difference |= (i < a.length() ? (int) a[i] : 0) ^ (i < b.length() ? (int) b[i] : 0);

    return difference == 0;
}

juce::String UserAccounts::keyFor (const juce::String& canonicalName, const char* field) const
{
    return "auth/users/" + canonicalName + "/" + field;
}

} // namespace cursomusica::data
