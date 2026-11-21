#include "MovementPath.h"  // verified class header (tools/adopt.py)


class MovementController {
public:
    void SetState(int state);
};

class CCCreature {
public:
    int pad0[0xA30 / 4];
    MovementController movementController;  // 0xA30
    MovementPath* Movement();
    void DropWalk();
};

// FUNCTION: 0x006A2A20
void CCCreature::DropWalk()
{
    Movement()->Clear();
    movementController.SetState(0);
}
