// Candidate for 0x00A630E0 MovementController::IsMoving. Check: python tools/daocheck.py <this file>

class MovementAnimController {
public:
    char pad0[0x70];
    unsigned char unk70;
};

class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    bool visible;
    bool enabled;
    bool stateNotIdle;
    unsigned char IsMoving();
};

// FUNCTION: 0x00A630E0
unsigned char MovementController::IsMoving()
{
    if (!enabled) {
        return 0;
    }
    MovementAnimController* a = animationController;
    unsigned char al = stateNotIdle;
    if (a != 0 && visible) {
        al |= a->unk70;
    }
    return al;
}
