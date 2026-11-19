// Candidate for 0x00A69C70 MovementAnimController::IsRunSpeed.

class MovementAnimController {
public:
    char pad0[0x34];
    float unk34;
    bool IsRunSpeed(float speed) const;
};

// FUNCTION: 0x00A69C70
bool MovementAnimController::IsRunSpeed(float speed) const {
    bool r = false;
    if (speed > unk34 - 0.000000999999997475242708)
        r = true;
    return r;
}
