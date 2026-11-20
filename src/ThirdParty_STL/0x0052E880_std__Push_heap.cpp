// Candidate for 0x0052E880 std::_Push_heap<GraphicsStructures::SpeedTreeInstance**,int,GraphicsStructures::SpeedTreeInstance*,SpeedTree::FartherFromPoint>.
// Standard-library instantiation: the real VC8 <algorithm> header; the predicate is a stand-in
// with the one member function the original calls (0x0052D530, two stack arguments, ret 8).
#include <algorithm>
#include <vector>

namespace GraphicsStructures { class SpeedTreeInstance; }

namespace SpeedTree {
struct FartherFromPoint {
    float point[3];
    __declspec(noinline) bool operator()(void* a, void* b) const { return a < b; }
};
}

// FUNCTION: 0x0052E880 std::_Push_heap<GraphicsStructures::SpeedTreeInstance**,int,GraphicsStructures::SpeedTreeInstance*,SpeedTree::FartherFromPoint>
template void std::_Push_heap(GraphicsStructures::SpeedTreeInstance**, int, int, GraphicsStructures::SpeedTreeInstance*, SpeedTree::FartherFromPoint);
