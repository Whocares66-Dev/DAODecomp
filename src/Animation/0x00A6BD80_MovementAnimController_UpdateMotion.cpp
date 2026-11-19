class AnimBase {
public:
    int GetAnimationTimeById(int animId);
};

class LeanController;

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    LeanController* lean;
    char pad1[0x40 - 0x18];
    unsigned int moveFlags;
    unsigned int previousMoveFlags;
    char pad2[0x54 - 0x48];
    int mode;
    char pad3[0x5C - 0x58];
    int transitionClip;
    int nextStopClip;
    char pad4[0xD8 - 0x64];
    float previousTargetSpeed;
    char pad5[0x138 - 0xDC];
    float targetSpeed;

    void ComputeMotionClass();
    bool IsRunSpeed(float speed) const;
    void SetMode(int mode, unsigned int offset);
    void UpdateMotion(int dt);
};

bool MovementAnimController::IsRunSpeed(float speed) const { return speed > 0.0f; }

// FUNCTION: 0x00A6BD80
void MovementAnimController::UpdateMotion(int dt)
{
    ComputeMotionClass();
    unsigned char a = (unsigned char)(previousMoveFlags >> 1);
    unsigned char b = (unsigned char)(moveFlags >> 1);
    if (((a ^ b) & 1) != 0) {
        nextStopClip = 0;
    }
    int m = mode;
    if (m == 1 || m == 0x10 || m == 8) {
        SetMode(4, 0);
        return;
    }
    if (m == 4) {
        int t = animBase->GetAnimationTimeById(transitionClip);
        if (t < 0xfa) {
            if (!IsRunSpeed(previousTargetSpeed) && IsRunSpeed(targetSpeed)) {
                SetMode(4, 0);
            }
        }
    }
}
