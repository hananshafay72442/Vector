#pragma once

#include <QHash>

#include "../../../core/data_structures/Queue.h"
#include "../domain/TelemetryAlert.h"

namespace satellite::satellites
{
class SatelliteCatalog;
}

namespace satellite::telemetry
{
class TelemetryService
{
public:
    explicit TelemetryService(const satellites::SatelliteCatalog &catalog);

    bool simulateSignalLoss(const QString &catalogId);
    bool simulateSignalRestored(const QString &catalogId);
    const QHash<QString, bool> &signalReadings() const;
    bool removeSatelliteReading(const QString &catalogId);

    const TelemetryAlert *nextAlert() const;
    int pendingAlertCount() const;
    bool acknowledgeNextAlert();

private:
    bool simulateSignalChange(const QString &catalogId, bool online);
    const satellites::SatelliteCatalog &m_catalog;
    QHash<QString, bool> m_signalReadings;
    Queue<TelemetryAlert> m_alerts;
};
}