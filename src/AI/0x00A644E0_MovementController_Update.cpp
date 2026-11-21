// FLAGS: /O2 /Ob1 /Oy /GS- /EHsc /Gy /GF /MT /GR
#include <xmmintrin.h>

struct Vector3 {
    float x;
    float y;
    float z;
    bool IsZeroXYZ() const;
    static float AngleBetween(const Vector3* a, const Vector3* b);
};

__declspec(align(16)) struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

struct AnimInner {
    char pad0[0xc0];
    int v;
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimInner* inner;
    char pad1[0x54 - 0x14];
    unsigned char flags54;
};

struct UpdateParams {
    char pad0[0x10];
    Vector4f facing;
    char pad1[0x34 - 0x20];
    int enabled;
};

extern double g_minTurnAngleDegrees;

class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    bool visible;
    bool enabled;
    char pad1[0x90 - 0x76];
    Vector4f desiredFacing;
    Vector4f facing;
    char pad2[0xe0 - 0xb0];
    float speed;
    char pad3[0xe8 - 0xe4];
    float distanceLeft;
    char pad4[0xf0 - 0xec];
    int state;
    bool driven;

    bool Update(UpdateParams* p);
    int GetPathPointCount();
    void StepPosition(void* frame);
    void FollowPath(void* frame);
    void TurnTowardMovement(void* frame);
    void UpdateAnimController(void* param);
    void SetState(int state);
    void SetDesiredFacing(float* dir);
};

// FUNCTION: 0x00A644E0
bool MovementController::Update(UpdateParams* p)
{
    if (!enabled || !p->enabled) {
        return false;
    }
    __m128 f = _mm_load_ps(&p->facing.x);
    _mm_store_ps(&facing.x, f);
    distanceLeft = -1.0f;
    bool moving = false;
    if (state != 0) {
        int st = state;
        moving = true;
        if (st == 4 || st == 3) {
            TurnTowardMovement(p);
            speed = 0.0f;
        } else if (driven) {
            StepPosition(p);
        } else {
            if (GetPathPointCount() > 0) {
                FollowPath(p);
            }
        }
    }
    UpdateAnimController(p);
    int st2 = state;
    if (st2 == 3) {
        if (!visible || (animationController->flags54 & 0x1c) == 0) {
            SetState(0);
            SetDesiredFacing(&desiredFacing.x);
            return moving;
        }
    } else if (st2 == 4) {
        bool turning = !((Vector3*)&desiredFacing)->IsZeroXYZ() &&
            !(Vector3::AngleBetween((Vector3*)&p->facing, (Vector3*)&desiredFacing) < g_minTurnAngleDegrees);
        if (!turning) {
            if (!visible || animationController->inner == 0 || animationController->inner->v == 0) {
                SetState(0);
            }
        }
    }
    return moving;
}
