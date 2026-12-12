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

    Q_PROPERTY(QVariantMap readings READ readings NOTIFY readingsChanged)
    Q_PROPERTY(QVariantMap nextAlert READ nextAlert NOTIFY alertsChanged)
    Q_PROPERTY(int pendingAlertCount READ pendingAlertCount NOTIFY alertsChanged)

public:
    explicit TelemetryViewModel(
        TelemetryService &service,
        QObject *parent = nullptr
    );

    QVariantMap readings() const;
    QVariantMap nextAlert() const;
    int pendingAlertCount() const;

    Q_INVOKABLE void acknowledgeNextAlert();

    void refreshReadings();

signals:
    void readingsChanged();
    void alertsChanged();

private:
    void refresh(bool sampleSignal);

    TelemetryService &m_service;
};
}