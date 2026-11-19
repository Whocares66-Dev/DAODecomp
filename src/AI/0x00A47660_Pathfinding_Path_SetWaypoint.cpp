// Candidate for 0x00A47660 Pathfinding::Path::SetWaypoint.

struct Vector3 {
    float x, y, z;
};

namespace ECBase {
template <class T>
struct ECDynArray {
    int unk0;
    T* first;
    T* last;
    int Count() {
        if (first == 0)
            return 0;
        return ((int)last - (int)first) / 12;
    }
    void* At(unsigned int index);
};
}

namespace Pathfinding {
struct Path {
    char pad0[0x70];
    ECBase::ECDynArray<Vector3> waypoints;
    void SetWaypoint(float* value, int index);
};
}

// FUNCTION: 0x00A47660
void Pathfinding::Path::SetWaypoint(float* value, int index)
{
    if (index >= 0 && index < waypoints.Count()) {
        float* p = (float*)waypoints.At((unsigned int)index);
        p[0] = value[0];
        p[1] = value[1];
        p[2] = value[2];
    }
}
