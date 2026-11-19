class MovementAnimController {
public:
    bool OnAnimEvent(int event);
};

class MovementController {
public:
    int pad0[0x1c];
    MovementAnimController* animationController;
    bool visible;
    bool OnAnimEvent(int event);
};

// FUNCTION: 0x00A631F0
bool MovementController::OnAnimEvent(int event)
{
    bool handled = false;
    if (visible) {
        handled = animationController->OnAnimEvent(event);
    }
    return handled;
}
