namespace Pathfinding {

struct Vector3 {
    float x;
    float y;
    float z;
};

class Path {
public:
    void AddWaypoint(const Vector3& point);
};

}

class MovementPath {
public:
    int pad0[5];
    Pathfinding::Path* path;
    void AddWaypoint(const Pathfinding::Vector3& point);
};

// FUNCTION: 0x00A62B90
void MovementPath::AddWaypoint(const Pathfinding::Vector3& point)
{
    Pathfinding::Vector3 local;
    local.x = point.x;
    local.y = point.y;
    local.z = point.z;
    path->AddWaypoint(local);
}
