// Candidate for 0x007A31C0 CSSubActionHandler::PlainApproachGoal.
#include <xmmintrin.h>
#include <math.h>

class MovementPath;

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
    static void __cdecl Normalized(Vector3* __restrict out, const Vector3* v);
};

__forceinline Vector3 operator-(const Vector3& a, const Vector3& b)
{
    Vector3 r;
    *(__m128*)&r = _mm_sub_ps(*(__m128*)&a, *(__m128*)&b);
    return r;
}

class CCCreature {
public:
    char pad0[0x120];
    Vector3 pos;
    MovementPath* Movement();
};

class CCArea {
public:
    int GetSafeLocation(Vector3* position, float maxRadius, MovementPath* path, int reachable, Vector3* out, bool snap, int creatureCheck, float minRadius);
    void NearestFree(Vector3* position, Vector3* dir, float maxRadius, MovementPath* path, int reachable, Vector3* out);
};

class CSSubActionHandler {
public:
    static Vector3* __stdcall PlainApproachGoal(Vector3* out, CCArea* area, CCCreature* creature, const Vector3* place, float distance, float minimum);
};

// FUNCTION: 0x007A31C0
Vector3* __stdcall CSSubActionHandler::PlainApproachGoal(Vector3* out, CCArea* area, CCCreature* creature, const Vector3* place, float distance, float minimum)
{
    const Vector3* pl = place;
    CCArea* a = (CCArea*)area;
    struct { Vector3 n; struct { float x,y,z; } neg; } vectors;
    Vector3 d = ((CCCreature*)creature)->pos - *pl;
    CCCreature* c = (CCCreature*)creature;
    d.z = 0.0;
    Vector3::Normalized((Vector3*)&vectors.n, &d);
    float zero = 0.0f;
    float lenSq = d.x * d.x + d.y * d.y + zero * zero;
    float len = sqrtf(lenSq);
    __m128 base = *(__m128*)pl;
    d.x = vectors.n.x * distance;
    d.y = vectors.n.y * distance;
    d.z = vectors.n.z * distance;
    *(__m128*)&d = _mm_add_ps(*(__m128*)&d, base);
    ((float*)out)[0] = d.x;
    ((float*)out)[1] = d.y;
    ((float*)out)[2] = d.z;
    double maxRadius = (double)minimum - distance;
    if (maxRadius < 0.5) {
        maxRadius = 0.5;
    }
    float minRadius = 0.0f;
    int iVar3 = a->GetSafeLocation(&d, maxRadius, c->Movement(), 0, out, true, 0, minRadius);
    if (iVar3 == 0) {
        if (len < distance) {
            a->NearestFree(&d, (Vector3*)&vectors.n, maxRadius, c->Movement(), 0, out);
            return out;
        }
        if (minimum < len) {

            vectors.neg.x = -vectors.n.x;
            vectors.neg.y = -vectors.n.y;
            vectors.neg.z = -vectors.n.z;
            a->NearestFree(&d, (Vector3*)&vectors.neg, maxRadius, c->Movement(), 0, out);
        }
    }
    return out;
}
