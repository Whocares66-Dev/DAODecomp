#include "MovementAnimController.h"  // verified class header (tools/adopt.py)


class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    bool visible;
    void PushAnimInput(void* position);
    void UpdateAnimController(void* param);
};

// FUNCTION: 0x00A63CE0
void MovementController::UpdateAnimController(void* param)
{
    PushAnimInput(param);
    if (visible) {
        animationController->Update(*(unsigned int*)((char*)param + 0x30));
    }
}
