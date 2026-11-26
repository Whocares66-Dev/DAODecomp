#include "Graphics/IRenderableNode.h"
#include <new>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace Graphics {
class MaterialObjectInstance {
public:
    void RemoveTextureParameter(unsigned int name);
};


}

namespace GraphicsStructures {

class ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
};

class ObjectNodeWeapontrailBlueprint : public ObjectNodeBlueprint {
public:
    void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
    int pad0[0x14c / 4];
    int unk14C;
    int pad1[(0x168 - 0x150) / 4];
    int unk168;
};

}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
};
}
namespace GraphicsStructures {
struct VBOwner {
    char pad[0x2c];
    unsigned int handle;
};
class Stub {
public:
    VBOwner* GetDword_0x0();
    VBOwner* p;
};
class ObjectNodeTerrain {
public:
    void* LockVertexBuffer(unsigned int flags);
    char pad[0x2c];
    Stub holder;
};
}

namespace GraphicsStructures {
class ObjectNodeEmitterGroupBlueprint {
public:
    int GetNodeSize();
};
}

namespace GraphicsStructures {
class ObjectNodeCloth {
public:
    ObjectNodeCloth(void* owner, void* blueprint);
};
}

namespace GraphicsStructures {
class ObjectNodeClothBlueprint {
public:
    int GetNodeSize();
};
}

namespace ECBase {

}

namespace GraphicsStructures {
int __cdecl ParseVertexSemantic(void* semanticName);
}

namespace ECBase {

}

namespace GraphicsStructures {
int __cdecl ParseVertexElementType(void* typeName);
}

namespace ECBase {

}

namespace GraphicsStructures {
int ParsePrimitiveType(void* primitiveType);
}

namespace ECBase {

}

namespace GraphicsStructures {
int ParseIndexType(void* indexType);
}

// From src/Rendering/0x005B0CB0_Graphics_IRenderableNode_RemoveTextureParameter.cpp
// FUNCTION: 0x005B0CB0
bool Graphics::IRenderableNode::RemoveTextureParameter(unsigned int name)
{
    Graphics::MaterialObjectInstance* m = *(Graphics::MaterialObjectInstance**)((char*)this - 0x30);
    if (m != 0) {
        m->RemoveTextureParameter(name);
    }
    return true;
}

// From src/Rendering/0x005B18A0_GraphicsStructures_ObjectNodeWeapontrailBlueprint_GetMemoryFootprint.cpp
// FUNCTION: 0x005B18A0
void GraphicsStructures::ObjectNodeWeapontrailBlueprint::GetMemoryFootprint(unsigned int* size, unsigned int* shared)
{
    unsigned int a;
    unsigned int b;
    *size = 0;
    *shared = 0;
    *size = *size + 0x180;
    unsigned int uVar1 = *size + unk14C * 2;
    *size = uVar1;
    *size = uVar1 + unk168 * 2;
    ObjectNodeBlueprint::GetMemoryFootprint(&a, &b);
    *size = *size + a;
    *shared = *shared + b;
}

// From src/Rendering/0x005B2050_GraphicsStructures_ObjectNodeTerrain_LockVertexBuffer.cpp
// FUNCTION: 0x005B2050
void* GraphicsStructures::ObjectNodeTerrain::LockVertexBuffer(unsigned int flags)
{
    if (holder.p == 0)
        return 0;
    unsigned int handle = holder.GetDword_0x0()->handle;
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    void* dev = (*(void*(__thiscall**)(void*))(*(int*)mgr + 0x1c))(mgr);
    typedef void* (__thiscall *LockFn)(void*, unsigned int, unsigned int, unsigned int, unsigned int);
    return (*(LockFn*)(*(int*)dev + 0x158))(dev, handle, 0, 0, flags);
}

// From src/Rendering/0x005B3330_GraphicsStructures_ObjectNodeEmitterGroupBlueprint_GetNodeSize.cpp
// FUNCTION: 0x005B3330
int GraphicsStructures::ObjectNodeEmitterGroupBlueprint::GetNodeSize()
{
    return 592;
}

// From src/Rendering/0x005B3650_GraphicsStructures_ObjectNodeCloth_ObjectNodeCloth.cpp
// FUNCTION: 0x005B3650
void* __cdecl CreateObjectNodeCloth(void* memory, void* a, void* b)
{
    return new (memory) GraphicsStructures::ObjectNodeCloth(a, b);
}

