// Candidate for 0x006CA150 LookAt::ApplyPart.
#include <math.h>

struct Quaternion {
    float x, y, z, w;
    Quaternion() {}
    Quaternion(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; }
    Quaternion& operator=(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
    ~Quaternion() {}
    Quaternion* Conjugate(Quaternion* __restrict out);
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
};

struct PartLookAtController {
    char pad0[0x24];
    Quaternion rotation;
    void Update(float dt, Quaternion q, bool forceApply);
};

namespace Math {
struct Vector4f {
    static void* UnitW();
};
}

struct LookAt {
    static void __stdcall ApplyPart(PartLookAtController* p, unsigned char flag, float dt, float* q, bool force);
};

// FUNCTION: 0x006CA150
void __stdcall LookAt::ApplyPart(PartLookAtController* p, unsigned char flag, float dt, float* q, bool force)
{
    if (flag != 0) {
        p->Update(dt, *(Quaternion*)q, force);
        Quaternion c;
        *(Quaternion*)q = Quaternion::Multiply(*(Quaternion*)q, *p->rotation.Conjugate(&c));
    } else {
        float a = p->rotation.w;
        if (!((float)fabs(a) < 0.9999)) {
            return;
        }
        p->Update(dt, *(Quaternion*)Math::Vector4f::UnitW(), force);
        Quaternion c;
        *(Quaternion*)q = Quaternion::Multiply(*(Quaternion*)q, *p->rotation.Conjugate(&c));
    }
}
