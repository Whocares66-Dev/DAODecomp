// Candidate for 0x00A6BF70 MovementAnimController::EndTransition.

class MovementAnimController {
public:
    char pad0[0x54];
    int mode;
    void SetMode(int a, int b);
    void EndTransition();
};

// FUNCTION: 0x00A6BF70
void MovementAnimController::EndTransition()
{
    switch (mode) {
    case 4:
        SetMode(2, 0);
        break;
    case 8:
    case 0x10:
        SetMode(1, 0);
        break;
    }
}
