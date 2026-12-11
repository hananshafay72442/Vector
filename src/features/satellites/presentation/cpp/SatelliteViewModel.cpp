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

QString SatelliteViewModel::addSatellite(
    const QString &catalogId,
    const QString &name,
    const QString &launchDate,
    const QString &orbitType,
    bool active
)
{
    if (catalogId.trimmed().isEmpty() || name.trimmed().isEmpty())
        return tr("Enter a catalog ID and name.");

    const QString dateText = launchDate.trimmed();
    const QDate date = QDate::fromString(dateText, Qt::ISODate);
    if (!date.isValid() || date.toString(Qt::ISODate) != dateText)
        return tr("Enter a valid launch date in YYYY-MM-DD format.");

    const auto orbitIndex = orbitNames.indexOf(orbitType);
    if (orbitIndex < 0)
        return tr("Choose an orbit type.");

    const Satellite record{
        catalogId, name, date, static_cast<OrbitType>(orbitIndex), active
    };

    if (!m_catalog.addSatellite(record))
        return tr("That catalog ID already exists.");

    emit satelliteAdded(active);
    return {};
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