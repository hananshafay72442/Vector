#pragma once

#include "Satellite.h"
#include "../../../core/data_structures/BinarySearchTree.h"

namespace satellite::satellites
{
class SatelliteTree : public BinarySearchTree<Satellite, QString>
{
protected:
    QString getKey(const Satellite &satellite) const override
    {
        return satellite.catalogId;
    }
};
}