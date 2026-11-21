#include <windows.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
    static void Normalized(Vector3* __restrict out, const Vector3* v);
};

struct FMODVector {
    float x, y, z;
};

extern void* g_fmodEventSystem;
extern char g_fmodUp;

namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    void SetListenerOrientation(const Vector3* forward, const Vector3* up);
private:
    char pad0[0x20];
    Vector3 listenerForward;
    Vector3 listenerUp;
    int unk40;
    int unk44;
    char pad48[0x54];
};
}

// FUNCTION: 0x005BE7F0
void EclipsePrivate::CContentRenderer_FMOD::SetListenerOrientation(const Vector3* forward, const Vector3* up)
{
    struct Locals { Vector3 a; float gap; FMODVector pa; Vector3 b; } locals;
    Vector3 &a = locals.a;
    Vector3 &b = locals.b;
    FMODVector &pa = locals.pa;
    float dot = forward->y * up->y + forward->x * up->x + forward->z * up->z;
    if (!(dot > 0.001f) && !(dot < -0.001f)) {
        Vector3::Normalized(&a, forward);
        Vector3::Normalized(&b, up);
        *(__m128*)&listenerUp = *(__m128*)&b;
        *(__m128*)&listenerForward = *(__m128*)&a;
        if (g_fmodUp) {
            pa.x = a.x;
            pa.y = a.y;
            pa.z = a.z;
            a.x = b.x;
            a.y = b.y;
            a.z = b.z;
            void* sys = g_fmodEventSystem;
            if (sys != 0) {
                typedef void (__stdcall *SetAttrFn)(void*, int, int, int, FMODVector*, FMODVector*);
                SetAttrFn fn = (SetAttrFn)((*(void***)sys)[33]);
                fn(sys, 0, 0, 0, &pa, (FMODVector*)&a);
            }
        }
    }
}
