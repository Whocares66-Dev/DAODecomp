#include "MovementAnimController.h"

class MovementController {
public:
    int pad0[0x1c];
    MovementAnimController* animationController;
    bool visible;
    bool OnAnimEvent(AnimEvent* event);
};

// FUNCTION: 0x00A631F0
bool MovementController::OnAnimEvent(AnimEvent* event)
{
    bool handled = false;
    if (visible) {
        handled = animationController->OnAnimEvent(event);
    }
    return handled;
}
