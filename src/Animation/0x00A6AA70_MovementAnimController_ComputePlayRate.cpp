#include <math.h>

class MovementAnimController {
public:
    char pad0[0x20];
    float animSpeeds[4];
    float gameSpeeds[3];
    char pad1[0x48 - 0x3C];
    float playRateMultiplier;
    char pad2[0x6C - 0x4C];
    bool combat;
    char pad3[0x6F - 0x6D];
    bool strafing;

    float ComputePlayRate(float speed);
};

// FUNCTION: 0x00A6AA70
float MovementAnimController::ComputePlayRate(float speed)
{
    float fVar1;
    float fVar2;
    float local_8;
    float local_4;
    float ratio;
    if (combat) {
        if (strafing) {
            fVar1 = animSpeeds[2];
        } else {
            fVar1 = animSpeeds[3];
        }
        local_8 = fVar1;
        fVar2 = gameSpeeds[2];
        local_4 = fVar2;
    } else {
        local_8 = animSpeeds[0];
        fVar1 = animSpeeds[1];
        local_4 = gameSpeeds[0];
        fVar2 = gameSpeeds[1];
    }
    float r1 = speed / fVar1;
    ratio = r1;
    if (fabs(fVar2 - local_4) > 0.000001f) {
        if (fVar2 - 0.000001f < speed) {
            ratio = r1;
        } else if (speed < local_4 - 0.000001f) {
            ratio = speed / local_8;
        } else {
            float ll = local_4 / local_8;
            float q = fVar2 / fVar1;
            float t = (speed - local_4) / (fVar2 - local_4);
            ratio = ll + t * (q - ll);
        }
    }
    float result = playRateMultiplier * ratio;
    return result;
}
