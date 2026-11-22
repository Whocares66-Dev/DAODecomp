#include <memory>
#include "MapTrail.h"  // verified class header (tools/adopt.py)

class MapTrailFill {
    std::allocator<MapTrail> allocator;
public:
    MapTrail* _Ufill(MapTrail* ptr, unsigned int count, const MapTrail& value);
};

// FUNCTION: 0x007C67C0
MapTrail* MapTrailFill::_Ufill(MapTrail* ptr, unsigned int count, const MapTrail& value)
{
    stdext::unchecked_uninitialized_fill_n(ptr, count, value, allocator);
    return ptr + count;
}
