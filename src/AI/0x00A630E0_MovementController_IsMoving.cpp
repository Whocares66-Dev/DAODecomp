// Candidate for 0x00A630E0 MovementController::IsMoving. Check: python tools/daocheck.py <this file>

#include "MovementController.h"
#include "MovementAnimController.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00A630E0
unsigned char MovementController::IsMoving()
{
    if (!enabled) {
        return 0;
    }
    MovementAnimController* a = animationController;
    unsigned char al = stateNotIdle;
    if (a != 0 && visible) {
        al |= a->data.active;
    }
    return al;
}
