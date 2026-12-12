#include "TelemetryViewModel.h"

namespace satellite::telemetry
{
TelemetryViewModel::TelemetryViewModel(
    TelemetryService &service,
    QObject *parent
)
    : QObject(parent), m_service(service)
{
}

QVariantMap TelemetryViewModel::signalReadings() const
{
    QVariantMap readings;
    const auto &signalReadings = m_service.signalReadings();

    for (auto it = signalReadings.cbegin(); it != signalReadings.cend(); ++it)
    {
        readings.insert(
            it.key(),
            it.value() ? QStringLiteral("Online") : QStringLiteral("Offline")
        );
    }

    return readings;
}

QVariantMap TelemetryViewModel::nextAlert() const
{
    const TelemetryAlert *alert = m_service.nextAlert();

    if (alert == nullptr)
        return {};

    QString severity;

    switch (alert->severity)
    {
    case AlertSeverity::Info:
        severity = QStringLiteral("Info");
        break;

    case AlertSeverity::Warning:
        severity = QStringLiteral("Warning");
        break;

    case AlertSeverity::Critical:
        severity = QStringLiteral("Critical");
        break;
    }

    return {
        {"catalogId", alert->catalogId},
        {"satelliteName", alert->satelliteName},
        {"eventName", alert->eventName},
        {"severity", severity},
        {"createdAt", alert->createdAt.toLocalTime()
                          .toString("dd MMM yyyy, hh:mm:ss AP")}
    };
}

int TelemetryViewModel::pendingAlertCount() const
{
    return m_service.pendingAlertCount();
}

void TelemetryViewModel::simulateSignalLoss(const QString &catalogId)
{
    if (m_service.simulateSignalLoss(catalogId))
    {
        emit readingsChanged();
        emit alertsChanged();
    }
}

void TelemetryViewModel::simulateSignalRestored(const QString &catalogId)
{
    if (m_service.simulateSignalRestored(catalogId))
    {
        emit readingsChanged();
        emit alertsChanged();
    }
}

void TelemetryViewModel::acknowledgeNextAlert()
{
    if (m_service.acknowledgeNextAlert())
    {
        emit alertsChanged();
    }
}

void TelemetryViewModel::removeSatelliteReading(const QString &catalogId)
{
    if (m_service.removeSatelliteReading(catalogId))
    {
        emit readingsChanged();
    }
}
}