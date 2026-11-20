#include <algorithm>

class MapTrailPoint {
public:
    virtual ~MapTrailPoint();
    float x;
    float y;
};

// FUNCTION: 0x0080D4D0 std::fill<MapTrailPoint*,MapTrailPoint>
template void std::fill<MapTrailPoint*, MapTrailPoint>(MapTrailPoint*, MapTrailPoint*, const MapTrailPoint&);
