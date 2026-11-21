// Candidate for 0x00A62FD0 MovementController::GetWaypoint.

#include "MovementPath.h"  // verified class header (tools/adopt.py)


class MovementController {
public:
    char pad0[0x10];
    MovementPath* path;
    void* GetWaypoint(void* out, int index);
};

// FUNCTION: 0x00A62FD0
void* MovementController::GetWaypoint(void* out, int index)
{
    path->GetWaypoint(out, index);
    return out;
}
