#include "AuthViewModel.h"

#include <utility>

namespace satellite::authentication
{

AuthViewModel::AuthViewModel(
    AuthenticationService& authenticationService,
    QObject* parent
)
    : QObject(parent),
      m_authenticationService(authenticationService)
{
}


// Property getters
QString AuthViewModel::errorMessage() const
{
    return m_errorMessage;
}

QString AuthViewModel::currentUserName() const
{
    return m_currentUserName;
}

QString AuthViewModel::currentUserEmail() const
{
    return m_currentUserEmail;
}

bool AuthViewModel::isAuthenticated() const noexcept
{
    return m_authenticated;
}

void AuthViewModel::setErrorMessage(QString message)
{
    if (m_errorMessage == message)
        return;

    m_errorMessage = std::move(message);

    emit errorMessageChanged();
}

// Registration
bool AuthViewModel::registerUser(
    const QString& name,
    const QString& email,
    const QString& password
)
{
    const AuthenticationResult result =
        m_authenticationService.registerUser(
            name,
            email,
            password
        );

    if (!result.succeeded())
    {
        setErrorMessage(messageForStatus(result.status));
        return false;
    }

    setErrorMessage({});

    emit registrationSucceeded();

    return true;
}

// Login

bool AuthViewModel::login(
    const QString& email,
    const QString& password
)
{
    const AuthenticationResult result =
        m_authenticationService.login(email, password);

    if (!result.succeeded() || !result.user)
    {
        setErrorMessage(
            result.succeeded()
                ? QStringLiteral("Authentication could not be completed.")
                : messageForStatus(result.status)
        );

        return false;
    }

    m_currentUserId = result.user->id();
    m_currentUserName = result.user->name();
    m_currentUserEmail = result.user->email();

    const bool wasAuthenticated = m_authenticated;

    m_authenticated = true;

    setErrorMessage({});

    emit currentUserChanged();

    if (!wasAuthenticated)
        emit authenticatedChanged();

    emit authenticationSucceeded();

    return true;
}

void AuthViewModel::logout()
{
    if (!m_authenticated)
        return;

    m_authenticated = false;

    m_currentUserId = QUuid{};
    m_currentUserName.clear();
    m_currentUserEmail.clear();

    setErrorMessage({});

    emit currentUserChanged();
    emit authenticatedChanged();
    emit loggedOut();
}

QString AuthViewModel::messageForStatus(
    AuthenticationStatus status
) const
{
    switch (status)
    {
    case AuthenticationStatus::InvalidName:
        return QStringLiteral("Please enter your name.");

    case AuthenticationStatus::InvalidEmail:
        return QStringLiteral("Please enter a valid email address.");

    case AuthenticationStatus::InvalidPassword:
        return QStringLiteral("Please enter a password.");

    case AuthenticationStatus::EmailAlreadyRegistered:
        return QStringLiteral("This email is already registered.");

    case AuthenticationStatus::InvalidCredentials:
        return QStringLiteral("Invalid email or password.");

    case AuthenticationStatus::PasswordHashingFailed:
        return QStringLiteral("Could not securely process your password.");

    case AuthenticationStatus::StorageError:
        return QStringLiteral("Unable to access account storage.");

    case AuthenticationStatus::Success:
        return {};
    }

    return QStringLiteral("An unexpected error occurred.");
}
}