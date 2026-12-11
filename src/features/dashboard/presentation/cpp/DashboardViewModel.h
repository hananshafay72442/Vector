#pragma once

#include <QObject>

namespace satellite::dashboard
{
class DashboardViewModel : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int totalSatellites READ totalSatellites NOTIFY countsChanged)
    Q_PROPERTY(int activeSatellites READ activeSatellites NOTIFY countsChanged)
    Q_PROPERTY(int pendingAlerts READ pendingAlerts NOTIFY countsChanged)

public:
    explicit DashboardViewModel(QObject *parent = nullptr);

    int totalSatellites() const;
    int activeSatellites() const;
    int pendingAlerts() const;

    void setCounts(int totalSatellites, int activeSatellites, int pendingAlerts);

signals:
    void countsChanged();

private:
    int m_totalSatellites = 0;
    int m_activeSatellites = 0;
    int m_pendingAlerts = 0;
};
}