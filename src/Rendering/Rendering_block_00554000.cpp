#include <new>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
#include <math.h>
#include <xmmintrin.h>
#include "GraphicsStructures/ObjectNode.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {
void* __cdecl GetPrimitiveMaterial(bool a, bool b, bool c);
}

inline void* operator new(size_t, Math::VectorUA4f* destination) throw()
{
    return destination;
}

extern Math::VectorUA4f g_primitiveColor;

namespace GraphicsStructures {
void SetPrimitiveColor(const void* colour);
}

namespace GraphicsStructures {
void __cdecl BuildCircleVertices(const float* centre, float radius, int count, float* out);
}

struct SphereVec4;
namespace GraphicsStructures {
void __cdecl BuildCircleVertices(const float* centre, float radius, int count, float* out);
void __cdecl BuildSphereMesh(const SphereVec4* centre, float radius, int slices, float** outVertices, int* outVertexCount, unsigned short** outIndices, int* outIndexCount);
}


__forceinline unsigned int SphereSizeOf(unsigned __int64 v)
{
    unsigned int hi = (unsigned int)(v >> 32);
    return (0u - (unsigned int)(hi != 0)) | (unsigned int)v;
}

__declspec(align(16)) struct SphereVec4 {
    float x, y, z, w;
};

struct SphereCount { int value; };
__forceinline SphereCount SphereDoubleCount(int n) { SphereCount c; c.value = n * 2; return c; }

// Add the missing nonvirtual material operation without replacing the shared
// class definition or changing its layout. Object also has this flag member;
// the additional unused nonvirtual declaration there does not affect its layout.

namespace GraphicsStructures {
    void __cdecl SetNodeTreeFloatParameter(ObjectNode* node, const ObjectNodeStorage::WideString& name, float value);
}

namespace GraphicsStructures {
void __cdecl SetNodeTreeFloatParameter(void* node, void* name, float value);
void __cdecl SetPointSize(void* object8, float size);
}

static __forceinline void SetNamedFloat(const ECBase::ECString& name, void* object8, float value)
{
    int iVar2;
    if (object8 != 0) {
        iVar2 = (int)object8 - 8;
    } else {
        iVar2 = 0;
    }
    void* node = *(void**)(iVar2 + 0x58);
    GraphicsStructures::SetNodeTreeFloatParameter(node, (void*)&name, value);
}

// ObjectNode.h omits the vector setter defined at 0x004F3F40. Add its
// declaration alongside the material destructor without changing the layout.
namespace GraphicsStructures {
void __cdecl SetNodeTreeParameter(ObjectNode* node, void* name, void* value);
}

namespace Graphics {

}

namespace GraphicsStructures {
void __cdecl AddNodeTreeRenderFlags(ObjectNode* node, unsigned int flags);
}

