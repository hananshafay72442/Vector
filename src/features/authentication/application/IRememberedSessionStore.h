#pragma once

#include <QDateTime>
#include <QUuid>
#include <optional>

namespace satellite::authentication
{
struct RememberedSession
{
    QUuid userId;
    QDateTime expiresAt;
};

class IRememberedSessionStore
{
public:
    virtual ~IRememberedSessionStore() = default;

    virtual bool save(const RememberedSession &session) = 0;
    virtual std::optional<RememberedSession> load() const = 0;
    virtual bool clear() = 0;
};
}