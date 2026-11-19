#include <xmmintrin.h>

struct Vector3 {
    float x;
    float y;
    float z;
    static void* Normalized(void* out, void* in);
};

__declspec(align(16)) struct Quad {
    float x;
    float y;
    float z;
    float w;
};

// Stand-in for the target object: slots 0..28 are other virtuals, slot 29 (+0x74) is the position getter.
class MoveTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void* GetPosition(void* out, void* input);
    char pad0[0x120 - 0x10];
    Quad position;
};

// Query: position at +0, target object at +0x38
struct MoveQuery {
    Quad pos;
    char pad0[0x38 - sizeof(Quad)];
    MoveTarget* target;
};

class MovementController {
public:
    char pad0[0xc0];
    Vector3 moveTargetPoint;
    char pad1[0xf7 - 0xc0 - sizeof(Vector3)];
    bool aimAtStrikePoint;
    bool hasMoveTarget;
    void* DirectionToTarget(void* out, void* input);
};

// FUNCTION: 0x00A63770
void* MovementController::DirectionToTarget(void* out, void* input)
{
    MoveQuery* q = (MoveQuery*)input;
    Quad t;
    t.x = moveTargetPoint.x;
    t.y = moveTargetPoint.y;
    t.z = moveTargetPoint.z;
    MoveTarget* obj = q->target;
    __m128 v;
    if (obj != 0) {
        if (aimAtStrikePoint) {
            Quad* p = (Quad*)obj->GetPosition(&t, q);
            v = *(__m128*)p;
        } else {
            v = *(__m128*)&obj->position;
        }
    } else {
        v = *(__m128*)&t;
    }
    *(__m128*)&t = _mm_sub_ps(v, *(__m128*)&q->pos);
    Vector3::Normalized(out, &t);
    return out;
}
