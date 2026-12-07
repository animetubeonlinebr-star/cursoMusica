#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "Data/UserAccounts.h"
#include "UI/Design/Panel.h"

namespace cursomusica
{

// The door of the app: sign in with an existing account, or create one with a
// user name, a password and the confirmation.
//
// It covers the whole window while nobody is signed in (REQ-025). No e-mail,
// no personal data: the account only keeps one student's progress apart from
// another's and names the row in the PostgreSQL mirror.
class LoginComponent final : public juce::Component
{
public:
    enum class Mode { login, registerAccount };

    explicit LoginComponent (data::UserAccounts& accounts);

    void paint (juce::Graphics& g) override;
    void resized() override;

    // First run: no account yet, so the screen opens on "Criar conta".
    void setMode (Mode newMode);
    Mode getMode() const noexcept { return mode; }

    std::function<void (const juce::String& username)> onAuthenticated;

private:
    void submit();
    void showMessage (const juce::String& message, bool isError);
    void refreshTexts();

    data::UserAccounts& accounts;
    Mode mode = Mode::login;

    juce::Label titleLabel;
    juce::Label subtitleLabel;

    Panel formPanel { "Entrar" };
    juce::Label userLabel;
    juce::TextEditor userEditor;
    juce::Label passwordLabel;
    juce::TextEditor passwordEditor;
    juce::Label confirmLabel;
    juce::TextEditor confirmEditor;
    juce::Label feedbackLabel;

    juce::TextButton submitButton { juce::String::fromUTF8 ("Entrar") };
    juce::TextButton switchModeButton { juce::String::fromUTF8 ("Criar conta") };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (LoginComponent)
};

} // namespace cursomusica