namespace GraphicsStructures {

// From src/Rendering/0x00555860_GraphicsStructures_GetPrimitiveMaterial.cpp
// FUNCTION: 0x00555860
void* __cdecl GraphicsStructures::GetPrimitiveMaterial(bool a, bool b, bool c)
{
    static wchar_t s_materialNames[8][64] = {
        L"Primitive_D", L"Primitive", L"Primitive_WD", L"Primitive_W",
        L"PrimitiveText_D", L"PrimitiveText", L"PrimitiveText_D", L"PrimitiveText"
    };
    unsigned idx = (unsigned)(c != false);
    idx = (unsigned)(a != false) + idx * 2;
    idx = (unsigned)(b != false) + idx * 2;
    return (char*)s_materialNames + idx * 0x80;
}

// From src/Rendering/0x00555890_GraphicsStructures_SetPrimitiveColor.cpp
// FUNCTION: 0x00555890
void GraphicsStructures::SetPrimitiveColor(const void* colour)
{
    new (&g_primitiveColor) Math::VectorUA4f(colour);
}

// From src/Rendering/0x005558A0_GraphicsStructures_BuildCircleVertices.cpp
// FUNCTION: 0x005558A0
void __cdecl GraphicsStructures::BuildCircleVertices(const float* centre, float radius, int count, float* out)
{
    float step = (float)(6.2831854820251465 / count);
    int i = 0;
    if (i < count) {
        float* p = out + 2;
        do {
            float angle = (float)i * step;
            float s = (float)sinf(angle);
            p[-2] = s * radius + centre[0];
            p[-1] = (float)cosf(angle) * radius + centre[1];
            p[0] = centre[2];
            p += 3;
        } while (++i < count);
    }
}

// From src/Rendering/0x00555930_GraphicsStructures_BuildSphereMesh.cpp
// FUNCTION: 0x00555930
void __cdecl GraphicsStructures::BuildSphereMesh(const SphereVec4* centre, float radius, int slices, float** outVertices, int* outVertexCount, unsigned short** outIndices, int* outIndexCount)
{
    int rings = slices / 2;
    if (rings % 2 == 0)
        ++rings;

    int nv = rings * slices;
    int vertexCount = nv + 2;
    SphereCount triangleCount = SphereDoubleCount(nv);
    int indexCount = triangleCount.value * 3;
    *outIndexCount = indexCount;
    *outVertexCount = vertexCount;
    *(void**)outVertices = new float[vertexCount * 3];
    *(void**)outIndices = new unsigned short[indexCount];

    float step = (float)(3.1415927410125732 / (double)rings);
    int i = 0;
    if (0 < rings) {
        do {
            float angle = (float)i * step;
            float cs = (float)cos(angle);
            SphereVec4 offset;
            offset.x = 0.0f; offset.y = 0.0f; offset.z = cs * radius;
            SphereVec4 c;
            *(__m128*)&c = _mm_add_ps(*(__m128*)centre, *(__m128*)&offset);
            float sn = (float)sin(angle);
            GraphicsStructures::BuildCircleVertices((float*)&c, sn * radius, slices, *outVertices + i*slices*3);
            ++i;
        } while (i < rings);
    }

    float* p = (float*)((char*)*(void**)outVertices + nv * 0xc);
    float* cf = (float*)centre;
    p[0] = cf[0];
    p[1] = cf[1];
    p[2] = radius + cf[2];
    p[3] = cf[0];
    p[4] = cf[1];
    p[5] = cf[2] - radius;
    for (int i = 0; i < slices; ++i) {
        unsigned short current = (unsigned short)i;
        (*outIndices)[i*3] = current;
        int next = (i+1) % slices;
        (*outIndices)[i*3+1] = next;
        (*outIndices)[i*3+2] = slices*rings;
        for (int j = 0; j < rings-1; ++j) {
            (*outIndices)[slices*3 + j*slices*6 + i*6] = next+((unsigned short)j+1)*slices;
            (*outIndices)[slices*3 + j*slices*6 + i*6+1] = current+(unsigned short)j*slices;
            (*outIndices)[slices*3 + j*slices*6 + i*6+2] = current+((unsigned short)j+1)*slices;
            (*outIndices)[slices*3 + j*slices*6 + i*6+3] = next+((unsigned short)j+1)*slices;
            (*outIndices)[slices*3 + j*slices*6 + i*6+4] = next+(unsigned short)j*slices;
            (*outIndices)[slices*3 + j*slices*6 + i*6+5] = current+(unsigned short)j*slices;
        }
        (*outIndices)[(rings*2-1)*slices*3+i*3] = next+(rings-1)*slices;
        (*outIndices)[(unsigned int)((rings*2-1)*slices*3+i*3)+1] = current+(rings-1)*slices;
        (*outIndices)[(rings*2-1)*slices*3+i*3+2] = slices*rings+1;
    }
}

// From src/Rendering/0x00555D30_GraphicsStructures_SetNodeTreeFloatParameter.cpp
// FUNCTION: 0x00555D30
void __cdecl GraphicsStructures::SetNodeTreeFloatParameter(ObjectNode* node, const ObjectNodeStorage::WideString& name, float value)
{
    ObjectNode* n = node;
    if (n->materialInstance != 0) {
        n->materialInstance->SetFloatParameter((void*)&name, &value, false);
    }
    for (unsigned i = 0; i < n->children.size(); ++i) {
        SetNodeTreeFloatParameter(n->children[i], name, value);
    }
}

// From src/Rendering/0x00555DA0_GraphicsStructures_SetPointSize.cpp
// FUNCTION: 0x00555DA0
void __cdecl GraphicsStructures::SetPointSize(void* object8, float size)
{
    SetNamedFloat("pointsize", object8, size);
}

// From src/Rendering/0x00555ED0_GraphicsStructures_SetNodeTreeParameter.cpp
// FUNCTION: 0x00555ED0
void __cdecl GraphicsStructures::SetNodeTreeParameter(ObjectNode* node, void* name, void* value)
{
    ObjectNode* n = node;
    if (n->materialInstance != 0) n->materialInstance->SetParameter(name, value, 0);
    for (unsigned i = 0; i < n->children.size(); ++i) {
        SetNodeTreeParameter(n->children[i], name, value);
    }
}

// From src/Rendering/0x00555FC0_GraphicsStructures_AddNodeTreeRenderFlags.cpp
// FUNCTION: 0x00555FC0
void __cdecl AddNodeTreeRenderFlags(ObjectNode* node, unsigned int flags)
{
    if (node != 0) {
        Graphics::IRenderableNode* r = (*reinterpret_cast<Graphics::IRenderableNode* (__thiscall***)(Graphics::IAnimatableNode*)>(node))[11](node);
        if (r != 0) {
            unsigned int old = r->flags;
            r->flags = old | flags;
            if ((old | flags) != old)
                r->SyncUmbraProperties(old);
        }
        for (unsigned int i = 0; i < node->children.size(); ++i) {
            AddNodeTreeRenderFlags(node->children[i], flags);
        }
    }
}
}
