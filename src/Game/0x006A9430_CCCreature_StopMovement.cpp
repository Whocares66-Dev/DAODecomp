// Candidate for 0x006A9430 CCCreature::StopMovement. Check: python tools/daocheck.py <this file>

#include "MovementPath.h"  // verified class header (tools/adopt.py)


class MovementController {
public:
    int pad0[0x10 / 4];
    MovementPath* path;     // 0xA40 in CCCreature
    void RequestStop();
};

class CCCreature {
public:
    int pad0[0xA30 / 4];
    MovementController movementController;   // 0xA30 (0x100 bytes)
    void StopMovement(bool setStopping);
    void PlaceObstacle();
};

// FUNCTION: 0x006A9430
void CCCreature::StopMovement(bool setStopping)
{
    MovementController* ctl = &movementController;
    ctl->path->Clear();
    if (setStopping) {
        ctl->RequestStop();
    }
    PlaceObstacle();
}
