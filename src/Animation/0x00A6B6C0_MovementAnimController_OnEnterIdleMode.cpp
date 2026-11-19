// Candidate for 0x00A6B6C0 MovementAnimController::OnEnterIdleMode.

class MovementAnimController {
public:
    char pad0[0x50];
    float blend;
    char pad1[0xdc - 0x54];
    void EnterIdle();
    void ClearTransition();
    void OnEnterIdleMode(int oldMode);
};

// FUNCTION: 0x00A6B6C0
void MovementAnimController::OnEnterIdleMode(int oldMode)
{
    switch (oldMode) {
    case 2:
    case 4:
    case 8:
    case 0x10:
        blend = 4.0f;
        EnterIdle();
    }
    ClearTransition();
}
