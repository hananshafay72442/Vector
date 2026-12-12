#include "TelemetryViewModel.h"

#include <QTimer>

namespace satellite::telemetry
{
TelemetryViewModel::TelemetryViewModel(
    TelemetryService &service,
    QObject *parent
)
    : QObject(parent), m_service(service)
{
    refreshReadings();

    auto *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this]()
    {
        refresh(true);
    });
    timer->start(15000);
}

QVariantMap TelemetryViewModel::readings() const
{
    QVariantMap result;
    const auto &readings = m_service.readings();

    for (auto it = readings.cbegin(); it != readings.cend(); ++it)
    {
        const auto &reading = it.value();
        result.insert(it.key(), QVariantMap{
            {"batteryPercent", reading.batteryPercent},
            {"signalOnline", reading.signalOnline}
        });
    }

    return result;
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

void TelemetryViewModel::acknowledgeNextAlert()
{
    if (m_service.acknowledgeNextAlert())
    {
        emit alertsChanged();
    }
}

void TelemetryViewModel::refreshReadings()
{
    refresh(false);
}

void TelemetryViewModel::refresh(bool sampleSignal)
{
    const int previousCount = m_service.pendingAlertCount();

    if (m_service.refresh(QDate::currentDate(), sampleSignal))
        emit readingsChanged();

    if (m_service.pendingAlertCount() != previousCount)
        emit alertsChanged();
}
}