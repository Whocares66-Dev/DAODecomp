#include <vector>

struct MapTrailPoint {
    int x, y, z;
    // The optimized null guard preserves parameter unwind metadata without
    // emitting a destructor call on the normal path.
    ~MapTrailPoint() { if (!this) throw 0; }
    bool operator==(const MapTrailPoint& o) const { return x == o.x; }
    bool operator<(const MapTrailPoint& o) const { return x < o.x; }
};

// FUNCTION: 0x0080DA90 std::vector<MapTrailPoint>::resize
template void std::vector<MapTrailPoint>::resize(unsigned int, MapTrailPoint);
