// Candidate for 0x00A63AF0 MovementController::HardStop.

#include "MovementAnimController.h"  // verified class header (tools/adopt.py)


class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    char pad1[0xf0 - 0x74];
    int state;
    void SetState(int state);
    void HardStop();
};

// FUNCTION: 0x00A63AF0
void MovementController::HardStop()
{
    if (state != 0) {
        SetState(0);
    }
    if (animationController != 0) {
        animationController->HardStop();
    }
}
