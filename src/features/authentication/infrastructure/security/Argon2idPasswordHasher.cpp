#include "Argon2idPasswordHasher.h"

#include <sodium.h>
#include <QByteArray>
#include <array>
#include <cstddef>
#include <stdexcept>

namespace satellite::authentication
{
namespace
{
void clearPassword(QByteArray& passwordBytes) noexcept
{
    if (!passwordBytes.isEmpty())
    {
        sodium_memzero(
            passwordBytes.data(),
            static_cast<std::size_t>(passwordBytes.size())
        );
    }
}
}

Argon2idPasswordHasher::Argon2idPasswordHasher()
{
    if (sodium_init() < 0)
    {
        throw std::runtime_error("Could not initialize libsodium.");
    }
}

std::optional<QString> Argon2idPasswordHasher::hashPassword(
    const QString& password
) const
{
    if (password.isEmpty())
        return std::nullopt;

    QByteArray passwordBytes = password.toUtf8();
    
    std::array<char, crypto_pwhash_STRBYTES> hash{};

    const int result = crypto_pwhash_str_alg(
        hash.data(),
        passwordBytes.constData(),
        static_cast<unsigned long long>(passwordBytes.size()),
        crypto_pwhash_OPSLIMIT_INTERACTIVE,
        crypto_pwhash_MEMLIMIT_INTERACTIVE,
        crypto_pwhash_ALG_ARGON2ID13
    );

    clearPassword(passwordBytes);

    if (result != 0)
        return std::nullopt;

    return QString::fromLatin1(hash.data());
}

bool Argon2idPasswordHasher::verifyPassword(
    const QString& password,
    const QString& passwordHash
) const
{
    if (password.isEmpty() || passwordHash.isEmpty())
        return false;

    QByteArray passwordBytes = password.toUtf8();
    QByteArray encodedHash = passwordHash.toLatin1();

    if (QString::fromLatin1(encodedHash.constData(),
                            encodedHash.size()) != passwordHash ||
        encodedHash.contains('\0') ||
        encodedHash.size() >= static_cast<qsizetype>(crypto_pwhash_STRBYTES))
    {
        clearPassword(passwordBytes);
        return false;
    }

    const int result = crypto_pwhash_str_verify(
        encodedHash.constData(),
        passwordBytes.constData(),
        static_cast<unsigned long long>(passwordBytes.size())
    );

    clearPassword(passwordBytes);

    return result == 0;
}

}