#pragma once

#include "../../application/IRememberedSessionStore.h"

namespace satellite::authentication
{
class WindowsRememberedSessionStore final : public IRememberedSessionStore
{
public:
    bool save(const RememberedSession &session) override;
    std::optional<RememberedSession> load() const override;
    bool clear() override;
};
}