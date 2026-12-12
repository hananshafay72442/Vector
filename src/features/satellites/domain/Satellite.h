#pragma once

#include <QDate>
#include <QString>

namespace satellite::satellites
{
enum class OrbitType
{
    LEO,
    MEO,
    GEO
};

struct Satellite
{
    QString catalogId;
    QString name;
    QDate launchDate;
    OrbitType orbitType = OrbitType::LEO;
    bool active = false;
    QDate lastChargedOn;
};
}