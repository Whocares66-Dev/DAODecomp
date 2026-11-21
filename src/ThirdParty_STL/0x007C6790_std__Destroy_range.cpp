#include <vector>
struct MapTrailPoint {
    virtual ~MapTrailPoint();
    int unk04, unk08;
    bool operator==(const MapTrailPoint& other) const { return this == &other; }
    bool operator<(const MapTrailPoint& other) const { return this < &other; }
};
// FUNCTION: 0x007C6790 std::vector<MapTrailPoint>::_Destroy
template class std::vector<MapTrailPoint>;
