#include <vector>
struct MapTrailPoint {
    virtual ~MapTrailPoint() {}
    int data[2];
};
// FUNCTION: 0x0080D660 std::vector<MapTrailPoint>::_Tidy
template class std::vector<MapTrailPoint>;
