// Candidate for 0x00A6A7E0 MovementAnimController::ComputeMotionClass.

class MovementAnimController {
public:
    char pad0[0x30];
    float gameSpeeds[3];
    char pad1[0x40 - 0x3C];
    unsigned int moveFlags;
    char pad2[0x58 - 0x44];
    int motionClass;
    char pad3[0x6c - 0x5C];
    bool combat;
    char pad4[0x134 - 0x6D];
    float speed;
    float ComputeRunBlend(float speed);
    void ComputeMotionClass();
};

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

// FUNCTION: 0x00A6A7E0
void MovementAnimController::ComputeMotionClass()
{
    unsigned char f = (unsigned char)(moveFlags >> 1);
    if (f & 1) {
        motionClass = 3;
        return;
    }
    if (*(unsigned char*)&moveFlags & 1) {
        float blend = ComputeRunBlend(speed);
        if (blend > 0.5f) {
            motionClass = 1;
        } else {
            motionClass = 2;
        }
        return;
    }
    motionClass = 0;
}
