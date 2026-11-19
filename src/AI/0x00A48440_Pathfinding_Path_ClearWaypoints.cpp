namespace std {
template <class T>
class vector {
public:
    int pad[4];
    void _Tidy(bool freeBuffer);
};
}

namespace Pathfinding {
class PathFollower {
public:
    int unk0;
    int unk4;
    float moverRadius;
    void Reset();
};

void PathFollower::Reset()
{
    unk0 = -1;
    moverRadius = 0.0f;
    unk4 = -1;
}

class Path {
public:
    char pad0[0x70];
    std::vector<int> waypoints;      // +0x70
    void* waypointExtra;             // +0x80
    void ClearWaypoints();
};
}

// FUNCTION: 0x00A48440
void Pathfinding::Path::ClearWaypoints()
{
    ((Pathfinding::PathFollower*)waypointExtra)->Reset();
    waypoints._Tidy(false);
}
