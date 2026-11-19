struct Vector3 {
    float x, y, z;
    static void* Zero();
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
    void* GetWaypoint(int index);
};
}

// FUNCTION: 0x00A47620
void* Pathfinding::Path::GetWaypoint(int index)
{
    if (index >= 0 && index < waypoints.Count())
        return waypoints.At((unsigned int)index);
    return Vector3::Zero();
}
