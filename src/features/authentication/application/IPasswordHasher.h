#pragma once

#include <QString>
#include <optional>

namespace satellite::authentication
{

class IPasswordHasher
{
public:
    virtual ~IPasswordHasher() = default;

    virtual std::optional<QString> hashPassword(
        const QString& password
    ) const = 0;

    virtual bool verifyPassword(
        const QString& password,
        const QString& passwordHash
    ) const = 0;
};

}