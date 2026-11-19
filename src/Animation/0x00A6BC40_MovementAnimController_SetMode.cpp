// Candidate for 0x00A6BC40 MovementAnimController::SetMode.

class MovementAnimController {
public:
    char pad0[0x54];
    int mode;
    void OnEnterIdleMode(int oldMode);
    void OnEnterMotionMode(int oldMode, unsigned int offset);
    void OnEnterStartMode(int param);
    void OnEnterStopMode(int param);
    void OnEnterTurnMode(int mode);
    void SetMode(int mode, unsigned int offset);
};

// FUNCTION: 0x00A6BC40
void MovementAnimController::SetMode(int mode, unsigned int offset)
{
    int oldMode = this->mode;
    this->mode = mode;
    switch (mode) {
    case 1:
        OnEnterIdleMode(oldMode);
        return;
    case 2:
        OnEnterMotionMode(oldMode, offset);
        return;
    case 4:
        OnEnterStartMode(oldMode);
        return;
    case 8:
        OnEnterStopMode(oldMode);
        return;
    case 0x10:
        OnEnterTurnMode(oldMode);
        return;
    }
}
