// Candidate for 0x00A6BF00 MovementAnimController::Update.

class MovementAnimController {
public:
    char pad0[0x40];
    unsigned int moveFlags;
    unsigned int previousMoveFlags;
    char pad1[0x54 - 0x48];
    int mode;
    char pad2[0x6F - 0x58];
    bool strafing;
    char pad3[0xDC - 0x70];
    int previousState;
    char pad4[0x13C - 0xE0];
    int state;
    unsigned int ComputeMoveFlags(int dt);
    void UpdateNoMotion();
    void UpdateMotion(int dt);
    void UpdateMotionWeights(int dt);
    void UpdateStrafeWeights(int dt);
    void Update(int dt);
};

// FUNCTION: 0x00A6BF00
void MovementAnimController::Update(int dt)
{
    if (state == 0 || state == 3) {
        moveFlags = 0;
    } else {
        moveFlags = ComputeMoveFlags(dt);
    }
    if ((moveFlags & 0x33) == 0) {
        UpdateNoMotion();
    } else {
        UpdateMotion(dt);
        if (mode == 2) {
            if (strafing) {
                UpdateStrafeWeights(dt);
            } else {
                UpdateMotionWeights(dt);
            }
        }
    }
    previousMoveFlags = moveFlags;
    previousState = state;
}
