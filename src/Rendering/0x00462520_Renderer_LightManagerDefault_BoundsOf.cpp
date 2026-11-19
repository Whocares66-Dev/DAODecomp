// Candidate for 0x00462520 Renderer::LightManagerDefault::BoundsOf.
#include <xmmintrin.h>

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
    void* NormalizedW(float* source);
};
}

namespace Renderer {
class LightManagerDefault {
public:
    char pad0[0x21c];
    unsigned char flag21c;
    static void __stdcall BoundsOf(void* owner, void* renderable, void* state, float* outCentre, float* outRadius);
};
}

typedef char (__thiscall *Fn_bc)(void* self, float* a, float* b);
typedef void* (__thiscall *Fn_34)(void* self, void* out);
typedef void* (__thiscall *Fn_70)(void* self);
typedef void (__thiscall *Fn_74)(void* self, void* out);

// FUNCTION: 0x00462520
void __stdcall Renderer::LightManagerDefault::BoundsOf(void* owner, void* renderable, void* state, float* outCentre, float* outRadius)
{
    float unk0 = 0.0f;
    float r = 0.0f;
    Math::Vector4f c;
    Math::Vector4f tmp;
    c.x = 0.0f;
    c.y = 0.0f;
    c.z = 0.0f;
    if (((LightManagerDefault*)state)->flag21c != 0) {
        if (!((Fn_bc)(*(void***)owner)[0x2f])(owner, &c.x, &r)) {
            void* src = ((Fn_34)(*(void***)owner)[0x0d])(owner, &tmp);
            ((Math::Vector4f*)&c.x)->NormalizedW((float*)src);
        }
    } else {
        void* p = ((Fn_70)(*(void***)renderable)[0x1c])(renderable);
        if (p != 0) {
            *(__m128*)&c = *(__m128*)((char*)p + 0x10);
            r = *(float*)((char*)p + 0x20);
        } else {
            ((Fn_74)(*(void***)renderable)[0x1d])(renderable, &c);
        }
    }
    *(__m128*)outCentre = *(__m128*)&c;
    *outRadius = r;
}
