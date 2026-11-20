#include <algorithm>
namespace GraphicsStructures { class SpeedTreeInstance; }
namespace SpeedTree {
struct FartherFromPoint {
    float x, y, z;
    int unk3;
    FartherFromPoint() {}
    FartherFromPoint(const FartherFromPoint& o) : x(o.x), y(o.y), z(o.z) {}
    FartherFromPoint& operator=(const FartherFromPoint& o) { x = o.x; y = o.y; z = o.z; return *this; }
    __declspec(noinline) bool operator()(GraphicsStructures::SpeedTreeInstance* a, GraphicsStructures::SpeedTreeInstance* b) const { return a < b; }
};
}
// FUNCTION: 0x0052E810 std::_Med3<GraphicsStructures::SpeedTreeInstance**,SpeedTree::FartherFromPoint>
template void std::_Med3<GraphicsStructures::SpeedTreeInstance**, SpeedTree::FartherFromPoint>(
    GraphicsStructures::SpeedTreeInstance**, GraphicsStructures::SpeedTreeInstance**,
    GraphicsStructures::SpeedTreeInstance**, SpeedTree::FartherFromPoint);

