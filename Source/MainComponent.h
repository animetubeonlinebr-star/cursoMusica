#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "UI/Design/LookAndFeel.h"
#include "UI/Design/Panel.h"
#include "UI/DevicePanel.h"
#include "UI/SettingsComponent.h"
#include "UI/LoginComponent.h"
#include "UI/ModuleComponent.h"
#include "UI/TunerComponent.h"
#include "UI/TunerDisplay.h"
#include "UI/TransportPanel.h"
#include "Audio/AudioEngine.h"
#include "Audio/PluginHost.h"
#include "Audio/TuningSettings.h"
#include "Data/Storage.h"
#include "Data/UserAccounts.h"

namespace cursomusica
{

class MainComponent final : public juce::Component,
                            private juce::Timer
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    void timerCallback() override;
    void showSettings();
    void hideSettings();
    void showTuner();
    void hideTuner();
    void showModules();
    void hideModules();

    // The login gate (REQ-025): the study screens only exist for a signed-in
    // student, because the progress record belongs to the account.
    void showLogin();
    void finishLogin (const juce::String& username);
    void signOut();
    void setStudyEnabled (bool shouldBeEnabled);

    CursoLookAndFeel lookAndFeel;

    // Chosen once, before anything that persists is constructed (ADR 0010).
    data::Storage storage;
    AudioEngine audioEngine { storage.getStore() };
    PluginHost pluginHost { storage.getStore() };
    TuningSettings tuningSettings { storage.getStore() };
    data::UserAccounts accounts { storage.getStore(), storage.getBootstrap() };
    juce::String currentUser;

    juce::Label storageErrorLabel;
    juce::TextButton storageRetryButton { juce::String::fromUTF8 ("Tentar novamente") };
    void showStorageError();
    void hideStorageError();

    juce::Label titleLabel;
    juce::Label subtitleLabel;
    juce::TextButton modulesButton { juce::String::fromUTF8 ("Módulos") };
    juce::TextButton tunerButton { juce::String::fromUTF8 ("Afinador") };
    juce::TextButton settingsButton { juce::String::fromUTF8 ("Configurações") };
    juce::TextButton logoutButton { juce::String::fromUTF8 ("Sair") };
    juce::Label userLabel;

    TunerDisplay tunerDisplay;
    DevicePanel devicePanel;
    TransportPanel transportPanel;
    Panel studyReferencePanel { juce::String::fromUTF8 ("Material de estudo") };
    juce::Label referenceLabel;

    std::unique_ptr<LoginComponent> login;
    std::unique_ptr<SettingsComponent> settings;
    std::unique_ptr<TunerComponent> tuner;
    std::unique_ptr<ModuleComponent> modules;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};

} // namespace cursomusica
