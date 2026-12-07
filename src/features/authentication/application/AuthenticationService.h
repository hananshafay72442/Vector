#pragma once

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
    AuthenticationService(IUserRepository& userRepository, const IPasswordHasher& passwordHasher);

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

private:
    IUserRepository& m_userRepository;
    const IPasswordHasher& m_passwordHasher;
};
}