#include "Audio/TuningSettings.h"

namespace cursomusica
{

namespace
{
    constexpr const char* referenceKey = "tuner/referenceHz";
}

TuningSettings::TuningSettings (data::DataStore& storeToUse)
    : store (storeToUse)
{
    load();
}

void TuningSettings::load()
{
    const auto stored = (float) store.getSetting (referenceKey, juce::String (defaultReferenceHz)).getDoubleValue();
    referenceHz.store (juce::jlimit (minReferenceHz, maxReferenceHz, stored));
}

void TuningSettings::setReferenceHz (float newReferenceHz)
{
    const float clamped = juce::jlimit (minReferenceHz, maxReferenceHz, newReferenceHz);

    if (std::abs (clamped - referenceHz.load()) < 0.01f)
        return;

    referenceHz.store (clamped);
    save();
}

void TuningSettings::save() const
{
    store.setSetting (referenceKey, juce::String (referenceHz.load(), 1));
}

} // namespace cursomusica
