#include "MovementPath.h"  // verified class header (tools/adopt.py)
class MovementPath;

namespace MovementPath_decl {}



class MovementController {
public:
    char pad0[0x10];
    MovementPath* path;
    void* GetNextWaypoint(void* out);
};

// FUNCTION: 0x00A62FF0
void* MovementController::GetNextWaypoint(void* out)
{
    int index = path->NextWaypoint();
    path->GetWaypoint(out, index);
    return out;
}
