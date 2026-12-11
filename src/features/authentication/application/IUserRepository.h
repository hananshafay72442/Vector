#pragma once

#include <optional>
#include <QString>

#include "../domain/User.h"

namespace satellite::authentication
{
class IUserRepository
{
public:
    virtual ~IUserRepository() = default;

    virtual std::optional<User> findByEmail(const QString& email) const = 0;
    virtual std::optional<User> findById(const QUuid &id) const = 0;

    virtual bool add(const User& user) = 0;
};
}