#include "MovementPath.h"  // verified class header (tools/adopt.py)
static __forceinline Pathfinding::World* GetWorld(MovementPath* path)
{
    return path->world;
}

class MovementController {
public:
    char pad0[0x10];
    MovementPath* path;
    MovementPath* primaryPath;
    MovementPath* alternatePath;
    bool alternateInUse;
    char pad1[0x20 - 0x1d];
    MovementParameters parameters;
    void CreateAlternatePath();
};

// FUNCTION: 0x00A63240
void MovementController::CreateAlternatePath()
{
    if (alternatePath == 0) {
        alternatePath = new MovementPath(GetWorld(primaryPath), &parameters);
    }
    path = alternatePath;
    alternateInUse = true;
}
