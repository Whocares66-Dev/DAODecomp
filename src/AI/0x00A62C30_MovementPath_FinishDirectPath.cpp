namespace Pathfinding {
struct Vector3 {
    float x;
    float y;
    float z;
};

struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

class Path {
public:
    char pad0[0x74];
    Vector3* first;
    Vector3* last;
    void RemoveWaypoints(int index, int count);
};
}

class MovementPath {
public:
    char pad0[0x14];
    Pathfinding::Path* path;
    int holdState;
    char pad1[0x20 - 0x1c];
    Pathfinding::Vector4f heldWaypoint;
    void AddWaypoint(const Pathfinding::Vector3& point);
    void SetNextWaypoint(int index);
    void FinishDirectPath();
};

// FUNCTION: 0x00A62C30
void MovementPath::FinishDirectPath()
{
    if (holdState == 1) {
        Pathfinding::Path* p = path;
        Pathfinding::Vector3* f = p->first;
        int count = (int)f;
        if (f != 0) {
            count = ((int)p->last - (int)f) / 12;
        }
        p->RemoveWaypoints(0, count);
        AddWaypoint(reinterpret_cast<const Pathfinding::Vector3&>(heldWaypoint));
        AddWaypoint(reinterpret_cast<const Pathfinding::Vector3&>(heldWaypoint));
        SetNextWaypoint(1);
        holdState = 2;
    }
}
