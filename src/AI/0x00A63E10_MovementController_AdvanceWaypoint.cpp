struct WaypointList {
    int unk0;
    int first;
    int last;
};

class MovementPathPlan {
public:
    char pad0[0x70];
    WaypointList waypoints;
};

class MovementPath {
public:
    int state;
    char pad0[0x14 - 4];
    MovementPathPlan* primaryPath;
    int NextWaypoint();
    void SetNextWaypoint(int index);
};

class MovementController {
public:
    char pad0[0x10];
    MovementPath* path;
    bool AdvanceWaypoint();
};

// FUNCTION: 0x00A63E10
bool MovementController::AdvanceWaypoint()
{
    WaypointList* w = &path->primaryPath->waypoints;
    int first = w->first;
    int count;
    if (first == 0) {
        count = first;
    } else {
        count = (w->last - first) / 12;
    }
    bool result = true;
    if (count <= 0) {
        result = false;
    } else if (path->NextWaypoint() < count - 1) {
        path->SetNextWaypoint(path->NextWaypoint() + 1);
    } else {
        result = false;
    }
    if (path->state == 1) {
        path->state = 2;
    }
    return result;
}
