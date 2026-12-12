#pragma once

#include "ISatelliteStorage.h"
#include "../domain/SatelliteTree.h"

namespace satellite::satellites
{
class SatelliteCatalog
{
public:
    explicit SatelliteCatalog(ISatelliteStorage &storage);

    QString addSatellite(Satellite satellite);
    QList<Satellite> listSatellites() const;
    const Satellite *findById(const QString &catalogId) const;
    bool updateSatellite(Satellite satellite);
    bool deleteSatellite(const QString &catalogId);

    int totalSatellites() const;
    int activeSatellites() const;

private:
    void insertBalanced(const QList<Satellite> &satellites, qsizetype begin, qsizetype end);

    ISatelliteStorage &m_storage;
    SatelliteCatalogData m_data;
    SatelliteTree m_tree;
};
}