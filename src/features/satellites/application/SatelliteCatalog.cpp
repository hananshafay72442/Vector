#include "SatelliteCatalog.h"

namespace satellite::satellites
{
QString SatelliteCatalog::addSatellite(Satellite satellite)
{
    satellite.name = satellite.name.trimmed();

    if (satellite.name.isEmpty() || !satellite.launchDate.isValid())
        return {};

    satellite.catalogId = QStringLiteral("SAT-%1")
        .arg(m_nextId, 3, 10, QLatin1Char('0'));

    if (!m_tree.insert(satellite))
        return {};

    ++m_nextId;
    return satellite.catalogId;
}

const Satellite *SatelliteCatalog::findById(const QString &catalogId) const
{
    return m_tree.search(catalogId.trimmed());
}
}