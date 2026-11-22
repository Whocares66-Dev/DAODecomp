#include <intrin.h>
#include <math.h>

struct Vector3 {
    float x;
    float y;
    float z;
    static float AngleBetween(const Vector3* a, const Vector3* b);
    static Vector3* Cross(Vector3* out, const Vector3* a, const Vector3* b);
};

class MovementAnimController {
public:
    char pad0[0x4c];
    float straightShare;
    char pad1[0x6f - 0x50];
    bool strafing;
    char pad2[0x88 - 0x70];
    float unk88;
    char pad3[0xe8 - 0x8c];
    float unkE8;
    char pad4[0xf0 - 0xec];
    Vector3 vec0;
    char pad5[0x100 - 0xfc];
    Vector3 vec100;
    char pad6[0x110 - 0x10c];
    Vector3 vec110;
    char pad7[0x134 - 0x11c];
    float speed;

    unsigned int ComputeMoveFlags(int dt);
};

// FUNCTION: 0x00A6A0B0
unsigned int MovementAnimController::ComputeMoveFlags(int dt)
{
    static const float s_forwardSectorMaxDegrees = 89.0f;
    static const float s_backwardSectorMinDegrees = 91.0f;
    static const float s_directBackwardMinDegrees = 179.0f;
    Vector3* b = &vec110;
    unsigned int flags = 0;
    double yy = (double)vec110.y * vec100.y;
    double xx = b->x;
    _ReadBarrier();
    float dot = yy + xx * vec100.x + b->z * vec100.z;
    if (dot < 1.0f) {
        flags = 4;
        float cross = vec100.y * vec110.x - b->y * vec100.x;
        if (!(cross > 0.0f)) {
            flags = 8;
        }
    }
    straightShare = 1.0f;
    if (speed > 0.0f) {
        if (strafing) {
            float ang = Vector3::AngleBetween(&vec0, b);
            
            if (ang < s_forwardSectorMaxDegrees) {
                flags |= 1;
                if (ang < 1.0f) straightShare = 1.0f;
                else straightShare = (float)((90.0 - ang) / 90.0);
            } else if (ang > s_backwardSectorMinDegrees) {
                flags |= 2;
                if (ang > s_directBackwardMinDegrees) straightShare = 1.0f;
                else straightShare = (float)((ang - 90.0) / 90.0);
            } else straightShare = 0.0f;

            if (ang < s_directBackwardMinDegrees && ang > 1.0f) {
                __declspec(align(16)) Vector3 local;
                Vector3* r = Vector3::Cross(&local, &vec0, b);
                if (r->z < 0.0f) flags |= 0x10;
                else flags |= 0x20;
            }
        } else {
            double yy2 = (double)vec0.y * vec100.y;
            double xx2 = vec100.x;
            _ReadBarrier();
            float dot2 = yy2 + xx2 * vec0.x + vec0.z * vec100.z;
            if (dot2 > 0.0f) {
                flags |= 1;
            } else {
                flags |= 2;
            }
            float d = unk88 - unkE8;
            if (fabsf(d) > 1e-6f) {
                flags |= 0x40;
            }
        }
    }
    return flags;
}


