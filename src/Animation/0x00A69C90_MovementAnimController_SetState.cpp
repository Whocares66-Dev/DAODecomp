// Candidate for 0x00A69C90 MovementAnimController::SetState.

class MovementAnimController {
public:
    char pad0[0x70];
    bool active;
    char pad1[0xdc - 0x71];
    int previousState;
    char pad2[0x13c - 0xe0];
    int state;
    void SetState(int state);
};

// FUNCTION: 0x00A69C90
void MovementAnimController::SetState(int state)
{
    previousState = this->state;
    this->state = state;
    if (state != 0) {
        active = true;
    }
}
