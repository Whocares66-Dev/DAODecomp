class MovementAnimController {
public:
    virtual void Release(int flags);
};

class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    bool visible;
    void ReleaseAnimController();
};

// FUNCTION: 0x00A630C0
void MovementController::ReleaseAnimController()
{
    if (animationController != 0) {
        animationController->Release(1);
        animationController = 0;
    }
    visible = false;
}
