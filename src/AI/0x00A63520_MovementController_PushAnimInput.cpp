#include <xmmintrin.h>
#include "MovementAnimController.h"

__declspec(align(16)) struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    bool visible;
    char pad1[0x80 - 0x75];
    Vector4f movementDirection;
    Vector4f desiredFacing;
    Vector4f facing;
    Vector4f groundNormal;
    char pad2[0xd8 - 0xc0];
    float slopeFactor;
    char pad3[4];
    float speed;
    float targetSpeed;
    float distanceLeft;
    char pad4[0xf8 - 0xec];
    bool hasMoveTarget;
    void PushAnimInput(void* position);
};

// FUNCTION: 0x00A63520
void MovementController::PushAnimInput(void* position)
{
    if (!visible) {
        return;
    }
    __declspec(align(16)) int inputStorage[sizeof(MovementInput) / sizeof(int)];
    MovementInput& in = *(MovementInput*)inputStorage;
    float scale = speed * slopeFactor;
    *(__m128*)&in.vecs[0] = *(__m128*)position;
    *(__m128*)&in.vecs[1] = *(__m128*)&movementDirection;
    *(__m128*)&in.vecs[2] = *(__m128*)&desiredFacing;
    *(__m128*)&in.vecs[3] = *(__m128*)&facing;
    in.speed = scale;
    in.targetSpeed = targetSpeed;
    in.remainingDistance = distanceLeft;
    *(int*)((char*)&in + 0x5c) = 0;
    *(__m128*)&in.vecs[4] = *(__m128*)&groundNormal;
    animationController->SetInput(&in);
    bool moveTarget = hasMoveTarget;
    MovementAnimController* controller = animationController;
    controller->data.strafing = controller->data.combat ? moveTarget : false;
}
