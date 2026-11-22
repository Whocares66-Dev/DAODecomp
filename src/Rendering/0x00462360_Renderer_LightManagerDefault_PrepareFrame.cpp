#include <xmmintrin.h>
#include <new>
#include "AtmosphereConstants.h"
#include "Math/VectorUA4f.h"
// Add the missing out-of-line math prototypes immediately before Vector4f's
// union. Restore the token at its first expansion, leaving the layout intact.
#pragma push_macro("union")
#define union __pragma(pop_macro("union")) void* NormalizedW(float* source); static float* __cdecl NormalizedXYZ(float* out, float* v); static void* __cdecl SubHomogeneous(void* out, void* a, void* b); union
#include "Graphics/ISceneInstance.h"

namespace Renderer {
class LightSubsetLayout {
public:
    int pad0[0x1f];
    int type;
    int pad1[0x18];
    Math::Vector4f sunDir;
};

class FocusObject {
public:
    int pad0[0x10];
    float x, y, z, w;
    int pad1[7];
    unsigned char flag;
};

class LightManagerDefault {
public:
    int pad0[2];
    Graphics::ISceneInstance* scene;
    int pad1[45];
    Math::Vector4f shadowDirection;
    int pad2[21];
    LightSubsetLayout* layout;
    void NextFrame();
    void PrepareFrame();
};
}

// FUNCTION: 0x00462360
void Renderer::LightManagerDefault::PrepareFrame()
{
    NextFrame();
    Graphics::ISceneInstance* s = scene;
    LightSubsetLayout* lay = (LightSubsetLayout*)s->layout;
    layout = lay;
    if (lay != 0) {
        if (lay->type == 1) {
            *(__m128*)&shadowDirection = *(__m128*)&lay->sunDir;
            return;
        }
        if (lay->type == 2) {
            FocusObject* f = (FocusObject*)s->focusObject;
            if (f != 0 && f->flag != 0) {
                Math::Vector4f pos;
                Math::Vector4f focus;
                focus.x = f->x;
                focus.y = f->y;
                focus.z = f->z;
                focus.w = f->w;
                pos.x = 0.0;
                pos.y = 0.0;
                pos.z = 0.0;
                if (focus.w == 1.0f) {
                    s->GetPlayerPosition(&pos);
                    Math::Vector4f hp;
                    hp.x = pos.x;
                    hp.y = pos.y;
                    hp.z = pos.z;
                    hp.w = 1.0f;
                    Math::Vector4f d;
                    Math::Vector4f n;
                    shadowDirection.NormalizedW((float*)Math::Vector4f::NormalizedXYZ((float*)&n, (float*)Math::Vector4f::SubHomogeneous(&d, &hp, &focus)));
                    return;
                }
                shadowDirection.NormalizedW(&focus.x);
            }
        }
    }
}
