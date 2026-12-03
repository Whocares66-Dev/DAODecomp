// The original translation unit of the object 0x005553D0..0x005557F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GraphicsStructures/Mesh.h"
#include "Graphics/GraphicsDriver.h"
#include "GraphicsStructures/MeshChunk.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"

namespace Graphics
{

class ISubmitDriver
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void ReleaseBuffer(void *b);
};

} // namespace Graphics

// FUNCTION: 0x00555280
void GraphicsStructures::Mesh::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    if (deviceBuffer0 != 0)
    {
        static_cast<D3DDriver::D3DVertexStream *>(deviceBuffer0)->CollectResourceFootprint(tally);
    }
    if (deviceBuffer1 != 0)
    {
        static_cast<D3DDriver::D3DIndexStream *>(deviceBuffer1)->CollectResourceFootprint(tally);
    }
}

// FUNCTION: 0x005552C0
GraphicsStructures::MeshChunk *GraphicsStructures::Mesh::FindChunk(ECBase::ECString *key)
{
    if (key->size() == 0)
    {
        return 0;
    }
    unsigned int n = chunks.size();
    unsigned int i;
    for (i = 0; i < n; ++i)
    {
        ECBase::ECString *candidate = &(*chunks.GetOrDefault(i))->name;
        if (candidate->EqualsNoCase(*key) == true)
        {
            return *chunks.GetOrDefault(i);
        }
    }
    n = secondChunks.size();
    for (i = 0; i < n; ++i)
    {
        ECBase::ECString *candidate = &(*secondChunks.GetOrDefault(i))->name;
        if (candidate->EqualsNoCase(*key))
        {
            return *secondChunks.GetOrDefault(i);
        }
    }
    return 0;
}

// From src/Rendering/0x005553D0_GraphicsStructures_Mesh_GetMemoryFootprint.cpp
// FUNCTION: 0x005553D0
void GraphicsStructures::Mesh::GetMemoryFootprint(int *firstTotal, int *secondTotal)
{
    int fir, sec;
    *firstTotal = 0;
    *secondTotal = 0;
    *firstTotal += GetListByteSize() + 0xac;
    *firstTotal += name.size() * 2;
    int n = chunks.size();
    for (int i = 0; i < n; ++i)
    {
        chunks[i]->GetMemoryFootprint(&fir, &sec);
        *firstTotal += fir;
        *secondTotal += sec;
    }
    if (deviceBuffer0 != 0)
    {
        deviceBuffer0->GetMemoryFootprint(&fir, &sec);
        *firstTotal += fir;
        *secondTotal += sec;
    }
    if (deviceBuffer1 != 0)
    {
        deviceBuffer1->GetMemoryFootprint(&fir, &sec);
        *firstTotal += fir;
        *secondTotal += sec;
    }
}

// From src/Rendering/0x00555590_GraphicsStructures_Mesh_Mesh.cpp
// FUNCTION: 0x00555590
GraphicsStructures::Mesh::~Mesh()
{
    if (ownsDeviceBuffers != 0)
    {
        if (deviceBuffer0 != 0)
        {
            ((Graphics::ISubmitDriver *)Graphics::GetSubmitDriver())->ReleaseBuffer(deviceBuffer0);
        }
        if (deviceBuffer1 != 0)
        {
            ((Graphics::ISubmitDriver *)Graphics::GetSubmitDriver())->ReleaseBuffer(deviceBuffer1);
        }
    }
    chunks.DeleteAll(false);
}

// From src/Rendering/0x005556F0_GraphicsStructures_Mesh_Mesh.cpp
// FUNCTION: 0x005556F0
GraphicsStructures::Mesh::Mesh(int flag)
    : Multithreading::SynchSafePointerList<GraphicsStructures::Mesh>(), name(), version(1), ownsDeviceBuffers(flag),
      deviceBuffer0(0), deviceBuffer1(0), chunks(0), secondChunks(0)
{
}

void GraphicsStructures::Mesh::SetDeviceBuffer0(Graphics::RenderStream *stream)
{
    deviceBuffer0 = stream;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"

// folded in the exe with Stub::GetAddress_0x8 (0x004F9390)
ECBase::ECString * GraphicsStructures::Mesh::GetName()
{
    return &name;
}
