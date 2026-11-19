// Candidate for 0x00A62E00 MovementPath::IsLongPath.
#include <xmmintrin.h>

class Vector3 {
public:
    float x;
    float y;
    float z;
    void* CopyXYZ(void* src);
};

namespace Pathfinding {
struct Waypoints {
    int unk0;
    Vector3* first;
    Vector3* last;
};
class Path {
public:
    char pad0[0x70];
    Waypoints waypoints;
    void* GetWaypoint(int index);
};
}

__declspec(align(16)) struct AlignedVec4 {
    float x;
    float y;
    float z;
    float w;
};

__declspec(align(16)) struct WaypointSlot {
    Vector3 v;
    float w;
};

class MovementPath {
public:
    char pad0[0x14];
    Pathfinding::Path* path;
    char pad1[0x30 - 0x18];
    AlignedVec4 goalPosition;
    char pad2[0x60 - 0x40];
    AlignedVec4 startPosition;
    bool IsLongPath(float param_1);
};

// FUNCTION: 0x00A62E00
bool MovementPath::IsLongPath(float param_1)
{
    Pathfinding::Waypoints* wp = &path->waypoints;
    Vector3* first = wp->first;
    if (first == 0) {
        return false;
    }
    int count = wp->last - first;
    if (count >= 5) {
        return true;
    }
    if (count >= 2) {
        float r2 = param_1 * param_1;
        AlignedVec4 d;
        _mm_store_ps(&d.x, _mm_sub_ps(_mm_load_ps(&startPosition.x), _mm_load_ps(&goalPosition.x)));
        float zero = 0.0f;
        float d2 = d.x * d.x + d.y * d.y + zero * zero;
        if (d2 > r2) {
            return true;
        }
        float acc = 0.0f;
        for (int index = 1; index < count; ++index) {
            WaypointSlot a;
            WaypointSlot b;
            a.v.CopyXYZ(path->GetWaypoint(index - 1));
            b.v.CopyXYZ(path->GetWaypoint(index));
            AlignedVec4 e;
            _mm_store_ps(&e.x, _mm_sub_ps(_mm_load_ps(&b.v.x), _mm_load_ps(&a.v.x)));
            float t = e.x * e.x + e.y * e.y + zero * zero;
            acc = t + acc;
            if (acc > r2) {
                return true;
            }
        }
    }
    return false;
}
