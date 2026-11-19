#include <xmmintrin.h>

struct Vector3 {
    float x;
    float y;
    float z;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
    static float AngleBetween(const Vector3* a, const Vector3* b);
};

struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

extern double g_minTurnAngleDegrees;

class MovementAnimInner {
public:
    char pad0[0xc0];
    int unkC0;
};

class MovementAnimController {
public:
    char pad0[0x10];
    MovementAnimInner* inner;
};

class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    bool visible;
    char pad1[0x90 - 0x75];
    Vector4f desiredFacing;
    Vector4f facing;
    char pad2[0xf0 - 0xb0];
    int state;
    void SetState(int state);
    void SetDesiredFacing(float* dir);
};

__forceinline float DotPair(const Vector4f* a, const Vector4f* b)
{
    return a->y * b->y + a->x * b->x + a->z * b->z;
}

// FUNCTION: 0x00A638B0
void MovementController::SetDesiredFacing(float* dir)
{
    float len2 = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2];
    if (len2 > 1e-6f) {
        __declspec(align(16)) Vector4f n;
        Vector4f v;
        v.x = dir[0];
        v.y = dir[1];
        v.z = 0.0f;
        *(__m128*)&desiredFacing = *(__m128*)Vector3::Normalized((Vector3*)&n, (const Vector3*)&v);
        float dot = DotPair(&facing, &facing);
        if (dot <= 1e-6f || Vector3::AngleBetween((const Vector3*)&desiredFacing, (const Vector3*)&facing) > g_minTurnAngleDegrees) {
            if (state == 0 && (!visible || animationController->inner->unkC0 == 0)) {
                SetState(4);
            }
        }
        return;
    }
    desiredFacing.x = 0.0f;
    desiredFacing.y = 0.0f;
    desiredFacing.z = 0.0f;
}
