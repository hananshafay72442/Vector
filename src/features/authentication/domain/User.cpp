#include "User.h"

#include <utility>

namespace satellite::authentication
{

User::User(QUuid id, QString name, QString email, QString passwordHash)
    : m_id(std::move(id)),
      m_name(std::move(name)),
      m_email(std::move(email)),
      m_passwordHash(std::move(passwordHash))
{
}

const QUuid& User::id() const noexcept
{
    return m_id;
}

const QString& User::name() const noexcept
{
    return m_name;
}

const QString& User::email() const noexcept
{
    return m_email;
}

const QString& User::passwordHash() const noexcept
{
    return m_passwordHash;
}

}