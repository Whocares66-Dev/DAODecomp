// Candidate for 0x00A6B780 MovementAnimController::OnEnterTurnMode.

class MovementAnimController {
public:
    char pad0[0x50];
    float blend;
    void EnterTurnInPlace();
    void OnEnterTurnMode(int mode);
};

// FUNCTION: 0x00A6B780
void MovementAnimController::OnEnterTurnMode(int mode)
{
    switch (mode) {
    case 1:
    case 0x10:
        blend = 4.0f;
        EnterTurnInPlace();
        break;
    }
}
