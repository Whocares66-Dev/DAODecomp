// Candidate for 0x00A6BE10 MovementAnimController::HardStop.

class MovementAnimController {
public:
    char pad0[0x54];
    int mode;
    void SetMode(int a, int b);
    void ZeroTreeWeights();
    void StopLeafClips();
    void HardStop();
};

// FUNCTION: 0x00A6BE10
void MovementAnimController::HardStop()
{
    if (mode != 1) {
        SetMode(1, 0);
    }
    ZeroTreeWeights();
    StopLeafClips();
}
