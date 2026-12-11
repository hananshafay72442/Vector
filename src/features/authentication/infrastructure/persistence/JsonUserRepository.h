#pragma once

#include "../../application/IUserRepository.h"

namespace satellite::authentication
{
class JsonUserRepository final : public IUserRepository
{
public:
    explicit JsonUserRepository(QString filepath = {});

    std::optional<User> findByEmail(
        const QString& email
    ) const override;
    std::optional<User> findById(const QUuid &id) const override;

    bool add(const User& user) override;

private:
    QString m_filePath;
};
}