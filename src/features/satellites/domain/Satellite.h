#pragma once

#include <QDate>
#include <QString>

namespace satellite::satellites
{

/*
Feature    |        LEO        |        MEO       |        GEO     |
Altitude   |   ~160–2,000 km   | ~2,000–35,786 km |    35,786 km   |
Orbit Time |  ~90–120 minutes  |	~2–24 hours	  |    ~24 hours   |
Main Uses  |Broadband internet,|  GPS/navigation  |  TV broadcast, |
           |Earth imaging, ISS |                  |  weather       |
*/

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