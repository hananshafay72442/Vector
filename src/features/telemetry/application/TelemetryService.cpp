#include "TelemetryService.h"

#include <QRandomGenerator>

#include <algorithm>
#include <utility>

#include "../../satellites/application/SatelliteCatalog.h"

namespace satellite::telemetry
{
namespace
{
constexpr int batteryDrainPerDay = 5;
constexpr int lowBatteryThreshold = 15;
constexpr int signalLossChance = 10;
constexpr int signalRecoveryChance = 50;

int estimateBattery(const QDate &lastChargedOn, const QDate &today)
{
    if (!lastChargedOn.isValid() || lastChargedOn > today)
        return -1;

    const qint64 days = std::min<qint64>(
        lastChargedOn.daysTo(today),
        100 / batteryDrainPerDay
    );

    return 100 - static_cast<int>(days) * batteryDrainPerDay;
}

bool isBatteryLow(int percent)
{
    return percent >= 0 && percent <= lowBatteryThreshold;
}
}

TelemetryService::TelemetryService(const satellites::SatelliteCatalog &catalog)
    : m_catalog(catalog)
{
}

bool TelemetryService::refresh(const QDate &today, bool sampleSignal)
{
    QHash<QString, TelemetryReading> updated;
    const auto satellites = m_catalog.listSatellites();
    const QDateTime checkedAt = QDateTime::currentDateTimeUtc();

    for (const auto &satellite : satellites)
    {
        if (!satellite.active)
            continue;

        const auto previous = m_readings.value(satellite.catalogId);
        TelemetryReading reading = previous;
        reading.batteryPercent = estimateBattery(satellite.lastChargedOn, today);

        if (isBatteryLow(reading.batteryPercent) && !isBatteryLow(previous.batteryPercent))
        {
            m_alerts.enqueue({
                satellite.catalogId,
                satellite.name,
                QStringLiteral("Low Battery"),
                AlertSeverity::Warning,
                checkedAt
            });
        }

        if (sampleSignal)
        {
            const int chance = previous.signalOnline ? signalLossChance : signalRecoveryChance;
            if (QRandomGenerator::global()->bounded(100) < chance)
                reading.signalOnline = !previous.signalOnline;
        }

        if (reading.signalOnline != previous.signalOnline)
        {
            m_alerts.enqueue({
                satellite.catalogId,
                satellite.name,
                reading.signalOnline ? QStringLiteral("Signal Restored") : QStringLiteral("Signal Loss"),
                reading.signalOnline ? AlertSeverity::Info : AlertSeverity::Critical,
                checkedAt
            });
        }

        updated.insert(satellite.catalogId, reading);
    }

    if (m_readings == updated)
        return false;

    m_readings = std::move(updated);
    return true;
}

const QHash<QString, TelemetryReading> &TelemetryService::readings() const
{
    return m_readings;
}

const TelemetryAlert *TelemetryService::nextAlert() const
{
    return m_alerts.isEmpty() ? nullptr : &m_alerts.peek();
}

int TelemetryService::pendingAlertCount() const
{
    return m_alerts.getSize();
}

bool TelemetryService::acknowledgeNextAlert()
{
    if (m_alerts.isEmpty())
        return false;

    m_alerts.dequeue();
    return true;
}
}