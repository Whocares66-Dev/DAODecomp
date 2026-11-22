#include "MovementAnimController.h"  // verified class header (tools/adopt.py)


class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    char pad1[0xf9 - 0x74];
    bool combatSpeed;
    void SetCombatSpeed(bool combat);
};

// FUNCTION: 0x00A631D0
void MovementController::SetCombatSpeed(bool combat)
{
    combatSpeed = combat;
    if (animationController != 0) {
        animationController->SetCombat(combat);
    }
}
