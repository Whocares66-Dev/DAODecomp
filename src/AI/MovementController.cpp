#include "MovementController.h"
#include "MovementParameters.h"  // verified class header (tools/adopt.py)
#include "MovementAnimController.h"  // verified class header (tools/adopt.py)
#include "MovementPath.h"  // verified class header (tools/adopt.py)

// From src/AI/0x00A63020_MovementController_MovementController.cpp
// FUNCTION: 0x00A63020
MovementController::~MovementController()
{
    MovementPath* p = primaryPath;
    if (p != 0) {
        p->Free();
        ::operator delete(p);
        primaryPath = 0;
    }
    MovementPath* a = alternatePath;
    if (a != 0) {
        a->Free();
        ::operator delete(a);
        alternatePath = 0;
    }
    MovementAnimController* c = animationController;
    if (c != 0) {
        delete c;
        animationController = 0;
    }
}

// From src/AI/0x00A630E0_MovementController_IsMoving.cpp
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
