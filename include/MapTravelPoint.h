#pragma once
// Drafted by tools/gen_headers.py for MapTravelPoint: verify and fix; every
// line is from what matched files prove. sizeof 0x78 (structs.csv / matched
// files), 0 virtual slots own, 1 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include <stddef.h>
namespace Gff4
{
class BlockRef;
}

class MapTravelPoint : public SmartData::SmartObject
{
  public:
    virtual ~MapTravelPoint(); // 0x007C56E0 (slot 4: scalar deleting destructor
                               // 0x007C5BF0)
    // virtual ~MapTravelPoint();  // override slot 2 of the table at +8,
    // 0x007C5780 (not declared: secondary table) virtual ~MapTravelPoint();  //
    // override slot 1 of the table at +28, 0x007C5760 (not declared: secondary
    // table) virtual ~MapTravelPoint();  // override slot 0 of the table at +32,
    // 0x007C5770 (not declared: secondary table)
    void LoadFromSave(Gff4::BlockRef *reader); // 0x007C66E0
    MapTravelPoint();                          // 0x007C5A90
    MapTravelPoint(float fx, float fy);        // 0x007C5C10
    void WriteToSave(Gff4::BlockRef *writer);  // 0x007C5790

    SmartData::Attribute<float> x; // +0x58 structs.csv
    SmartData::Attribute<float> y; // +0x68 structs.csv
};
typedef char MapTravelPoint_off_x[offsetof(MapTravelPoint, x) == 0x58 ? 1 : -1];
typedef char MapTravelPoint_off_y[offsetof(MapTravelPoint, y) == 0x68 ? 1 : -1];
typedef char MapTravelPoint_size[sizeof(MapTravelPoint) == 0x78 ? 1 : -1];
