// Candidate for 0x00A63100 MovementController::StepLength.

class MovementController {
public:
    char pad0[0xe0];
    float speed;
    float StepLength(int steps);
};

// FUNCTION: 0x00A63100
float MovementController::StepLength(int steps)
{
    return speed * (float)steps * (double)0.001f;
}
