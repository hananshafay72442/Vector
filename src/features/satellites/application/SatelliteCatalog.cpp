#include "SatelliteCatalog.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace satellite::satellites
{
SatelliteCatalog::SatelliteCatalog(ISatelliteStorage &storage)
    : m_storage(storage), m_data(storage.load())
{
    QList<Satellite> sorted = m_data.satellites;
    std::sort(sorted.begin(), sorted.end(), [](const Satellite &left, const Satellite &right)
    {
        return left.catalogId < right.catalogId;
    });

    insertBalanced(sorted, 0, sorted.size());
}

void SatelliteCatalog::insertBalanced(
    const QList<Satellite> &satellites,
    qsizetype begin,
    qsizetype end
)
{
    if (begin >= end)
        return;

    const qsizetype middle = begin + (end - begin) / 2;
    if (!m_tree.insert(satellites.at(middle)))
        throw std::runtime_error("Duplicate satellite ID in satellites.json.");

    insertBalanced(satellites, begin, middle);
    insertBalanced(satellites, middle + 1, end);
}

QString SatelliteCatalog::addSatellite(Satellite satellite)
{
    satellite.name = satellite.name.trimmed();

    if (satellite.name.isEmpty() || !satellite.launchDate.isValid() ||
        m_data.nextId == std::numeric_limits<quint64>::max())
    {
        return {};
    }

    satellite.catalogId = QStringLiteral("SAT-%1")
        .arg(m_data.nextId, 3, 10, QLatin1Char('0'));

    if (m_tree.search(satellite.catalogId) != nullptr)
        return {};

    SatelliteCatalogData updated = m_data;
    updated.satellites.append(satellite);
    ++updated.nextId;

    if (!m_storage.save(m_data, updated))
        return {};

    m_tree.insert(satellite);
    m_data = std::move(updated);
    return satellite.catalogId;
}

const Satellite *SatelliteCatalog::findById(const QString &catalogId) const
{
    return m_tree.search(catalogId.trimmed());
}

int SatelliteCatalog::totalSatellites() const
{
    return static_cast<int>(m_data.satellites.size());
}

int SatelliteCatalog::activeSatellites() const
{
    return static_cast<int>(std::count_if(
        m_data.satellites.cbegin(),
        m_data.satellites.cend(),
        [](const Satellite &satellite) { return satellite.active; }
    ));
}
}