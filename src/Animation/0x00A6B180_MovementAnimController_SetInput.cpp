#include <xmmintrin.h>

struct MovementInput {
    __m128 vecs[5];
    float remainingDistance;
    float speed;
    float targetSpeed;
};

class MovementAnimController {
public:
    char pad0[0x80];
    __m128 previousInput[5];
    float previousRemainingDistance;
    float previousSpeed;
    float previousTargetSpeed;
    char pad1[0xe0 - 0xdc];
    __m128 input[5];
    float remainingDistance;
    float speed;
    float targetSpeed;
    void SetInput(const MovementInput* in);
};

// FUNCTION: 0x00A6B180
void MovementAnimController::SetInput(const MovementInput* in)
{
    for (int i = 0; i < 3; ++i)
        previousInput[i] = input[i];
    for (int i = 3; i < 5; ++i)
        previousInput[i] = input[i];
    previousSpeed = speed;
    previousTargetSpeed = targetSpeed;
    previousRemainingDistance = remainingDistance;
    for (int i = 0; i < 5; ++i)
        input[i] = in->vecs[i];
    speed = in->speed;
    targetSpeed = in->targetSpeed;
    remainingDistance = in->remainingDistance;
}
