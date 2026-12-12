#include "JsonSatelliteStorage.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLockFile>
#include <QSaveFile>
#include <QStandardPaths>

#include <stdexcept>
#include <utility>

namespace satellite::satellites
{
namespace
{
QJsonObject catalogToJson(const SatelliteCatalogData &data)
{
    QJsonArray records;

    for (const Satellite &satellite : data.satellites)
    {
        records.append(QJsonObject{
            {"catalogId", satellite.catalogId},
            {"name", satellite.name},
            {"launchDate", satellite.launchDate.toString(Qt::ISODate)},
            {"orbitType", static_cast<int>(satellite.orbitType)},
            {"active", satellite.active},
            {"lastChargedOn", satellite.lastChargedOn.toString(Qt::ISODate)}
        });
    }

    return {
        {"nextId", QString::number(data.nextId)},
        {"satellites", records}
    };
}

Satellite satelliteFromJson(const QJsonValue &value, quint64 nextId)
{
    const QJsonObject record = value.toObject();
    const QString catalogId = record.value("catalogId").toString();
    const QString name = record.value("name").toString();
    const QDate date = QDate::fromString(record.value("launchDate").toString(), Qt::ISODate);
    const int orbit = record.value("orbitType").toInt(-1);
    const QJsonValue active = record.value("active");
    const QJsonValue chargeValue = record.value("lastChargedOn");
    const QString chargeText = chargeValue.toString();
    const QDate chargeDate = QDate::fromString(chargeText, Qt::ISODate);
    const bool validCharge = chargeValue.isUndefined() ||
        (chargeValue.isString() && (chargeText.isEmpty() ||
         (chargeDate.isValid() && chargeDate >= date &&
          chargeDate.toString(Qt::ISODate) == chargeText)));

    bool numberOk = false;
    const quint64 number = catalogId.mid(4).toULongLong(&numberOk);

    if (!catalogId.startsWith(QStringLiteral("SAT-")) ||
        !numberOk || number == 0 || number >= nextId ||
        catalogId != QStringLiteral("SAT-%1").arg(number, 3, 10, QLatin1Char('0')) ||
        name.trimmed().isEmpty() || !date.isValid() ||
        orbit < static_cast<int>(OrbitType::LEO) ||
        orbit > static_cast<int>(OrbitType::GEO) || !active.isBool() || !validCharge)
    {
        throw std::runtime_error("Invalid satellite record in satellites.json.");
    }

    return {catalogId, name, date, static_cast<OrbitType>(orbit), active.toBool(), chargeDate};
}
}

JsonSatelliteStorage::JsonSatelliteStorage(QString filePath)
    : m_filePath(std::move(filePath))
{
    if (m_filePath.isEmpty())
    {
        const QString appDataPath =
            QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);

        if (appDataPath.isEmpty())
            throw std::runtime_error("Application data directory unavailable.");

        m_filePath = QDir(appDataPath).filePath("satellites.json");
    }

    if (!QDir().mkpath(QFileInfo(m_filePath).absolutePath()))
        throw std::runtime_error("Could not create the satellite storage directory.");
}

SatelliteCatalogData JsonSatelliteStorage::load() const
{
    QFile file(m_filePath);
    if (!file.exists())
        return {};

    if (!file.open(QIODevice::ReadOnly))
        throw std::runtime_error("Could not open satellites.json.");

    const QJsonDocument document = QJsonDocument::fromJson(file.readAll());
    const QJsonObject object = document.object();

    SatelliteCatalogData data;
    bool idOk = false;
    data.nextId = object.value("nextId").toString().toULongLong(&idOk);
    const QJsonValue records = object.value("satellites");

    if (!document.isObject() || !idOk || data.nextId == 0 || !records.isArray())
        throw std::runtime_error("Invalid satellite catalog in satellites.json.");

    for (const QJsonValue &value : records.toArray())
        data.satellites.append(satelliteFromJson(value, data.nextId));

    return data;
}

bool JsonSatelliteStorage::save(
    const SatelliteCatalogData &previous,
    const SatelliteCatalogData &updated
) const
{
    QLockFile lock(m_filePath + QStringLiteral(".lock"));
    lock.setStaleLockTime(0);

    if (!lock.tryLock(0))
        return false;

    try
    {
        if (catalogToJson(load()) != catalogToJson(previous))
            return false;
    }
    catch (const std::runtime_error &)
    {
        return false;
    }

    const QByteArray json = QJsonDocument(catalogToJson(updated)).toJson();

    QSaveFile file(m_filePath);
    if (!file.open(QIODevice::WriteOnly) || file.write(json) != json.size())
        return false;

    return file.commit();
}
}