#include <windows.h>
#include <string.h>
#include <xmmintrin.h>
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {
class ObjectNodeWeapontrailBlueprint {
public:
    char pad0[0x170];
    bool unk170;
    bool GetUseVariationTint();
};
}

namespace GraphicsStructures {
class ObjectNodeEmitterBlueprint {
public:
    void FinishLoading();
};

class ModelHierarchyReader {
public:
    bool VisitNodeChildren(void* node);
    bool VisitChildNodeAndFinish(void* node);
};
}

extern "C" void _ReadWriteBarrier(void);

namespace Math {

}

namespace GraphicsStructures {

__declspec(align(16)) struct Mat16 {
    float m[16];
};

__forceinline void CopyRows(float* d, const void* s)
{
    __m128* o = (__m128*)d;
    const __m128* p = (const __m128*)s;
    o[0] = p[0];
    o[1] = p[1];
    o[2] = p[2];
    o[3] = p[3];
}

// From src/Rendering/0x0058C170_GraphicsStructures_ObjectNodeWeapontrailBlueprint_GetUseVariationTint.cpp
// FUNCTION: 0x0058C170
bool GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetUseVariationTint()
{
    return unk170;
}

// From src/Rendering/0x0058C1A0_GraphicsStructures_ModelHierarchyReader_VisitChildNodeAndFinish.cpp
// FUNCTION: 0x0058C1A0
bool GraphicsStructures::ModelHierarchyReader::VisitChildNodeAndFinish(void* node)
{
    VisitNodeChildren(node);
    ((ObjectNodeEmitterBlueprint*)node)->FinishLoading();
    return true;
}

// From src/Rendering/0x0058C320_GraphicsStructures_ReadMatrix4x4.cpp
// FUNCTION: 0x0058C320
void* __cdecl ReadMatrix4x4(float* __restrict dst, const void* base, int offset)
{
    if (offset != -1) {
        Mat16 tmp;
        _ReadWriteBarrier();
        memcpy(&tmp, (const char*)base + offset, 64);
        *(__m128*)(dst + 0) = *(__m128*)(tmp.m + 0);
        *(__m128*)(dst + 4) = *(__m128*)(tmp.m + 4);
        *(__m128*)(dst + 8) = *(__m128*)(tmp.m + 8);
        *(__m128*)(dst + 12) = *(__m128*)(tmp.m + 12);
        return dst;
    }
    CopyRows(dst, Math::Matrix4x4f::GetIdentity());
    return dst;
}

}