// From src/Rendering/0x005B36B0_GraphicsStructures_ObjectNodeClothBlueprint_GetNodeSize.cpp
// FUNCTION: 0x005B36B0
int GraphicsStructures::ObjectNodeClothBlueprint::GetNodeSize()
{
    return 1472;
}

// From src/Rendering/0x005B3AF0_GraphicsStructures_ParseVertexSemantic.cpp
// FUNCTION: 0x005B3AF0
int __cdecl GraphicsStructures::ParseVertexSemantic(void* semanticName)
{
    ECBase::ECString* s = (ECBase::ECString*)semanticName;
    if (s->EqualsNoCase(L"POSITION")) return 0;
    if (s->EqualsNoCase(L"BLENDWEIGHT")) return 1;
    if (s->EqualsNoCase(L"BLENDINDICES")) return 2;
    if (s->EqualsNoCase(L"NORMAL")) return 3;
    if (s->EqualsNoCase(L"PSIZE")) return 4;
    if (s->EqualsNoCase(L"TEXCOORD")) return 5;
    if (s->EqualsNoCase(L"TANGENT")) return 6;
    if (s->EqualsNoCase(L"BINORMAL")) return 7;
    if (s->EqualsNoCase(L"TESSFACTOR")) return 8;
    if (s->EqualsNoCase(L"POSITIONT")) return 9;
    if (s->EqualsNoCase(L"COLOR")) return 10;
    if (s->EqualsNoCase(L"FOG")) return 11;
    if (s->EqualsNoCase(L"DEPTH")) return 12;
    char cVar1 = s->EqualsNoCase(L"SAMPLE");
    return cVar1 != 0 ? 13 : -1;
}

// From src/Rendering/0x005B3C40_GraphicsStructures_ParseVertexElementType.cpp
// FUNCTION: 0x005B3C40
int __cdecl GraphicsStructures::ParseVertexElementType(void* typeName)
{
    ECBase::ECString* s = (ECBase::ECString*)typeName;
    if (s->EqualsNoCase(L"FLOAT1")) return 0;
    if (s->EqualsNoCase(L"FLOAT2")) return 1;
    if (s->EqualsNoCase(L"FLOAT3")) return 2;
    if (s->EqualsNoCase(L"FLOAT4")) return 3;
    if (s->EqualsNoCase(L"COLOR")) return 4;
    if (s->EqualsNoCase(L"UBYTE4")) return 5;
    if (s->EqualsNoCase(L"SHORT2")) return 6;
    if (s->EqualsNoCase(L"SHORT4")) return 7;
    if (s->EqualsNoCase(L"UBYTE4N")) return 8;
    if (s->EqualsNoCase(L"SHORT2N")) return 9;
    if (s->EqualsNoCase(L"SHORT4N")) return 10;
    if (s->EqualsNoCase(L"USHORT2N")) return 0xb;
    if (s->EqualsNoCase(L"USHORT4N")) return 0xc;
    if (s->EqualsNoCase(L"UDEC3")) return 0xd;
    if (s->EqualsNoCase(L"DEC3N")) return 0xe;
    if (s->EqualsNoCase(L"FLOAT16_2")) return 0xf;
    if (s->EqualsNoCase(L"FLOAT16_4")) return 0x10;
    return -1;
}

// From src/Rendering/0x005B3DD0_GraphicsStructures_ParsePrimitiveType.cpp
// FUNCTION: 0x005B3DD0
int GraphicsStructures::ParsePrimitiveType(void* primitiveType)
{
    ECBase::ECString* s = (ECBase::ECString*)primitiveType;
    char r = s->EqualsNoCase(L"TRIANGLES");
    return (r != 0) - 1;
}

// From src/Rendering/0x005B3DF0_GraphicsStructures_ParseIndexType.cpp
// FUNCTION: 0x005B3DF0
int GraphicsStructures::ParseIndexType(void* indexType)
{
    ECBase::ECString* s = (ECBase::ECString*)indexType;
    if (s->EqualsNoCase(L"Index32") != 0) {
        return 1;
    }
    char r = s->EqualsNoCase(L"Index16");
    return (r != 0) - 1;
}
