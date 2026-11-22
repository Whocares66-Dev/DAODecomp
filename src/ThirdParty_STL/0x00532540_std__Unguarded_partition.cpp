#include <algorithm>
#include <xmmintrin.h>
#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)

namespace SpeedTree {
struct FartherFromPoint {
    float x, y, z;
    int unk3;
    FartherFromPoint() {}
    FartherFromPoint(const FartherFromPoint& o) : x(o.x), y(o.y), z(o.z) {}
    FartherFromPoint& operator=(const FartherFromPoint& o) { x = o.x; y = o.y; z = o.z; return *this; }
    __declspec(noinline) bool operator()(const GraphicsStructures::SpeedTreeInstance* a, const GraphicsStructures::SpeedTreeInstance* b) { float ax = a->position.v.m128_f32[0] - x, ay = a->position.v.m128_f32[1] - y, az = a->position.v.m128_f32[2] - z; float bx = b->position.v.m128_f32[0] - x, by = b->position.v.m128_f32[1] - y, bz = b->position.v.m128_f32[2] - z; return ay*ay + ax*ax + az*az > by*by + bx*bx + bz*bz; }
};
}
// FUNCTION: 0x00532540 std::_Unguarded_partition<GraphicsStructures::SpeedTreeInstance**,SpeedTree::FartherFromPoint>
template std::pair<GraphicsStructures::SpeedTreeInstance**, GraphicsStructures::SpeedTreeInstance**> std::_Unguarded_partition<GraphicsStructures::SpeedTreeInstance**, SpeedTree::FartherFromPoint>(GraphicsStructures::SpeedTreeInstance**, GraphicsStructures::SpeedTreeInstance**, SpeedTree::FartherFromPoint);


