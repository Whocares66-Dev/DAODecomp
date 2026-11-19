// Candidate for 0x006A05B0 CCCreature::ForwardAnimationEventToMovementController. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MovementController {
public:
    void OnAnimEvent(void* event);
};

class CCCreature {
public:
    int pad0[0xA30 / 4];      // 0x000 - 0xA2F
    MovementController movementController; // 0xA30
    void ForwardAnimationEventToMovementController(void* event);
};

// FUNCTION: 0x006A05B0
void CCCreature::ForwardAnimationEventToMovementController(void* event)
{
    movementController.OnAnimEvent(event);
}
