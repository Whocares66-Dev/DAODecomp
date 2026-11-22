// Candidate for 0x00A64350 MovementController::FollowPath.
#include <xmmintrin.h>
// Supplement the shared Vector3's missing static operation without replacing its
// layout or duplicating the class declaration. Scope the supplement to this include.
#define Magnitude(vector) Magnitude(vector); static Vector3* Normalized(Vector3* out, const Vector3* v)
#include "MovementAnimController.h"  // verified class header (tools/adopt.py)
#undef Magnitude

struct __declspec(align(16)) MoveFrame {
    Math::Vector4f position, direction, groundNormal;
    int speed;
    int unk34;
};

class __declspec(align(16)) MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    bool visible;
    char pad1[0x80 - 0x75];
    Math::Vector4f movementDirection;
    char pad2[0xb0 - 0x90];
    Math::Vector4f groundNormal;
    char pad3[0xd8 - 0xc0];
    float slopeFactor;
    char pad_slope[4];
    float speed;
    char pad_speed[4];
    float distanceLeft;
    char pad4[4];
    int state;
    char pad_state[4];
    bool hasMoveTarget;
    bool combatSpeed;

    float DistanceToEnd(MoveFrame* p);
    void UpdateSpeed(int steps, float dist);
    float StepLength(int steps);
    float SlopeFactor(float step, float* v);
    bool AdvanceAlongPath(int a, float b, Math::Vector4f* c, Math::Vector4f* d);
    void SetState(int state);
    void SetDesiredFacing(float* dir);
    void* DirectionToTarget(void* out, void* input);
    void TurnTowardMovement(MoveFrame* p);
    float StopClipTravelLeft();
    void FollowPath(MoveFrame* p);
};


__declspec(noinline) float MovementController::StepLength(int steps) { return speed * (float)steps * (double)0.001f; }

extern const double DAT_00b596d8;
__declspec(noinline) float MovementController::SlopeFactor(float speed, float* v)
{
    slopeFactor = 1.0f;
    if (state == 2 && !combatSpeed) {
        float d = ((float&)groundNormal.y) * v[1] + ((float&)groundNormal.x) * v[0] + groundNormal.z * v[2];
        float fVar1 = -d * DAT_00b596d8;
        if (fVar1 > 0.0) { double t = 1.0f - fVar1; slopeFactor = t > 0.0 ? t : 0.0; }
    }
    return speed * slopeFactor;
}

// FUNCTION: 0x00A64350
void MovementController::FollowPath(MoveFrame* p)
{
    struct __declspec(align(16)) { union { double dd; float step; }; int unused; float stop; Math::Vector4f b, a; } frame;
    (volatile float&)frame.stop = DistanceToEnd(p);
    double distance = frame.stop;
    distanceLeft = (float)distance;
    frame.stop = 0.0f;
    if (visible) {
        frame.dd = distance;
        if (animationController->StopTriggerGuard() < frame.dd) {
            frame.stop = StopClipTravelLeft();
        }
    }
    UpdateSpeed(p->speed, distanceLeft);
    frame.step = StepLength(p->speed);
    if (distanceLeft < frame.stop + 9.999999974752427e-07) {
        SetState(3);
    }
    if (distanceLeft > 0.0f) {
        ((float&)frame.a.x)=((float&)p->position.x); ((float&)frame.a.y)=((float&)p->position.y); frame.a.z=p->position.z;
        ((float&)frame.b.x)=((float&)p->direction.x); ((float&)frame.b.y)=((float&)p->direction.y); frame.b.z=p->direction.z;
        *(__m128*)&groundNormal = *(__m128*)&p->groundNormal;
        frame.step = SlopeFactor(frame.step, &((float&)frame.b.x));
        bool moving = AdvanceAlongPath(p->unk34, frame.step, &frame.a, &frame.b);
        *(__m128*)&p->position = *(__m128*)&frame.a;
        _mm_store_ps((float*)&movementDirection, _mm_load_ps((float*)Vector3::Normalized((Vector3*)&frame.a, (const Vector3*)&frame.b)));
        if (hasMoveTarget) {
            DirectionToTarget(&frame.a, p);
            SetDesiredFacing((float*)&frame.a);
        } else {
            SetDesiredFacing((float*)&frame.b);
        }
        if (moving) {
            SetState(3);
        }
    }
    TurnTowardMovement(p);
}

