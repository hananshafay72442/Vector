#pragma once

#include <QDate>
#include <QHash>

#include "../../../core/data_structures/Queue.h"
#include "../domain/TelemetryAlert.h"

namespace satellite::satellites
{
class SatelliteCatalog;
}

namespace satellite::telemetry
{
struct TelemetryReading
{
    int batteryPercent = -1;
    bool signalOnline = true;

    bool operator==(const TelemetryReading &) const = default;
};

class TelemetryService
{
public:
    explicit TelemetryService(const satellites::SatelliteCatalog &catalog);

    bool refresh(const QDate &today, bool sampleSignal);
    const QHash<QString, TelemetryReading> &readings() const;

    const TelemetryAlert *nextAlert() const;
    int pendingAlertCount() const;
    bool acknowledgeNextAlert();

private:
    const satellites::SatelliteCatalog &m_catalog;
    QHash<QString, TelemetryReading> m_readings;
    Queue<TelemetryAlert> m_alerts;
};
}