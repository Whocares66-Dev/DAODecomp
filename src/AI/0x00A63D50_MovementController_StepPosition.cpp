// Candidate for 0x00A63D50 MovementController::StepPosition.
#include <xmmintrin.h>

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

struct MoveFrame {
    Math::Vector4f position;
    char pad0[0x10];
    Math::Vector4f groundNormal;
    int speed;
};

class MovementController {
public:
    char pad0[0x80];
    Math::Vector4f movementDirection;
    char pad1[0xb0 - 0x90];
    Math::Vector4f groundNormal;
    char pad2[0xf8 - 0xc0];
    bool hasMoveTarget;
    void UpdateSpeed(int speed, float dt);
    float StepLength(int steps);
    float SlopeFactor(float f, float* dir);
    void SetDesiredFacing(float* dir);
    void TurnTowardMovement(void* frame);
    void* DirectionToTarget(void* out, void* input);
    void StepPosition(MoveFrame* frame);
};

__declspec(noinline) float MovementController::StepLength(int steps) { return 0.0f; }
__declspec(noinline) float MovementController::SlopeFactor(float f, float* dir) { __m128 v = _mm_load_ps(dir); _mm_store_ps(dir, v); return f; }

// FUNCTION: 0x00A63D50
void MovementController::StepPosition(MoveFrame* frame)
{
    Math::Vector4f* dir = &movementDirection;
    Math::Vector4f delta;
    UpdateSpeed(frame->speed, -1.0f);
    float steps = StepLength(frame->speed);
    _mm_store_ps((float*)&groundNormal, _mm_load_ps((float*)&frame->groundNormal));
    float factor = SlopeFactor(steps, &dir->x);
    __m128 pos = *(__m128*)&frame->position;
    delta.x = dir->x * factor;
    delta.y = dir->y * factor;
    delta.z = dir->z * factor;
    *(__m128*)&frame->position = _mm_add_ps(pos, *(__m128*)&delta);
    if (hasMoveTarget) {
        DirectionToTarget(&delta, frame);
        SetDesiredFacing(&delta.x);
    }
    TurnTowardMovement(frame);
}
