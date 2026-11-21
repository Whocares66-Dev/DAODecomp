#include <algorithm>
namespace GraphicsStructures { class SpeedTreeInstance; }
namespace SpeedTree {
struct FartherFromPoint {
    float x, y, z;
    int unk3;
    FartherFromPoint() {}
    FartherFromPoint(const FartherFromPoint& o) : x(o.x), y(o.y), z(o.z) {}
    FartherFromPoint& operator=(const FartherFromPoint& o) { x=o.x; y=o.y; z=o.z; return *this; }
    bool operator()(GraphicsStructures::SpeedTreeInstance* a, GraphicsStructures::SpeedTreeInstance* b) const { return a < b; }
};
}
// FUNCTION: 0x00533510 std::_Sort<GraphicsStructures::SpeedTreeInstance**,int,SpeedTree::FartherFromPoint>
template void std::_Sort(GraphicsStructures::SpeedTreeInstance**, GraphicsStructures::SpeedTreeInstance**, int, SpeedTree::FartherFromPoint);
