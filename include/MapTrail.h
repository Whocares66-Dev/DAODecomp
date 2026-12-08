#pragma once
#include <stddef.h>
#include "MapTrailPoint.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/ListReader.h"
namespace Gff4
{
class StructReader;
}
class MapTrail
{
  public:
    virtual ~MapTrail();
    MapTrail &operator=(const MapTrail &other)
    {
        primaryPinTag = other.primaryPinTag;
        secondPinTag = other.secondPinTag;
        points = other.points;
        return *this;
    }
    bool GetPoint(unsigned int index, MapTrailPoint *outPoint);
    MapTrail();
    MapTrail(const MapTrail &other);
    void LoadFromResource(Gff4::StructReader *resourceStruct);
    ECBase::ECString primaryPinTag;           // +0x04
    ECBase::ECString secondPinTag;            // +0x20
    ECBase::ECDynArray<MapTrailPoint> points; // +0x3C
};
