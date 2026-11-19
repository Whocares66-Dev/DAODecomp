// Candidate for 0x00A6B760 MovementAnimController::OnEnterStopMode.

class MovementAnimController {
public:
    char pad0[0x50];
    float blend;
    void EnterStop();
    void OnEnterStopMode(int param);
};

// FUNCTION: 0x00A6B760
void MovementAnimController::OnEnterStopMode(int param)
{
    switch (param) {
    case 2:
    case 4:
        blend = 4.0f;
        EnterStop();
        break;
    }
}
