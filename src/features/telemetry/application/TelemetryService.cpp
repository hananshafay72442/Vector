#include "TelemetryService.h"

#include "../../satellites/application/SatelliteCatalog.h"

namespace satellite::telemetry
{
TelemetryService::TelemetryService(const satellites::SatelliteCatalog &catalog)
    : m_catalog(catalog)
{
}

bool TelemetryService::simulateSignalLoss(const QString &catalogId)
{
    return simulateSignalChange(catalogId, false);
}

bool TelemetryService::simulateSignalRestored(const QString &catalogId)
{
    return simulateSignalChange(catalogId, true);
}

bool TelemetryService::simulateSignalChange(const QString &catalogId, bool online)
{
    const satellites::Satellite *record = m_catalog.findById(catalogId);
    if (record == nullptr)
        return false;

    m_alerts.enqueue({
        record->catalogId,
        record->name,
        online ? QStringLiteral("Signal Restored") : QStringLiteral("Signal Loss"),
        online ? AlertSeverity::Info : AlertSeverity::Critical,
        QDateTime::currentDateTimeUtc()
    });

    m_signalReadings.insert(record->catalogId, online);
    return true;
}

const QHash<QString, bool> &TelemetryService::signalReadings() const
{
    return m_signalReadings;
}

bool TelemetryService::removeSatelliteReading(const QString &catalogId)
{
    return m_signalReadings.remove(catalogId);
}

const TelemetryAlert *TelemetryService::nextAlert() const
{
    if (m_alerts.isEmpty())
        return nullptr;

    return &m_alerts.peek();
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