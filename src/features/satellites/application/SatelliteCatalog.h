#pragma once

#include "../domain/SatelliteTree.h"

namespace satellite::satellites
{
class SatelliteCatalog
{
public:
    bool addSatellite(Satellite satellite);
    const Satellite *findById(const QString &catalogId) const;

private:
    SatelliteTree m_tree;
};
}