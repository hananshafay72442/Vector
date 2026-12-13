#pragma once

#include <QString>

#include "../../satellites/domain/Satellite.h"

namespace satellite::launcher
{
enum class LaunchPriority { Normal, High, Urgent };
enum class LaunchPhase { Countdown, Ascent, Separation, Deployment };
enum class LaunchOutcome { Completed, FlightFailure, CatalogFailure, Aborted, Canceled };

struct LaunchRequest
{
    int id;
    QString name;
    satellites::OrbitType orbit;
    LaunchPriority priority;
};

struct LaunchResult
{
    LaunchRequest request;
    LaunchOutcome outcome;
    QString catalogId;
};
}