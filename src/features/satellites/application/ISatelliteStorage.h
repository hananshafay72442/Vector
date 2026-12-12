#pragma once

#include <QList>
#include <QtTypes>

#include "../domain/Satellite.h"

namespace satellite::satellites
{
struct SatelliteCatalogData
{
    QList<Satellite> satellites;
    quint64 nextId = 1;
};

class ISatelliteStorage
{
public:
    virtual ~ISatelliteStorage() = default;

    virtual SatelliteCatalogData load() const = 0;

    virtual bool save(
        const SatelliteCatalogData &previous,
        const SatelliteCatalogData &updated
    ) const = 0;
};
}