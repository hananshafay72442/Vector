#pragma once

#include "../../application/IUserRepository.h"

#include <memory>
#include <mutex>

namespace satellite::authentication
{
class JsonUserRepository final : public IUserRepository
{
public:
    explicit JsonUserRepository(QString filepath = {});
    ~JsonUserRepository() override;

    std::optional<User> findByEmail(
        const QString& email
    ) const override;
    std::optional<User> findById(const QUuid &id) const override;

    bool add(const User& user) override;

private:
    struct EmailIndex;

    void refreshEmailIndex() const;

    QString m_filePath;
    mutable std::mutex m_indexMutex;
    mutable std::unique_ptr<EmailIndex> m_emailIndex;
};
}