#include "MainComponent.h"

#include "UI/Design/Theme.h"

namespace cursomusica
{

namespace th = cursomusica::theme;

MainComponent::MainComponent()
{
    juce::LookAndFeel::setDefaultLookAndFeel (&lookAndFeel);

    audioEngine.initialise();

    if (storage.isOpen())
        pluginHost.loadKnownPlugins();

    titleLabel.setText ("Curso Musica Studio", juce::dontSendNotification);
    titleLabel.setFont (th::type::makeFont (th::type::title, true));
    titleLabel.setColour (juce::Label::textColourId, th::colour::textPrimary);
    addAndMakeVisible (titleLabel);

    subtitleLabel.setText (juce::String::fromUTF8 ("Estudo de guitarra com análise de áudio em tempo real"), juce::dontSendNotification);
    subtitleLabel.setFont (th::type::makeFont (th::type::body));
    subtitleLabel.setColour (juce::Label::textColourId, th::colour::textSecondary);
    addAndMakeVisible (subtitleLabel);

    settingsButton.onClick = [this] { showSettings(); };
    addAndMakeVisible (settingsButton);

    tunerButton.onClick = [this] { showTuner(); };
    addAndMakeVisible (tunerButton);

    modulesButton.onClick = [this] { showModules(); };
    addAndMakeVisible (modulesButton);

    logoutButton.onClick = [this] { signOut(); };
    addAndMakeVisible (logoutButton);

    userLabel.setFont (th::type::makeFont (th::type::caption, true));
    userLabel.setColour (juce::Label::textColourId, th::colour::accentAlt);
    userLabel.setJustificationType (juce::Justification::centredRight);
    addAndMakeVisible (userLabel);

    addAndMakeVisible (tunerDisplay);
    addAndMakeVisible (devicePanel);
    addAndMakeVisible (transportPanel);

    tunerDisplay.setReferenceHz (tuningSettings.getReferenceHz());

    referenceLabel.setText (juce::String::fromUTF8 ("Nenhum material carregado"), juce::dontSendNotification);
    referenceLabel.setFont (th::type::makeFont (th::type::body));
    referenceLabel.setColour (juce::Label::textColourId, th::colour::textSecondary);
    referenceLabel.setJustificationType (juce::Justification::centredLeft);
    studyReferencePanel.addAndMakeVisible (referenceLabel);
    addAndMakeVisible (studyReferencePanel);

    setSize (1040, 680);

    storageErrorLabel.setFont (th::type::makeFont (th::type::body));
    storageErrorLabel.setColour (juce::Label::textColourId, th::colour::danger);
    storageErrorLabel.setJustificationType (juce::Justification::centred);
    addChildComponent (storageErrorLabel);

    storageRetryButton.onClick = [this]
    {
        if (storage.reopen())
        {
            hideStorageError();
            pluginHost.loadKnownPlugins();
            showLogin();
        }
        else
        {
            showStorageError();
        }
    };
    addChildComponent (storageRetryButton);

    // Poll the engine so the tuner and meter show real values, not dummies.
    startTimerHz (30);

    if (storage.isOpen())
        showLogin();
    else
        showStorageError();
}

MainComponent::~MainComponent()
{
    stopTimer();
    login.reset();
    modules.reset();
    tuner.reset();
    settings.reset();
    audioEngine.shutdown();
    juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
}

void MainComponent::showStorageError()
{
    storageErrorLabel.setText (
        juce::String::fromUTF8 ("Sem conexao com o banco de dados central.\n")
            + storage.getOpenError()
            + juce::String::fromUTF8 ("\nConfira a conexao em Configuracoes -> Banco de dados."),
        juce::dontSendNotification);

    storageErrorLabel.setVisible (true);
    storageRetryButton.setVisible (true);
    setStudyEnabled (false);
    resized();
}

void MainComponent::hideStorageError()
{
    storageErrorLabel.setVisible (false);
    storageRetryButton.setVisible (false);
}

void MainComponent::showLogin()
{
    currentUser.clear();
    accounts.setCurrentUser ({});

    // Signing out drops every screen bound to the previous account.
    modules.reset();
    tuner.reset();
    settings.reset();

    if (login == nullptr)
    {
        login = std::make_unique<LoginComponent> (accounts);
        login->onAuthenticated = [this] (const juce::String& username) { finishLogin (username); };
        addAndMakeVisible (*login);
    }
    else
    {
        login->setMode (accounts.hasUsers() ? LoginComponent::Mode::login
                                            : LoginComponent::Mode::registerAccount);
    }

    login->setBounds (getLocalBounds());
    login->toFront (true);
    setStudyEnabled (false);
}

void MainComponent::finishLogin (const juce::String& username)
{
    currentUser = username;
    userLabel.setText (juce::String::fromUTF8 ("Aluno: ") + username, juce::dontSendNotification);
    login.reset();
    setStudyEnabled (true);
}

void MainComponent::signOut()
{
    showLogin();
}

void MainComponent::setStudyEnabled (bool shouldBeEnabled)
{
    modulesButton.setEnabled (shouldBeEnabled);
    tunerButton.setEnabled (shouldBeEnabled);
    settingsButton.setEnabled (shouldBeEnabled);
    logoutButton.setVisible (shouldBeEnabled);
    userLabel.setVisible (shouldBeEnabled);
}

void MainComponent::showModules()
{
    if (modules == nullptr)
    {
        modules = std::make_unique<ModuleComponent> (audioEngine, storage.getStore(), currentUser);
        modules->onCloseRequested = [this] { hideModules(); };
        addAndMakeVisible (*modules);
    }

    modules->setBounds (getLocalBounds());
    modules->toFront (true);
}

void MainComponent::hideModules()
{
    modules.reset();
}

void MainComponent::timerCallback()
{
    tunerDisplay.setFrequencyHz (audioEngine.getDetectedFrequencyHz());
}

void MainComponent::showTuner()
{
    if (tuner == nullptr)
    {
        tuner = std::make_unique<TunerComponent> (audioEngine, tuningSettings);
        tuner->onCloseRequested = [this] { hideTuner(); };
        addAndMakeVisible (*tuner);
    }

    tuner->setBounds (getLocalBounds());
    tuner->toFront (true);
}

void MainComponent::hideTuner()
{
    tuner.reset();
    // The pitch may have changed while the tuner was open.
    tunerDisplay.setReferenceHz (tuningSettings.getReferenceHz());
}

void MainComponent::showSettings()
{
    if (settings == nullptr)
    {
        settings = std::make_unique<SettingsComponent> (audioEngine, pluginHost, storage);
        settings->onCloseRequested = [this] { hideSettings(); };
        addAndMakeVisible (*settings);
    }

    settings->setBounds (getLocalBounds());
    settings->toFront (true);
}

void MainComponent::hideSettings()
{
    settings.reset();
}

void MainComponent::paint (juce::Graphics& g)
{
    g.fillAll (th::colour::background);
}

void MainComponent::resized()
{
    // The overlay screens (Módulos, Afinador, Configurações) cover the whole
    // window: they are created on demand, so they must be re-fitted here every
    // time the window is resized or maximised, or they keep the size they had
    // when they were opened.
    if (modules != nullptr)
        modules->setBounds (getLocalBounds());

    if (tuner != nullptr)
        tuner->setBounds (getLocalBounds());

    if (settings != nullptr)
        settings->setBounds (getLocalBounds());

    if (login != nullptr)
        login->setBounds (getLocalBounds());

    if (storageErrorLabel.isVisible())
    {
        auto box = getLocalBounds().reduced (th::spacing::lg * 2).withSizeKeepingCentre (620, 200);
        storageErrorLabel.setBounds (box.removeFromTop (140));
        storageRetryButton.setBounds (box.withSizeKeepingCentre (180, 36));
    }

    auto bounds = getLocalBounds().reduced (th::spacing::lg);

    auto header = bounds.removeFromTop (64);
    settingsButton.setBounds (header.removeFromRight (110).withSizeKeepingCentre (110, 34));
    header.removeFromRight (th::spacing::sm);
    tunerButton.setBounds (header.removeFromRight (110).withSizeKeepingCentre (110, 34));
    header.removeFromRight (th::spacing::sm);
    modulesButton.setBounds (header.removeFromRight (110).withSizeKeepingCentre (110, 34));
    header.removeFromRight (th::spacing::sm);
    logoutButton.setBounds (header.removeFromRight (70).withSizeKeepingCentre (70, 34));
    header.removeFromRight (th::spacing::sm);
    userLabel.setBounds (header.removeFromRight (170).withSizeKeepingCentre (170, 34));
    header.removeFromRight (th::spacing::md);
    auto titleArea = header;
    titleLabel.setBounds (titleArea.removeFromTop (32));
    subtitleLabel.setBounds (titleArea.removeFromTop (22));

    bounds.removeFromTop (th::spacing::md);

    // Tuner dominates; the right column supports it.
    auto rightColumn = bounds.removeFromRight (320);
    bounds.removeFromRight (th::spacing::lg);

    tunerDisplay.setBounds (bounds);

    devicePanel.setBounds (rightColumn.removeFromTop (200));
    rightColumn.removeFromTop (th::spacing::md);
    transportPanel.setBounds (rightColumn.removeFromTop (220));
    rightColumn.removeFromTop (th::spacing::md);
    studyReferencePanel.setBounds (rightColumn);
}

} // namespace cursomusica
