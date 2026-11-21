#include "MovementParameters.h"  // verified class header (tools/adopt.py)
namespace Pathfinding { class World; }



class MovementPath {
public:
    char pad0[0x0c];
    Pathfinding::World* world;
    char pad1[0xa0 - 0x10];
    Pathfinding::World* GetWorld() { return world; }
    MovementPath(Pathfinding::World* w, MovementParameters* p);
};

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
        alternatePath = new MovementPath(primaryPath->GetWorld(), &parameters);
    }
    path = alternatePath;
    alternateInUse = true;
}
