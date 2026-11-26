#include "Graphics/MaterialParameterNames.h"
#include <xmmintrin.h>
#include "Graphics/MaterialParam.h"  // verified class header (tools/adopt.py)

namespace Core {
struct Iter { int pad[3]; };
template<class K, class V> struct Map {
    V* TryFind(Iter* it, const K* key);
    V& operator[](const K* key);
};
}

namespace Graphics {

struct MaterialObject {
    char pad0[0xf8];
    Core::Map<unsigned int, void*> matrixDefaults;
    void SetMatrixParameter(void* name, void* matrix);
};
}

namespace Graphics {
class MaterialPass {
public:
    char pad0[0xe0];
    int unkE0;
    int* GetVertexStreamMask();
};
}

namespace Graphics {
class MaterialEffectPass {
public:
    char pad0[0x64];
    bool unk64;
    bool Validate();
};
}

namespace Graphics {

struct MaterialPassParameterLess {
    bool stage;
    bool operator()(void* a, void* b) const;
};

}

using namespace Graphics;

// From src/Rendering/0x00501050_Graphics_MaterialObject_SetMatrixParameter.cpp
// FUNCTION: 0x00501050
void Graphics::MaterialObject::SetMatrixParameter(void* name, void* matrix)
{
    Graphics::MaterialParameterNames* names = Graphics::MaterialParameterNames::Get();
    unsigned int id = names->GetOrAddId(name);
    Core::Iter it;
    void** found = (void**)matrixDefaults.TryFind(&it, &id);
    if (*((char*)found + 8) != 0) {
        void* old = matrixDefaults.operator[](&id);
        ::operator delete(old);
    }
    void* block = ::operator new(0x40);
    void* p;
    if (block != 0) {
        __m128* src = (__m128*)matrix;
        __m128* dst = (__m128*)block;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        p = block;
    } else {
        p = 0;
    }
    void*& out = matrixDefaults.operator[](&id);
    out = p;
}

// From src/Rendering/0x00503960_Graphics_MaterialPass_GetVertexStreamMask.cpp
// FUNCTION: 0x00503960
int* Graphics::MaterialPass::GetVertexStreamMask()
{
    return &unkE0;
}

// From src/Rendering/0x00503970_Graphics_MaterialEffectPass_Validate.cpp
// FUNCTION: 0x00503970
bool Graphics::MaterialEffectPass::Validate()
{
    return unk64;
}

// From src/Rendering/0x005039C0_Graphics_MaterialPassParameterLess_operator.cpp
// FUNCTION: 0x005039C0
bool MaterialPassParameterLess::operator()(void* pa, void* pb) const
{
    MaterialParam* a = (MaterialParam*)pa;
    MaterialParam* b = (MaterialParam*)pb;
    bool aOn;
    bool bOn;
    if (stage) {
        aOn = a->unk8 != 0;
    } else {
        aOn = a->unkC != 0;
    }
    if (stage) {
        bOn = b->unk8 != 0;
    } else {
        bOn = b->unkC != 0;
    }
    if (aOn != bOn) {
        return aOn;
    }
    if (!aOn) {
        goto fallback;
    }
    // vf18 returns the parameter kind here; its header still has a void placeholder.
    typedef int (__thiscall *KindMethod)(MaterialParam*);
    int ka = ((KindMethod)(*(void***)a)[0x18 / 4])(a);
    int kb = ((KindMethod)(*(void***)b)[0x18 / 4])(b);
    bool a6 = ka == 6;
    bool b6 = kb == 6;
    bool x;
    if (a6 || ka != 1 && ka != 2 && ka != 3 && ka != 4 && ka != 5) {
        x = false;
    } else {
        x = true;
    }
    bool y;
    if (b6 || kb != 1 && kb != 2 && kb != 3 && kb != 4 && kb != 5) {
        y = false;
    } else {
        y = true;
    }
    bool p = a6 || y;
    bool q = b6 || y;
    if (x != y) {
        return x;
    }
    if (p != q) {
        return p;
    }
    if (p) {
        unsigned aw;
        if (stage) aw = a->s12; else aw = a->s18;
        unsigned bw;
        if (stage) bw = b->s12; else bw = b->s18;
        return aw < bw;
    }
fallback:
    return (int)a < (int)b;
}
