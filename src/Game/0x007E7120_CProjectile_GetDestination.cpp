// Candidate for 0x007E7120 CProjectile::GetDestination.
#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    void* NormalizedW(float* source);
};
}

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

struct TargetHookNode {
    virtual void f0();
    virtual void f1();
    virtual void f2(float* out);
};

struct CClientExoApp {
    int GetObjectById(unsigned int id);
};

struct CProjectile {
    char pad0[0x4c0];
    unsigned int targetId;
    char pad1[0x20 - 4];
    Math::Vector4f destination;

    Math::Vector4f* GetDestination(Math::Vector4f* out);
    int GetTargetHookNode();
};

// FUNCTION: 0x007E7120
Math::Vector4f* CProjectile::GetDestination(Math::Vector4f* out)
{
    out->x = destination.x;
    out->y = destination.y;
    out->z = destination.z;
    if (targetId != 0xffffffff) {
        int hook = GetTargetHookNode();
        if (hook != 0) {
            __declspec(align(16)) struct {
                float x;
                float y;
                float z;
                float w;
            } tmp;
            tmp.x = 0.0f;
            tmp.y = 0.0f;
            tmp.z = 0.0f;
            tmp.w = 1.0f;
            ((TargetHookNode*)hook)->f2(&tmp.x);
            out->NormalizedW(&tmp.x);
            return out;
        }
        int obj = g_clientExoApp->GetObjectById(targetId);
        if (obj != 0) {
            *(__m128*)out = *(__m128*)(obj + 0x120);
        }
    }
    return out;
}
