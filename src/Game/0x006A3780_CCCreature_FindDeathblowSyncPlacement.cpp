#include <xmmintrin.h>

struct Vector3 { float x, y, z; };

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

class Quaternion {
public:
    float v[4];
    static Quaternion FromYawPitchRoll(float yaw, float pitch, float roll);
    static Vector3* RotateVector(Vector3* out, const Quaternion* q, const Vector3* v);
};

class GdaTables {
public:
    static bool __cdecl GetSyncPlacement(int table, int row, float* percentage, float* angleAttack, float* angleTarget, float* distance);
};

class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short row;   // 0x58
};



class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual float PersonalSpace();   // slot 39 (+0x9C)

    int pad0[(0x120 - 4) / 4];
    float position[4];               // 0x120
    float orientation[4];            // 0x130
    int pad1[(0x7B0 - 0x140) / 4];
    CAppearance* appearance;         // 0x7B0

    int FindDeathblowSyncPlacement(CCCreature* target);
};

// FUNCTION: 0x006A3780
int CCCreature::FindDeathblowSyncPlacement(CCCreature* target)
{
    static float s_deathblowSyncMaxDistance;
    struct { int chosen; float best; int row; } state;
    state.chosen = 0;
    state.row = 0;
    if (target->appearance != 0)
        state.row = target->appearance->row;
    state.best = 65505.0f;
    for (unsigned n = 0; n < 5; ++n) {
        int i = n + 1;
        struct { float angTgt, dist, pct; } placement;
        if (!GdaTables::GetSyncPlacement(i + 0x75, state.row, &placement.pct, &placement.pct, &placement.angTgt, &placement.dist))
            return state.chosen;
        struct { Vec4f off, scaled; } vectors;
        __declspec(align(16)) Vector3 rot;
        Quaternion q = Quaternion::FromYawPitchRoll(-placement.angTgt, 0.0f, 0.0f);
        Quaternion::RotateVector(&rot, &q, (Vector3*)target->orientation);
        vectors.scaled.x = placement.dist * rot.x;
        vectors.scaled.y = rot.y * placement.dist;
        vectors.scaled.z = placement.dist * rot.z;

        *(__m128*)&vectors.off = _mm_sub_ps(_mm_add_ps(*(__m128*)target->position, *(__m128*)&vectors.scaled), *(__m128*)position);
        float d = vectors.off.x * vectors.off.x + vectors.off.y * vectors.off.y + vectors.off.z * vectors.off.z;
        if (d < (float)(s_deathblowSyncMaxDistance * s_deathblowSyncMaxDistance) && state.best > d) {
            state.best = d;
            state.chosen = i;
            double a = PersonalSpace();
            double b = PersonalSpace();
            float prod = (float)(b * a);
            if (d < prod)
                break;
        }
    }
    return state.chosen;
}


