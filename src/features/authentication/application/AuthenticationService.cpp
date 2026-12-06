#include "AuthenticationService.h"

#include <utility>
#include <exception>

namespace satellite::authentication
{

AuthenticationService::AuthenticationService(
    IUserRepository& userRepository,
    const IPasswordHasher& passwordHasher
)
    : m_userRepository(userRepository),
      m_passwordHasher(passwordHasher)
{
}

AuthenticationResult AuthenticationService::registerUser(
    QString name,
    QString email,
    const QString& password
)
{
    name = name.trimmed();
    email = email.trimmed().toLower();

    if (name.isEmpty())
        return {AuthenticationStatus::InvalidName};

    if (email.isEmpty() || !email.contains('@'))
        return {AuthenticationStatus::InvalidEmail};

    if (password.isEmpty())
        return {AuthenticationStatus::InvalidPassword};


    try
    {
        if (m_userRepository.findByEmail(email))
            return {AuthenticationStatus::EmailAlreadyRegistered};

        auto passwordHash = m_passwordHasher.hashPassword(password);

        if (!passwordHash)
            return {AuthenticationStatus::PasswordHashingFailed};

        User user(
            QUuid::createUuid(),
            std::move(name),
            std::move(email),
            std::move(*passwordHash)
        );

        if (!m_userRepository.add(user))
            return {AuthenticationStatus::StorageError};


        return {AuthenticationStatus::Success, std::move(user)};
    }
    catch(const std::exception&)
    {
        return {AuthenticationStatus::StorageError};
    }
}

AuthenticationResult AuthenticationService::login(
    const QString& email,
    const QString& password
) const
{
    const QString normalizedEmail = email.trimmed().toLower();

    if (normalizedEmail.isEmpty() || password.isEmpty())
        return {AuthenticationStatus::InvalidCredentials};

    try
    {
        auto user = m_userRepository.findByEmail(normalizedEmail);

        if (!user)
            return {AuthenticationStatus::InvalidCredentials};

        if (!m_passwordHasher.verifyPassword(
                password,
                user->passwordHash()))
        {
            return {AuthenticationStatus::InvalidCredentials};
        }

        return {AuthenticationStatus::Success, std::move(user)};
    }
    catch (const std::exception&)
    {
        return {AuthenticationStatus::StorageError};
    }
}

}