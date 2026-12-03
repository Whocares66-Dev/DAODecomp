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
        points.std::vector<MapTrailPoint>::operator=(other.points);
        return *this;
    }
    bool GetPoint(unsigned int index, void *outPoint);
    MapTrail();
    MapTrail(const MapTrail &other);
    void LoadFromResource(Gff4::StructReader *resourceStruct);
    ECBase::ECString primaryPinTag;           // +0x04
    ECBase::ECString secondPinTag;            // +0x20
    ECBase::ECDynArray<MapTrailPoint> points; // +0x3C
};
typedef char MapTrail_points_at_0x3C[offsetof(MapTrail, points) == 0x3C ? 1 : -1];
typedef char MapTrail_size_0x4C[sizeof(MapTrail) == 0x4C ? 1 : -1];
