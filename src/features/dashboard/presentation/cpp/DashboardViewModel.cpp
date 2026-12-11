#include "DashboardViewModel.h"

namespace satellite::dashboard
{
DashboardViewModel::DashboardViewModel(QObject *parent)
    : QObject(parent)
{
}

int DashboardViewModel::totalSatellites() const
{
    return m_totalSatellites;
}

int DashboardViewModel::activeSatellites() const
{
    return m_activeSatellites;
}

int DashboardViewModel::pendingAlerts() const
{
    return m_pendingAlerts;
}

void DashboardViewModel::setCounts(int totalSatellites, int activeSatellites, int pendingAlerts)
{
    if (m_totalSatellites == totalSatellites &&
        m_activeSatellites == activeSatellites &&
        m_pendingAlerts == pendingAlerts)
    {
        return;
    }

    m_totalSatellites = totalSatellites;
    m_activeSatellites = activeSatellites;
    m_pendingAlerts = pendingAlerts;

    emit countsChanged();
}
}