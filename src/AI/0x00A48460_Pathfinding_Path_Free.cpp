namespace std {
template<class T> struct vector {
    int pad[4];
    void _Tidy(bool freeBuffer);
};
}

namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace Pathfinding {
struct Vector3 {
    float x, y, z;
};

class PathFollower {
public:
    ~PathFollower();
};

class Path {
public:
    char pad0[0x70];
    std::vector<Vector3> waypoints;
    void* waypointExtra;
    Math::Vector4f* barredPosition;
    int nextIndex;
    void Free();
};
}

namespace ECMemory {
void __cdecl operator_delete(void *p);
}

// FUNCTION: 0x00A48460
void Pathfinding::Path::Free()
{
    nextIndex = 0;
    waypoints._Tidy(true);
    void* extra = waypointExtra;
    if (extra != 0) {
        ((PathFollower*)extra)->~PathFollower();
        ECMemory::operator_delete(extra);
        waypointExtra = 0;
    }
    if (barredPosition != 0) {
        ECMemory::operator_delete(barredPosition);
        barredPosition = 0;
    }
}
