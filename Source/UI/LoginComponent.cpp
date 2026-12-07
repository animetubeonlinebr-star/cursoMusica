#include "UI/LoginComponent.h"

#include "UI/Design/Theme.h"

namespace cursomusica
{

namespace th = cursomusica::theme;

namespace
{
    constexpr int fieldHeight = 30;
    constexpr int labelHeight = 18;
    constexpr int cardWidth = 460;
}

LoginComponent::LoginComponent (data::UserAccounts& accountsToUse)
    : accounts (accountsToUse)
{
    titleLabel.setText ("Curso Musica Studio", juce::dontSendNotification);
    titleLabel.setFont (th::type::makeFont (th::type::title, true));
    titleLabel.setColour (juce::Label::textColourId, th::colour::textPrimary);
    addAndMakeVisible (titleLabel);

    subtitleLabel.setText (juce::String::fromUTF8 ("Entre para continuar seus estudos"),
                           juce::dontSendNotification);
    subtitleLabel.setFont (th::type::makeFont (th::type::body));
    subtitleLabel.setColour (juce::Label::textColourId, th::colour::textSecondary);
    addAndMakeVisible (subtitleLabel);

    const auto setupLabel = [this] (juce::Label& label, const char* text)
    {
        label.setText (juce::String::fromUTF8 (text), juce::dontSendNotification);
        label.setFont (th::type::makeFont (th::type::caption, true));
        label.setColour (juce::Label::textColourId, th::colour::textSecondary);
        formPanel.addAndMakeVisible (label);
    };

    setupLabel (userLabel, "Usuário");
    setupLabel (passwordLabel, "Senha");
    setupLabel (confirmLabel, "Confirmar senha");

    const auto setupEditor = [this] (juce::TextEditor& editor, const char* hint, bool password)
    {
        editor.setFont (th::type::makeFont (th::type::body));
        editor.setTextToShowWhenEmpty (juce::String::fromUTF8 (hint), th::colour::textDisabled);
        editor.setColour (juce::TextEditor::backgroundColourId, th::colour::surfaceRaised);
        editor.setColour (juce::TextEditor::outlineColourId, th::colour::border);
        editor.setColour (juce::TextEditor::focusedOutlineColourId, th::colour::accent);
        editor.setColour (juce::TextEditor::textColourId, th::colour::textPrimary);
        editor.setColour (juce::TextEditor::highlightColourId, th::colour::accentMuted);
        editor.setIndents (8, 4);

        if (password)
            editor.setPasswordCharacter (0x2022);

        formPanel.addAndMakeVisible (editor);
    };

    setupEditor (userEditor, "seu nome de usuário", false);
    setupEditor (passwordEditor, "sua senha", true);
    setupEditor (confirmEditor, "repita a senha", true);

    feedbackLabel.setFont (th::type::makeFont (th::type::caption, true));
    feedbackLabel.setJustificationType (juce::Justification::centredLeft);
    feedbackLabel.setColour (juce::Label::textColourId, th::colour::danger);
    formPanel.addAndMakeVisible (feedbackLabel);

    submitButton.onClick = [this] { submit(); };
    formPanel.addAndMakeVisible (submitButton);

    switchModeButton.onClick = [this]
    {
        setMode (mode == Mode::login ? Mode::registerAccount : Mode::login);
    };
    formPanel.addAndMakeVisible (switchModeButton);

    userEditor.onReturnKey = [this] { passwordEditor.grabKeyboardFocus(); };
    passwordEditor.onReturnKey = [this]
    {
        if (mode == Mode::registerAccount)
            confirmEditor.grabKeyboardFocus();
        else
            submit();
    };
    confirmEditor.onReturnKey = [this] { submit(); };

    addAndMakeVisible (formPanel);

    setMode (accounts.hasUsers() ? Mode::login : Mode::registerAccount);
}

void LoginComponent::setMode (Mode newMode)
{
    mode = newMode;
    feedbackLabel.setText ({}, juce::dontSendNotification);
    passwordEditor.clear();
    confirmEditor.clear();

    const bool registering = mode == Mode::registerAccount;
    confirmLabel.setVisible (registering);
    confirmEditor.setVisible (registering);

    // The last user is offered when signing in; a new account starts blank.
    if (registering)
        userEditor.clear();
    else if (userEditor.getText().trim().isEmpty())
        userEditor.setText (accounts.getLastUsername(), juce::dontSendNotification);

    refreshTexts();
    resized();

    userEditor.grabKeyboardFocus();
    userEditor.selectAll();
}

void LoginComponent::refreshTexts()
{
    const bool registering = mode == Mode::registerAccount;

    subtitleLabel.setText (juce::String::fromUTF8 (registering
                                                      ? "Crie sua conta: só o nome de usuário e a senha."
                                                      : "Entre com seu usuário e senha."),
                           juce::dontSendNotification);

    formPanel.setTitle (juce::String::fromUTF8 (registering ? "Criar conta" : "Entrar"));
    submitButton.setButtonText (juce::String::fromUTF8 (registering ? "Criar conta" : "Entrar"));
    switchModeButton.setButtonText (juce::String::fromUTF8 (registering
                                                               ? "Já tenho conta"
                                                               : "Criar conta"));
}

void LoginComponent::submit()
{
    const auto user = userEditor.getText().trim();
    const auto password = passwordEditor.getText();

    if (mode == Mode::login)
    {
        if (accounts.authenticate (user, password))
        {
            accounts.setCurrentUser (user);

            if (onAuthenticated != nullptr)
                onAuthenticated (accounts.getCurrentUser());

            return;
        }

        showMessage (juce::String::fromUTF8 ("Usuário ou senha incorretos."), true);
        passwordEditor.clear();
        passwordEditor.grabKeyboardFocus();
        return;
    }

    const auto error = accounts.registerUser (user, password, confirmEditor.getText());

    if (error.isNotEmpty())
    {
        showMessage (error, true);
        return;
    }

    if (onAuthenticated != nullptr)
        onAuthenticated (accounts.getCurrentUser());
}

void LoginComponent::showMessage (const juce::String& message, bool isError)
{
    feedbackLabel.setColour (juce::Label::textColourId,
                             isError ? th::colour::danger : th::colour::success);
    feedbackLabel.setText (message, juce::dontSendNotification);
}

void LoginComponent::paint (juce::Graphics& g)
{
    g.fillAll (th::colour::background);
}

void LoginComponent::resized()
{
    auto bounds = getLocalBounds().reduced (th::spacing::lg);

    auto header = bounds.removeFromTop (64);
    titleLabel.setBounds (header.removeFromTop (32));
    subtitleLabel.setBounds (header.removeFromTop (22));

    const bool registering = mode == Mode::registerAccount;
    const int cardHeight = registering ? 372 : 300;

    formPanel.setBounds (juce::Rectangle<int> (cardWidth, cardHeight)
                             .withCentre (bounds.getCentre()));

    auto content = formPanel.getContentBounds().reduced (th::spacing::md);

    const auto placeField = [&content] (juce::Label& label, juce::TextEditor& editor)
    {
        label.setBounds (content.removeFromTop (labelHeight));
        editor.setBounds (content.removeFromTop (fieldHeight));
        content.removeFromTop (th::spacing::sm);
    };

    placeField (userLabel, userEditor);
    placeField (passwordLabel, passwordEditor);

    if (registering)
        placeField (confirmLabel, confirmEditor);

    feedbackLabel.setBounds (content.removeFromTop (32));

    auto buttons = content.removeFromTop (36);
    submitButton.setBounds (buttons.removeFromLeft (150));
    buttons.removeFromLeft (th::spacing::sm);
    switchModeButton.setBounds (buttons.removeFromLeft (150));
}

} // namespace cursomusica
