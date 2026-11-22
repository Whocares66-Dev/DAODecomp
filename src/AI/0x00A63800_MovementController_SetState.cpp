#include "MovementAnimController.h"  // verified class header (tools/adopt.py)


class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    char pad1[0x76 - 0x74];
    bool stateNotIdle;
    char pad2[0xe0 - 0x77];
    float speed;
    float targetSpeed;
    char pad3[0xf0 - 0xe8];
    int state;
    bool driven;
    char pad4[0xf6 - 0xf5];
    bool unkF6;
    void ClearMoveTarget();
    void SetState(int state);
};

// FUNCTION: 0x00A63800
void MovementController::SetState(int state)
{
    if (state != this->state) {
        MovementAnimController* a = animationController;
        this->state = state;
        if (a != 0) {
            a->SetState(state);
        }
        int s = this->state;
        stateNotIdle = s != 0;
        switch (s) {
        case 0:
            ClearMoveTarget();
            unkF6 = false;
            speed = 0.0f;
            driven = false;
            targetSpeed = 0.0f;
            return;
        case 3:
            unkF6 = false;
            targetSpeed = 0.0f;
            return;
        case 1:
        case 4:
            unkF6 = false;
            return;
        case 2:
            unkF6 = true;
            break;
        }
    }
}
