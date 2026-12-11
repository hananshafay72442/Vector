#pragma once

#include "IRememberedSessionStore.h"
#include "IUserRepository.h"
#include "IPasswordHasher.h"

namespace satellite::authentication
{
enum class AuthenticationStatus
{
    Success,
    InvalidName,
    InvalidEmail,
    InvalidPassword,
    EmailAlreadyRegistered,
    InvalidCredentials,
    PasswordHashingFailed,
    StorageError
};

struct AuthenticationResult
{
    AuthenticationStatus status;
    std::optional<User> user = std::nullopt;

    bool succeeded() const noexcept
    {
        return status == AuthenticationStatus::Success;
    }
};

class AuthenticationService
{
public:
    AuthenticationService(
        IUserRepository &userRepository,
        const IPasswordHasher &passwordHasher,
        IRememberedSessionStore &rememberedSessionStore
    );

    // Authentication Functions
    AuthenticationResult registerUser(
        QString name,
        QString email,
        const QString& password
    );
    AuthenticationResult login(
        const QString& email,
        const QString& password
    ) const;


    bool rememberSession(const QUuid &userId);
    std::optional<User> restoreSession() const;
    bool forgetSession();

private:
    IRememberedSessionStore &m_rememberedSessionStore;
    IUserRepository& m_userRepository;
    const IPasswordHasher& m_passwordHasher;
};
}