#include "SatelliteCatalog.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

namespace satellite::satellites
{
namespace
{
bool hasValidFields(const Satellite &satellite)
{
    const int orbit = static_cast<int>(satellite.orbitType);
    return !satellite.name.isEmpty() &&
        !satellite.launchDate.toString(Qt::ISODate).isEmpty() &&
        (!satellite.lastChargedOn.isValid() ||
         (satellite.lastChargedOn >= satellite.launchDate &&
          satellite.lastChargedOn <= QDate::currentDate())) &&
        orbit >= static_cast<int>(OrbitType::LEO) &&
        orbit <= static_cast<int>(OrbitType::GEO);
}
}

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

    if (!hasValidFields(satellite) ||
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

QList<Satellite> SatelliteCatalog::listSatellites() const
{
    QList<Satellite> satellites;
    satellites.reserve(m_data.satellites.size());

    for (const Satellite *record = m_tree.getFirst(); record != nullptr;
         record = m_tree.getNext(record->catalogId))
    {
        satellites.append(*record);
    }

    return satellites;
}

const Satellite *SatelliteCatalog::findById(const QString &catalogId) const
{
    return m_tree.search(catalogId.trimmed());
}

bool SatelliteCatalog::updateSatellite(Satellite satellite)
{
    satellite.catalogId = satellite.catalogId.trimmed();
    satellite.name = satellite.name.trimmed();

    if (!hasValidFields(satellite))
        return false;

    SatelliteCatalogData updated = m_data;
    const auto record = std::find_if(
        updated.satellites.begin(),
        updated.satellites.end(),
        [&satellite](const Satellite &existing)
        {
            return existing.catalogId == satellite.catalogId;
        }
    );

    if (record == updated.satellites.end())
        return false;

    *record = satellite;
    if (!m_storage.save(m_data, updated))
        return false;

    m_tree.update(satellite);
    m_data = std::move(updated);
    return true;
}

bool SatelliteCatalog::deleteSatellite(const QString &catalogId)
{
    const QString id = catalogId.trimmed();
    SatelliteCatalogData updated = m_data;

    const qsizetype removed = updated.satellites.removeIf([&id](const Satellite &satellite)
    {
        return satellite.catalogId == id;
    });

    if (removed == 0 || !m_storage.save(m_data, updated))
        return false;

    m_tree.remove(id);
    m_data = std::move(updated);
    return true;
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