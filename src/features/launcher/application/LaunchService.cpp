#include "LaunchService.h"

#include "../../satellites/application/SatelliteCatalog.h"

#include <algorithm>
#include <limits>
#include <utility>

namespace satellite::launcher
{
    namespace
    {
        void moveFrontToBack(Queue<LaunchRequest> &queue)
        {
            queue.enqueue(queue.peek());
            queue.dequeue();
        }
    }

    bool LaunchFlight::active() const
    {
        return !outcome.has_value();
    }

    LaunchPhase LaunchFlight::phase() const
    {
        if (elapsedMs < liftoffAtMs)
            return LaunchPhase::Countdown;
        if (elapsedMs < separationAtMs)
            return LaunchPhase::Ascent;
        if (elapsedMs < deploymentAtMs)
            return LaunchPhase::Separation;
        return LaunchPhase::Deployment;
    }

    LaunchService::LaunchService(satellites::SatelliteCatalog &catalog, QRandomGenerator &random)
        : m_catalog(catalog), m_random(random)
    {
    }

    bool LaunchService::schedule(QString name, int orbit, int priority)
    {
        name = name.trimmed();
        if (name.isEmpty() || name.size() > 80 ||
            orbit < static_cast<int>(satellites::OrbitType::LEO) ||
            orbit > static_cast<int>(satellites::OrbitType::GEO) ||
            priority < 0 || static_cast<size_t>(priority) >= m_pending.size() ||
            m_nextId == std::numeric_limits<int>::max())
        {
            return false;
        }

        m_pending[priority].enqueue({m_nextId, std::move(name), static_cast<satellites::OrbitType>(orbit),
                                     static_cast<LaunchPriority>(priority)});
        ++m_nextId;
        return true;
    }

    std::optional<LaunchRequest> LaunchService::takePending(int id)
    {
        for (auto &queue : m_pending)
        {
            std::optional<LaunchRequest> found;
            const int count = queue.getSize();
            for (int i = 0; i < count; ++i)
            {
                if (queue.peek().id == id)
                {
                    found = queue.peek();
                    queue.dequeue();
                }
                else
                {
                    moveFrontToBack(queue);
                }
            }

            if (found)
                return found;
        }
        return std::nullopt;
    }

    bool LaunchService::prioritize(int id)
    {
        auto request = takePending(id);
        if (!request)
            return false;

        request->priority = LaunchPriority::Urgent;
        auto &urgent = m_pending.back();
        const int count = urgent.getSize();
        urgent.enqueue(std::move(*request));

        // Move the older entries behind the promoted launch.
        for (int i = 0; i < count; ++i)
            moveFrontToBack(urgent);
        return true;
    }

    bool LaunchService::cancel(int id)
    {
        auto request = takePending(id);
        if (!request)
            return false;

        m_history.push({std::move(*request), LaunchOutcome::Canceled, {}});
        return true;
    }

    bool LaunchService::start()
    {
        if (m_flight && m_flight->active())
            return false;

        for (auto queue = m_pending.rbegin(); queue != m_pending.rend(); ++queue)
        {
            if (queue->isEmpty())
                continue;

            m_flight = LaunchFlight{queue->peek(), m_random.bounded(10) == 5, 0, false, {}, {}};
            queue->dequeue();
            return true;
        }
        return false;
    }

    bool LaunchService::setPaused(bool paused)
    {
        if (!m_flight || !m_flight->active() || m_flight->paused == paused)
            return false;

        m_flight->paused = paused;
        return true;
    }

    bool LaunchService::abort()
    {
        if (!m_flight || !m_flight->active())
            return false;

        finish(LaunchOutcome::Aborted);
        return true;
    }

    bool LaunchService::advance(int elapsedMs)
    {
        if (!m_flight || !m_flight->active() || m_flight->paused || elapsedMs <= 0)
            return false;

        const int end = m_flight->willFail ? LaunchFlight::simulatedFailureAtMs : LaunchFlight::finishAtMs;
        m_flight->elapsedMs += std::min(elapsedMs, end - m_flight->elapsedMs);

        if (m_flight->elapsedMs < end)
            return false;

        if (m_flight->willFail)
        {
            finish(LaunchOutcome::FlightFailure);
            return false;
        }

        const QDate today = QDate::currentDate();
        const QString catalogId = m_catalog.addSatellite({{}, m_flight->request.name, today, m_flight->request.orbit, true, today});

        if (catalogId.isEmpty())
        {
            finish(LaunchOutcome::CatalogFailure);
            return false;
        }

        finish(LaunchOutcome::Completed, catalogId);
        return true;
    }

    const std::optional<LaunchFlight> &LaunchService::flight() const
    {
        return m_flight;
    }

    QList<LaunchRequest> LaunchService::pending()
    {
        QList<LaunchRequest> pending;
        for (auto queue = m_pending.rbegin(); queue != m_pending.rend(); ++queue)
        {
            // A full rotation reads the queue without changing its order.
            const int count = queue->getSize();
            for (int i = 0; i < count; ++i)
            {
                pending.append(queue->peek());
                moveFrontToBack(*queue);
            }
        }
        return pending;
    }

    QList<LaunchResult> LaunchService::history()
    {
        QList<LaunchResult> history;
        history.reserve(m_history.getSize());
        while (!m_history.isEmpty())
            history.append(m_history.pop());

        for (auto result = history.crbegin(); result != history.crend(); ++result)
            m_history.push(*result);

        return history;
    }

    void LaunchService::finish(LaunchOutcome outcome, QString catalogId)
    {
        m_history.push({m_flight->request, outcome, catalogId});
        m_flight->outcome = outcome;
        m_flight->catalogId = std::move(catalogId);
        m_flight->paused = false;
    }
}