#pragma once

#include "../../application/IPasswordHasher.h"

namespace satellite::authentication
{

class Argon2idPasswordHasher final : public IPasswordHasher
{
public:
    Argon2idPasswordHasher();

    std::optional<QString> hashPassword(
        const QString& password
    ) const override;

    bool verifyPassword(
        const QString& password,
        const QString& passwordHash
    ) const override;
};

}