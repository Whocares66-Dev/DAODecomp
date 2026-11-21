#include "MovementPath.h"  // verified class header (tools/adopt.py)


class MovementController {
public:
    char pad0[0x10];
    MovementPath* path;
    MovementPath* primaryPath;
    MovementPath* alternatePath;
    bool alternateInUse;
    void AdoptAlternatePath();
};

// FUNCTION: 0x00A63210
void MovementController::AdoptAlternatePath()
{
    path = alternatePath;
    primaryPath->Free();
    primaryPath->Reset();
    alternatePath = primaryPath;
    alternateInUse = false;
    primaryPath = path;
}
