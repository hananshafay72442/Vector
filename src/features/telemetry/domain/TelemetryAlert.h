#pragma once

#include <QDateTime>
#include <QString>

namespace satellite::telemetry
{
enum class AlertSeverity
{
    Info,
    Warning,
    Critical
};

struct TelemetryAlert
{
    QString catalogId;
    QString satelliteName;
    QString eventName;
    AlertSeverity severity;
    QDateTime createdAt;
};
}