#pragma once

#include <QObject>
#include <QString>
#include <QVariantMap>

#include "../../application/TelemetryService.h"

namespace satellite::telemetry
{
class TelemetryViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QVariantMap signalReadings READ signalReadings NOTIFY readingsChanged)
    Q_PROPERTY(QVariantMap nextAlert READ nextAlert NOTIFY alertsChanged)
    Q_PROPERTY(int pendingAlertCount READ pendingAlertCount NOTIFY alertsChanged)

public:
    explicit TelemetryViewModel(
        TelemetryService &service,
        QObject *parent = nullptr
    );

    QVariantMap signalReadings() const;
    QVariantMap nextAlert() const;
    int pendingAlertCount() const;

    Q_INVOKABLE void simulateSignalLoss(const QString &catalogId);
    Q_INVOKABLE void simulateSignalRestored(const QString &catalogId);
    Q_INVOKABLE void acknowledgeNextAlert();

    void removeSatelliteReading(const QString &catalogId);

signals:
    void readingsChanged();
    void alertsChanged();

private:
    TelemetryService &m_service;
};
}