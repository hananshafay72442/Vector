#pragma once

#include <QList>
#include <QRandomGenerator>

#include <array>
#include <optional>

#include "../../../core/data_structures/Queue.h"
#include "../../../core/data_structures/Stack.h"
#include "../domain/Launch.h"

namespace satellite::satellites
{
class SatelliteCatalog;
}

namespace satellite::launcher
{
struct LaunchFlight
{
    static constexpr int liftoffAtMs = 3000;
    static constexpr int simulatedFailureAtMs = 5300;
    static constexpr int separationAtMs = 5700;
    static constexpr int deploymentAtMs = 7500;
    static constexpr int finishAtMs = 9000;

    LaunchRequest request;
    bool willFail;
    int elapsedMs = 0;
    bool paused = false;
    std::optional<LaunchOutcome> outcome;
    QString catalogId;

    bool active() const;
    LaunchPhase phase() const;
};

class LaunchService
{
public:
    explicit LaunchService(
        satellites::SatelliteCatalog &catalog,
        QRandomGenerator &random = *QRandomGenerator::global()
    );

    bool schedule(QString name, int orbit, int priority);
    bool prioritize(int id);
    bool cancel(int id);
    bool start();
    bool setPaused(bool paused);
    bool abort();

    // Returns true only when the catalog gains a satellite.
    bool advance(int elapsedMs);

    const std::optional<LaunchFlight> &flight() const;
    QList<LaunchRequest> pending();
    QList<LaunchResult> history();

private:
    std::optional<LaunchRequest> takePending(int id);
    void finish(LaunchOutcome outcome, QString catalogId = {});

    satellites::SatelliteCatalog &m_catalog;
    QRandomGenerator &m_random;
    std::array<Queue<LaunchRequest>, 3> m_pending;
    Stack<LaunchResult> m_history;
    std::optional<LaunchFlight> m_flight;
    int m_nextId = 1;
};
}