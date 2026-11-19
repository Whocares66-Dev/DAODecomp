namespace Pathfinding {
class Path {
public:
    bool active;
    void RemoveWaypoints(int index, int count);
};
}

class MovementPath {
public:
    char pad0[0x14];
    Pathfinding::Path* path;
    int holdState;
    void SetNextWaypoint(int index);
    void Cancel();
};

// FUNCTION: 0x00A62960
void MovementPath::Cancel()
{
    if (holdState == 2 && path->active) {
        path->RemoveWaypoints(0, 2);
        SetNextWaypoint(0);
        holdState = 0;
    }
}
