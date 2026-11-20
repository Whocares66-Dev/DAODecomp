#include <vector>
#include <memory>
struct MapTrailPoint { int d; };
class MapTrail {
public:
    virtual ~MapTrail();
    std::wstring primaryPinTag;
    std::wstring secondPinTag;
    std::vector<MapTrailPoint> points;
};
// FUNCTION: 0x007C67C0 std::vector<MapTrail>::_Ufill
template class std::vector<MapTrail>;

