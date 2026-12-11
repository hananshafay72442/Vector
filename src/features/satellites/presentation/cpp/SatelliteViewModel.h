#pragma once

#include <QObject>
#include <QString>
#include <QVariantMap>

#include "../../application/SatelliteCatalog.h"

namespace satellite::satellites
{
class SatelliteViewModel : public QObject
{
    Q_OBJECT

public:
    explicit SatelliteViewModel(SatelliteCatalog &catalog, QObject *parent = nullptr);

    Q_INVOKABLE QString addSatellite(
        const QString &catalogId,
        const QString &name,
        const QString &launchDate,
        const QString &orbitType,
        bool active
    );

    Q_INVOKABLE QVariantMap findById(const QString &catalogId) const;

signals:
    void satelliteAdded(bool active);

private:
    SatelliteCatalog &m_catalog;
};
}