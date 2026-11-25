#include "MovementPath.h"  // verified class header (tools/adopt.py)
class MovementController {
public:
    char pad0[0x10];
    MovementPath* path;
    bool AdvanceWaypoint();
};

// FUNCTION: 0x00A63E10
bool MovementController::AdvanceWaypoint()
{
    ECBase::ECDynArray< ::Vector3>* w = &path->path->waypoints;
    int first = (int)w->RawFirst();
    int count;
    if (first == 0) {
        count = first;
    } else {
        count = ((int)w->RawLast() - first) / 12;
    }
    bool result = true;
    if (count <= 0) {
        result = false;
    } else if (path->NextWaypoint() < count - 1) {
        path->SetNextWaypoint(path->NextWaypoint() + 1);
    } else {
        result = false;
    }
    if (path->inTheWayState == 1) {
        path->inTheWayState = 2;
    }
    return result;
}

