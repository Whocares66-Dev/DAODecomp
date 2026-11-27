#include "GraphicsStructures/ObjectNodeMeshBlueprint.h"

#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/Texture.h"
#include "Math/Float4.h"

template<> ECBase::ECDynArray<void*>::ECDynArray(unsigned int);
template<> inline ECBase::ECDynArray<void*>::~ECDynArray() {}
template<> void std::vector<void*>::_Tidy() throw();
template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString&);

namespace GraphicsStructures {

static __forceinline void CollectTextureFootprint(Multithreading::SynchSafePointer<void>& texture, void* collector)
{
    if (texture.IsValid()) {
        static_cast<Graphics::Texture*>(texture.Get())->CollectResourceFootprint(reinterpret_cast<int>(collector));
    }
}

// FUNCTION: 0x0057CC70
void ObjectNodeMeshBlueprint::CollectResourceFootprint(void* collector)
{
    ObjectNodeBlueprint::CollectResourceFootprint(collector);
    CollectTextureFootprint(unk174, collector);
    CollectTextureFootprint(unk17C, collector);
    CollectTextureFootprint(unk184, collector);
    CollectTextureFootprint(unk18C, collector);
    CollectTextureFootprint(unk194, collector);
    Graphics::MemoryFootprintTally* tally = static_cast<Graphics::MemoryFootprintTally*>(collector);
    if (indexBuffer != 0) {
        static_cast<Graphics::IndexRenderStream*>(indexBuffer)->CollectResourceFootprint(tally);
    }
    if (vertexBuffer != 0) {
        static_cast<D3DDriver::D3DVertexStream*>(vertexBuffer)->CollectResourceFootprint(tally);
    }
}

// FUNCTION: 0x0057CD50
void ObjectNodeMeshBlueprint::GetMemoryFootprint(int* a, int* b)
{
    int localA;
    int localB;
    *a = 0;
    *b = 0;
    *a += sizeof(ObjectNodeMeshBlueprint);
    *a += name158.size() * sizeof(wchar_t);
    *a += name130.size() * sizeof(wchar_t);
    ObjectNodeBlueprint::GetMemoryFootprint(&localA, &localB);
    *a += localA;
    *b += localB;
}

// FUNCTION: 0x0057CDB0
ObjectNodeMeshBlueprint::~ObjectNodeMeshBlueprint()
{
    if (drawBatch != 0) {
        Graphics::GraphicsDriver* driver = Graphics::GetSubmitDriver();
        driver->DestroyBatch(drawBatch);
        drawBatch = 0;
    }
}

// FUNCTION: 0x0057CEB0
unsigned ObjectNodeMeshBlueprint::GetNodeSize()
{
    return ((unk1AC != 0 ? -1 : 0) & 0x10) + sizeof(ObjectNodeMeshBlueprint);
}

// FUNCTION: 0x0057CED0
unsigned char ObjectNodeMeshBlueprint::GetByte_0x1A4()
{
    return unk1A4;
}

// FUNCTION: 0x0057CEE0
unsigned char ObjectNodeMeshBlueprint::GetByte_0x1A8()
{
    return unk1A8;
}

// FUNCTION: 0x0057CEF0
unsigned char ObjectNodeMeshBlueprint::GetByte_0x1A9()
{
    return unk1A9;
}

// FUNCTION: 0x0057CF00
unsigned char ObjectNodeMeshBlueprint::GetUseVariationTint()
{
    return unk1AA;
}

// FUNCTION: 0x0057CF30
void ObjectNodeMeshBlueprint::CollectMaterialNames(std::vector<std::wstring>* names)
{
    // The inherited declaration still uses std::wstring. Its callers pass a vector of ECStrings.
    std::vector<ECBase::ECString>* materialNames = reinterpret_cast<std::vector<ECBase::ECString>*>(names);
    if (!name158.empty()) {
        if (!name158.EndsWithNoCase(L".mao", 4)) {
            materialNames->push_back(name158 + L".mao");
        } else {
            materialNames->push_back(name158);
        }
    }
    ObjectNodeBlueprint::CollectMaterialNames(names);
}

// FUNCTION: 0x0057D7D0
ObjectNodeMeshBlueprint::ObjectNodeMeshBlueprint()
    : unk1B0(0.0f, 0.0f, 0.0f, 0.0f)
{
    Math::Float4 tint;
    tint.x = 1.0f;
    tint.y = 1.0f;
    tint.z = 1.0f;
    tint.w = 1.0f;
    boundingShape = 0;
    vertexCount = 0;
    unk1A4 = 0;
    unk1A5 = 0;
    unk1A6 = 0;
    unk1A7 = 0;
    unk1A8 = 0;
    unk1A9 = 0;
    unk154 = 0;
    unk1AC = 0;
    // Copy the tint as four ordered 32-bit stores.
    const unsigned int* source = reinterpret_cast<const unsigned int*>(&tint);
    volatile unsigned int* destination = reinterpret_cast<volatile unsigned int*>(&unk1B0);
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = source[3];
    unk1AA = 0;
    unk1AB = 0;
}

}
