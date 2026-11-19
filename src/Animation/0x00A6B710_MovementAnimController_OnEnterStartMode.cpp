// Candidate for 0x00A6B710 MovementAnimController::OnEnterStartMode.

class MovementAnimController {
public:
    char pad0[0x50];
    float blend;
    char pad1[0x60 - 0x54];
    int nextStopClip;
    float leafStartOffset;
    void EnterStart();
    void OnEnterStartMode(int param);
};

// FUNCTION: 0x00A6B710
void MovementAnimController::OnEnterStartMode(int param)
{
    leafStartOffset = 0.0f;
    nextStopClip = 0;
    switch (param) {
    case 1:
    case 4:
    case 8:
    case 0x10:
        blend = 4.0f;
        EnterStart();
        break;
    }
}
