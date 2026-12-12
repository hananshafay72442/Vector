#include "SatelliteViewModel.h"

#include <QDate>
#include <QStringList>

namespace satellite::satellites
{
namespace
{
const QStringList orbitNames{"LEO", "MEO", "GEO"};

QString readFields(
    Satellite &record,
    const QString &name,
    const QString &launchDate,
    const QString &orbitType,
    bool active,
    const QString &lastChargedOn
)
{
    if (name.trimmed().isEmpty())
        return SatelliteViewModel::tr("Enter a satellite name.");

    const QString dateText = launchDate.trimmed();
    const QDate date = QDate::fromString(dateText, Qt::ISODate);
    if (!date.isValid() || date.toString(Qt::ISODate) != dateText)
        return SatelliteViewModel::tr("Enter a valid launch date in YYYY-MM-DD format.");

    const QString chargeText = lastChargedOn.trimmed();
    const QDate chargeDate = QDate::fromString(chargeText, Qt::ISODate);
    if (!chargeText.isEmpty())
    {
        if (!chargeDate.isValid() || chargeDate.toString(Qt::ISODate) != chargeText)
            return SatelliteViewModel::tr("Enter a valid last charge date in YYYY-MM-DD format.");

        if (chargeDate < date || chargeDate > QDate::currentDate())
            return SatelliteViewModel::tr("Last charge date must be between launch date and today.");
    }

    const auto orbitIndex = orbitNames.indexOf(orbitType);
    if (orbitIndex < 0)
        return SatelliteViewModel::tr("Choose an orbit type.");

    record.name = name.trimmed();
    record.launchDate = date;
    record.orbitType = static_cast<OrbitType>(orbitIndex);
    record.active = active;
    record.lastChargedOn = chargeDate;
    return {};
}

QVariantMap satelliteToMap(const Satellite &record)
{
    return {
        {"catalogId", record.catalogId},
        {"name", record.name},
        {"launchDate", record.launchDate.toString(Qt::ISODate)},
        {"orbitType", orbitNames.value(static_cast<int>(record.orbitType))},
        {"active", record.active},
        {"lastChargedOn", record.lastChargedOn.toString(Qt::ISODate)}
    };
}
}

SatelliteViewModel::SatelliteViewModel(SatelliteCatalog &catalog, QObject *parent)
    : QObject(parent), m_catalog(catalog)
{
}

QVariantList SatelliteViewModel::satellites() const
{
    const QList<Satellite> records = m_catalog.listSatellites();
    QVariantList result;
    result.reserve(records.size());

    for (const Satellite &record : records)
        result.append(satelliteToMap(record));

    return result;
}

bool SatelliteViewModel::canUndoEdit() const
{
    return !m_editHistory.isEmpty();
}

QVariantMap SatelliteViewModel::addSatellite(
    const QString &name,
    const QString &launchDate,
    const QString &orbitType,
    bool active,
    const QString &lastChargedOn
)
{
    Satellite record;
    const QString error = readFields(record, name, launchDate, orbitType, active, lastChargedOn);
    if (!error.isEmpty())
        return {{"error", error}};

    const QString catalogId = m_catalog.addSatellite(record);
    if (catalogId.isEmpty())
        return {{"error", tr("Could not add the satellite.")}};

    emit catalogChanged();
    return {{"catalogId", catalogId}};
}

QVariantMap SatelliteViewModel::findById(const QString &catalogId) const
{
    const Satellite *record = m_catalog.findById(catalogId);
    if (record == nullptr)
        return {};

    return satelliteToMap(*record);
}

QString SatelliteViewModel::updateSatellite(
    const QString &catalogId,
    const QString &name,
    const QString &launchDate,
    const QString &orbitType,
    bool active,
    const QString &lastChargedOn
)
{
    const Satellite *existing = m_catalog.findById(catalogId);
    if (existing == nullptr)
        return tr("No satellite found with that ID.");

    Satellite record = *existing;
    const QString error = readFields(record, name, launchDate, orbitType, active, lastChargedOn);
    if (!error.isEmpty())
        return error;

    if (record.name == existing->name &&
        record.launchDate == existing->launchDate &&
        record.orbitType == existing->orbitType &&
        record.active == existing->active &&
        record.lastChargedOn == existing->lastChargedOn)
    {
        return {};
    }

    m_editHistory.push(*existing);
    if (!m_catalog.updateSatellite(record))
    {
        m_editHistory.pop();
        return tr("Could not save the changes.");
    }

    emit catalogChanged();
    return {};
}

QVariantMap SatelliteViewModel::undoLastEdit()
{
    if (!canUndoEdit())
        return {{"error", tr("There are no edits to undo.")}};

    const Satellite &previous = m_editHistory.peek();
    const QString catalogId = previous.catalogId;

    if (!m_catalog.updateSatellite(previous))
        return {{"error", tr("Could not undo the last edit.")}};

    m_editHistory.pop();
    discardDeletedEdits();
    emit catalogChanged();
    return {{"catalogId", catalogId}};
}

void SatelliteViewModel::discardDeletedEdits()
{
    while (!m_editHistory.isEmpty() &&
           m_catalog.findById(m_editHistory.peek().catalogId) == nullptr)
    {
        m_editHistory.pop();
    }
}

QString SatelliteViewModel::deleteSatellite(const QString &catalogId)
{
    if (m_catalog.findById(catalogId) == nullptr)
        return tr("No satellite found with that ID.");

    if (!m_catalog.deleteSatellite(catalogId))
        return tr("Could not delete the satellite.");

    discardDeletedEdits();
    emit catalogChanged();
    return {};
}
}