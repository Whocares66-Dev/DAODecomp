// Candidate for 0x00A69B50 MovementAnimController::ComputeRunBlend.

class MovementAnimController {
public:
    char pad0[0x30];
    float gameSpeeds[3];
    char pad1[0x40 - 0x3C];
    unsigned int moveFlags;
    char pad2[0x6c - 0x44];
    bool combat;
    float ComputeRunBlend(float speed);
};

// FUNCTION: 0x00A69B50
float MovementAnimController::ComputeRunBlend(float speed)
{
    volatile float result = 0.0f;
    unsigned char f = (unsigned char)(moveFlags >> 1);
    if (f & 1) {
        return result;
    }
    if (combat) {
        result = 1.0f;
        return result;
    }
    if (speed > gameSpeeds[0]) {
        result = speed / gameSpeeds[1];
    }
    return result;
}
