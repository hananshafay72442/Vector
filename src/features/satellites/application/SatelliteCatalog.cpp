#include "SatelliteCatalog.h"

namespace satellite::satellites
{
bool SatelliteCatalog::addSatellite(Satellite satellite)
{
    satellite.catalogId = satellite.catalogId.trimmed();
    satellite.name = satellite.name.trimmed();

    if (satellite.catalogId.isEmpty() || satellite.name.isEmpty() ||
        !satellite.launchDate.isValid())
    {
        return false;
    }

    return m_tree.insert(satellite);
}

const Satellite *SatelliteCatalog::findById(const QString &catalogId) const
{
    return m_tree.search(catalogId.trimmed());
}
}