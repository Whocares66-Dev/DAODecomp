#include <xmmintrin.h>

__declspec(align(16)) struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

struct MovementInput {
    Vector4f position;
    Vector4f movementDirection;
    Vector4f desiredFacing;
    Vector4f facing;
    Vector4f groundNormal;
    float distanceLeft;
    float speedScale;
    float targetSpeed;
    int zero;
};

class MovementAnimController {
public:
    char pad0[0x6c];
    bool unk6C;
    bool unk6D;
    bool unk6E;
    bool unk6F;
    void SetInput(const MovementInput* in);
    // inline in the original: the argument is read before animationController
    void SetHasMoveTarget(bool b) { unk6F = unk6C ? b : false; }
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
    MovementInput in;
    float scale = speed * slopeFactor;
    *(__m128*)&in.position = *(__m128*)position;
    *(__m128*)&in.movementDirection = *(__m128*)&movementDirection;
    *(__m128*)&in.desiredFacing = *(__m128*)&desiredFacing;
    *(__m128*)&in.facing = *(__m128*)&facing;
    in.speedScale = scale;
    in.targetSpeed = targetSpeed;
    in.distanceLeft = distanceLeft;
    in.zero = 0;
    *(__m128*)&in.groundNormal = *(__m128*)&groundNormal;
    animationController->SetInput(&in);
    animationController->SetHasMoveTarget(hasMoveTarget);
}
