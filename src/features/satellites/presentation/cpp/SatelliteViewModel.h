#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVariantMap>

#include "../../application/SatelliteCatalog.h"

namespace satellite::satellites
{
class SatelliteViewModel : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList satellites READ satellites NOTIFY catalogChanged)

public:
    explicit SatelliteViewModel(SatelliteCatalog &catalog, QObject *parent = nullptr);

    QVariantList satellites() const;

    Q_INVOKABLE QVariantMap addSatellite(
        const QString &name,
        const QString &launchDate,
        const QString &orbitType,
        bool active
    );

    Q_INVOKABLE QVariantMap findById(const QString &catalogId) const;

    Q_INVOKABLE QString updateSatellite(
        const QString &catalogId,
        const QString &name,
        const QString &launchDate,
        const QString &orbitType,
        bool active
    );

    Q_INVOKABLE QString deleteSatellite(const QString &catalogId);

signals:
    void catalogChanged();
    void satelliteDeleted(const QString &catalogId);
private:
    SatelliteCatalog &m_catalog;
};
}