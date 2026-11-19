#include <xmmintrin.h>

namespace Pathfinding {

struct Vector3 {
    float x;
    float y;
    float z;
    void* CopyXYZ(void* src);
};

class Path {
public:
    char pad0[0x74];
    Vector3* waypointsFirst;
    Vector3* waypointsLast;
    char pad1[0x88 - 0x7c];
    int nextIndex;
    void* GetWaypoint(int index);
};

}

__declspec(align(16)) struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

class MovementPath {
public:
    char pad0[0x14];
    Pathfinding::Path* path;
    int holdState;
    char pad1[0x20 - 0x1c];
    Vec4 heldWaypoint;
    void HoldAtWaypoint();
};

// FUNCTION: 0x00A62BC0
void MovementPath::HoldAtWaypoint()
{
    Pathfinding::Path* p = path;
    if (p->waypointsFirst != 0 && (p->waypointsLast - p->waypointsFirst) > 0) {
        int index = p->nextIndex;
        void* src = p->GetWaypoint(index);
        Vec4 local;
        ((Pathfinding::Vector3*)&local)->CopyXYZ(src);
        *(__m128*)&heldWaypoint = *(__m128*)&local;
        holdState = 1;
        return;
    }
    holdState = 0;
}
