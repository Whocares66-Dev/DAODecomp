// Candidate for 0x00532E00 std::_Sort_heap<GraphicsStructures::SpeedTreeInstance**,SpeedTree::FartherFromPoint>.
#include <algorithm>

namespace GraphicsStructures {
class SpeedTreeInstance;
}

namespace SpeedTree {
// Passed by value as three floats (12 bytes); the point it measures from.
struct FartherFromPoint {
    float x, y, z;
    int unk3;
    FartherFromPoint() {}
    FartherFromPoint(const FartherFromPoint& o) : x(o.x), y(o.y), z(o.z) {}
    FartherFromPoint& operator=(const FartherFromPoint& o) { x = o.x; y = o.y; z = o.z; return *this; }
    bool operator()(GraphicsStructures::SpeedTreeInstance* a, GraphicsStructures::SpeedTreeInstance* b) const { return a < b; }
};
}

// FUNCTION: 0x00532E00 std::_Sort_heap<GraphicsStructures::SpeedTreeInstance**,SpeedTree::FartherFromPoint>
template void std::_Sort_heap(GraphicsStructures::SpeedTreeInstance**, GraphicsStructures::SpeedTreeInstance**, SpeedTree::FartherFromPoint);
