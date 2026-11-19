// Candidate for 0x006A95D0 MovementController::GetPathPointCount.

struct Vector3 {
    float x;
    float y;
    float z;
};

struct WaypointList {
    void* unk0;
    Vector3* first;
    Vector3* last;
};

class MovementPathPlan {
public:
    char pad0[0x70];
    WaypointList waypoints;
};

class MovementPathData {
public:
    char pad0[0x14];
    MovementPathPlan* primaryPath;
};

class MovementController {
public:
    char pad0[0x10];
    MovementPathData* path;
    int GetPathPointCount();
};

// FUNCTION: 0x006A95D0
int MovementController::GetPathPointCount()
{
    MovementPathPlan* p = path->primaryPath;
    WaypointList* w = &p->waypoints;
    if (w->first == 0) {
        return 0;
    }
    return ((int)w->last - (int)w->first) / 12;
}
