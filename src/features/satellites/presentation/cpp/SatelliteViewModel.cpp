#include "SatelliteViewModel.h"

#include <QDate>
#include <QStringList>

namespace satellite::satellites
{
namespace
{
const QStringList orbitNames{"LEO", "MEO", "GEO"};
}

SatelliteViewModel::SatelliteViewModel(SatelliteCatalog &catalog, QObject *parent)
    : QObject(parent), m_catalog(catalog)
{
}

QVariantMap SatelliteViewModel::addSatellite(
    const QString &name,
    const QString &launchDate,
    const QString &orbitType,
    bool active
)
{
    if (name.trimmed().isEmpty())
        return {{"error", tr("Enter a satellite name.")}};

    const QString dateText = launchDate.trimmed();
    const QDate date = QDate::fromString(dateText, Qt::ISODate);
    if (!date.isValid() || date.toString(Qt::ISODate) != dateText)
        return {{"error", tr("Enter a valid launch date in YYYY-MM-DD format.")}};

    const auto orbitIndex = orbitNames.indexOf(orbitType);
    if (orbitIndex < 0)
        return {{"error", tr("Choose an orbit type.")}};

    const Satellite record{
        QString{}, name, date, static_cast<OrbitType>(orbitIndex), active
    };

    const QString catalogId = m_catalog.addSatellite(record);
    if (catalogId.isEmpty())
        return {{"error", tr("Could not add the satellite.")}};

    emit satelliteAdded(active);
    return {{"catalogId", catalogId}};
}

QVariantMap SatelliteViewModel::findById(const QString &catalogId) const
{
    const Satellite *record = m_catalog.findById(catalogId);
    if (record == nullptr)
        return {};

    return {
        {"catalogId", record->catalogId},
        {"name", record->name},
        {"launchDate", record->launchDate.toString(Qt::ISODate)},
        {"orbitType", orbitNames.value(static_cast<int>(record->orbitType))},
        {"active", record->active}
    };
}
}