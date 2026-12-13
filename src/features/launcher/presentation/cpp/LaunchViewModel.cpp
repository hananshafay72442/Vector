#include "LaunchViewModel.h"

#include <algorithm>

namespace satellite::launcher
{
using satellites::OrbitType;

namespace
{
QString orbitLabel(OrbitType orbit)
{
    switch (orbit)
    {
    case OrbitType::LEO: return QStringLiteral("LEO");
    case OrbitType::MEO: return QStringLiteral("MEO");
    case OrbitType::GEO: return QStringLiteral("GEO");
    }
    return {};
}
}

LaunchViewModel::LaunchViewModel(LaunchService &service, QObject *parent)
    : QObject(parent), m_service(service)
{
    m_timer.setInterval(32);
    m_timer.setTimerType(Qt::PreciseTimer);
    connect(&m_timer, &QTimer::timeout, this, &LaunchViewModel::tick);
}

QVariantMap LaunchViewModel::requestMap(const LaunchRequest &request) const
{
    QString priority;
    switch (request.priority)
    {
    case LaunchPriority::Normal: priority = tr("Normal"); break;
    case LaunchPriority::High: priority = tr("High"); break;
    case LaunchPriority::Urgent: priority = tr("Urgent"); break;
    }

    return {
        {"id", request.id},
        {"name", request.name},
        {"orbit", orbitLabel(request.orbit)},
        {"priority", priority}
    };
}

QString LaunchViewModel::status(LaunchOutcome outcome) const
{
    switch (outcome)
    {
    case LaunchOutcome::Completed: return tr("Completed");
    case LaunchOutcome::FlightFailure:
    case LaunchOutcome::CatalogFailure: return tr("Failed");
    case LaunchOutcome::Aborted:
    case LaunchOutcome::Canceled: return tr("Aborted");
    }
    return {};
}

QString LaunchViewModel::detail(LaunchOutcome outcome, const QString &catalogId) const
{
    switch (outcome)
    {
    case LaunchOutcome::Completed: return tr("Deployed as %1").arg(catalogId);
    case LaunchOutcome::FlightFailure: return tr("Simulated engine failure during ascent");
    case LaunchOutcome::CatalogFailure: return tr("Could not save the satellite to the catalog");
    case LaunchOutcome::Aborted: return tr("Aborted by operator");
    case LaunchOutcome::Canceled: return tr("Canceled in the queue");
    }
    return {};
}

QVariantList LaunchViewModel::queue() const
{
    QVariantList items;
    for (const LaunchRequest &request : m_service.pending())
        items.append(requestMap(request));
    return items;
}

QVariantList LaunchViewModel::history() const
{
    QVariantList items;
    for (const LaunchResult &result : m_service.history())
    {
        QVariantMap item = requestMap(result.request);
        item.insert("status", status(result.outcome));
        item.insert("detail", detail(result.outcome, result.catalogId));
        items.append(item);
    }
    return items;
}

QVariantMap LaunchViewModel::flight() const
{
    const auto &current = m_service.flight();
    if (!current)
        return {};

    QVariantMap item = requestMap(current->request);
    item.insert("active", current->active());
    item.insert("paused", current->paused);
    item.insert("phase", static_cast<int>(current->phase()));

    if (current->outcome)
        item.insert("detail", detail(*current->outcome, current->catalogId));

    return item;
}

int LaunchViewModel::countdown() const
{
    const auto &current = m_service.flight();
    if (!current)
        return 0;

    const int remaining = std::max(0, LaunchFlight::liftoffAtMs - current->elapsedMs);
    return (remaining + 999) / 1000;
}

qreal LaunchViewModel::motion() const
{
    const auto &current = m_service.flight();
    if (!current)
        return 0.0;

    const qreal elapsed = current->elapsedMs;
    switch (current->phase())
    {
    case LaunchPhase::Ascent:
        return (elapsed - LaunchFlight::liftoffAtMs)
            / (LaunchFlight::separationAtMs - LaunchFlight::liftoffAtMs);
    case LaunchPhase::Separation:
        return 1.0 + (elapsed - LaunchFlight::separationAtMs)
            / (LaunchFlight::deploymentAtMs - LaunchFlight::separationAtMs);
    case LaunchPhase::Deployment:
        return 2.0 + (elapsed - LaunchFlight::deploymentAtMs)
            / (LaunchFlight::finishAtMs - LaunchFlight::deploymentAtMs);
    case LaunchPhase::Countdown:
        return 0.0;
    }
    return 0.0;
}

QString LaunchViewModel::schedule(const QString &name, int orbit, int priority)
{
    if (name.trimmed().isEmpty())
        return tr("Enter a satellite name.");

    if (!m_service.schedule(name, orbit, priority))
        return tr("Check the name, destination orbit, and launch priority.");

    emit queueChanged();
    return {};
}

void LaunchViewModel::prioritize(int id)
{
    if (m_service.prioritize(id))
        emit queueChanged();
}

void LaunchViewModel::cancel(int id)
{
    if (!m_service.cancel(id))
        return;

    emit queueChanged();
    emit historyChanged();
}

void LaunchViewModel::start()
{
    if (!m_service.start())
        return;

    m_elapsed.start();
    m_timer.start();
    emit queueChanged();
    emit flightChanged();
    emit progressChanged();
}

void LaunchViewModel::pause()
{
    if (!m_service.setPaused(true))
        return;

    m_timer.stop();
    emit flightChanged();
}

void LaunchViewModel::resume()
{
    if (!m_service.setPaused(false))
        return;

    m_elapsed.restart();
    m_timer.start();
    emit flightChanged();
}

void LaunchViewModel::abort()
{
    if (!m_service.abort())
        return;

    m_timer.stop();
    emit flightChanged();
    emit historyChanged();
}

void LaunchViewModel::tick()
{
    const auto &current = m_service.flight();
    const LaunchPhase previousPhase = current->phase();
    const auto elapsed = std::min<qint64>(m_elapsed.restart(), LaunchFlight::finishAtMs);
    const bool catalogChangedNow = m_service.advance(static_cast<int>(elapsed));

    if (!current->active())
    {
        m_timer.stop();
        emit historyChanged();
    }

    if (previousPhase != current->phase() || !current->active())
        emit flightChanged();

    emit progressChanged();
    if (catalogChangedNow)
        emit catalogChanged();
}
}