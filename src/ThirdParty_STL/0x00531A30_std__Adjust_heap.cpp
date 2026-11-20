#include <algorithm>
namespace GraphicsStructures { class SpeedTreeInstance; }
namespace SpeedTree {
struct FartherFromPoint {
    float point[3];
    int padding;
    FartherFromPoint(const FartherFromPoint& o) { point[0]=o.point[0]; point[1]=o.point[1]; point[2]=o.point[2]; }
    __declspec(noinline) bool operator()(void* a, void* b) const { return a < b; }
};
}
// FUNCTION: 0x00531A30 std::_Adjust_heap<GraphicsStructures::SpeedTreeInstance**,int,GraphicsStructures::SpeedTreeInstance*,SpeedTree::FartherFromPoint>
template void std::_Adjust_heap(GraphicsStructures::SpeedTreeInstance**, int, int, GraphicsStructures::SpeedTreeInstance*, SpeedTree::FartherFromPoint);

