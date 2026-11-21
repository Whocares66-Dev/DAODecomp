struct Vector3 {
    float x, y, z;
};

namespace std {
template <class T>
struct vector {
    void push_back(const T& v);
};
}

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
    void RemoveRange(int index, int count);
};
}

namespace Pathfinding {
struct Path {
    char pad0[0x70];
    ECBase::ECDynArray<Vector3> waypoints;
    void SetWaypointAndTruncate(float* value, int index);
};
}

// FUNCTION: 0x00A483A0
void Pathfinding::Path::SetWaypointAndTruncate(float* value, int index)
{
    if (index >= 0 && index < waypoints.Count()) {
        ECBase::ECDynArray<Vector3>* w = &waypoints;
        float* p = (float*)w->At((unsigned int)index);
        p[0] = value[0];
        p[1] = value[1];
        p[2] = value[2];
        w->RemoveRange(index + 1, w->Count());
        return;
    }
    ((std::vector<Vector3>*)&waypoints)->push_back(*(Vector3*)value);
}
