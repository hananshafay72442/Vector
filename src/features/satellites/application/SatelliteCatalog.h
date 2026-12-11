#pragma once

#include <QtTypes>

#include "../domain/SatelliteTree.h"

namespace satellite::satellites
{
class SatelliteCatalog
{
public:
    QString addSatellite(Satellite satellite);
    const Satellite *findById(const QString &catalogId) const;

private:
    SatelliteTree m_tree;
    quint64 m_nextId = 1;
};
}