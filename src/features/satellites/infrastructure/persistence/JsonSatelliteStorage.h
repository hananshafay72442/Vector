#pragma once

#include <QString>

#include "../../application/ISatelliteStorage.h"

namespace satellite::satellites
{
class JsonSatelliteStorage final : public ISatelliteStorage
{
public:
    explicit JsonSatelliteStorage(QString filePath = {});

    SatelliteCatalogData load() const override;

    bool save(
        const SatelliteCatalogData &previous,
        const SatelliteCatalogData &updated
    ) const override;

private:
    QString m_filePath;
};
}