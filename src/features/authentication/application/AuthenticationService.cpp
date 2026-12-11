#include "AuthenticationService.h"

#include <utility>
#include <exception>

namespace satellite::authentication
{
AuthenticationService::AuthenticationService(
    IUserRepository &userRepository,
    const IPasswordHasher &passwordHasher,
    IRememberedSessionStore &rememberedSessionStore
)
    : m_userRepository(userRepository),
      m_passwordHasher(passwordHasher),
      m_rememberedSessionStore(rememberedSessionStore)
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

bool AuthenticationService::rememberSession(const QUuid &userId)
{
    const RememberedSession session{
        userId,
        QDateTime::currentDateTimeUtc().addDays(30)
    };

    if (m_rememberedSessionStore.save(session))
        return true;

    m_rememberedSessionStore.clear();
    return false;
}

std::optional<User> AuthenticationService::restoreSession() const
{
    try
    {
        const auto session = m_rememberedSessionStore.load();

        if (!session || session->userId.isNull() ||
            !session->expiresAt.isValid() ||
            session->expiresAt <= QDateTime::currentDateTimeUtc())
        {
            return std::nullopt;
        }

        return m_userRepository.findById(session->userId);
    }
    catch (const std::exception &)
    {
        return std::nullopt;
    }
}

bool AuthenticationService::forgetSession()
{
    return m_rememberedSessionStore.clear();
}
}