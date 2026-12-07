// The original translation unit of the object 0x005553D0..0x005557F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include "Graphics/GraphicsDriver.h"
#include <limits>
#include "GraphicsStructures/Mesh.h"
#include "GraphicsStructures/MeshChunk.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Gff4/FlatFile.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointerList.h"

namespace
{
float DAT_00c31a8c = std::numeric_limits<float>::infinity();
double DAT_00c31a90 = std::numeric_limits<double>::infinity();
} // namespace

// FUNCTION: 0x00ACF7B0 `dynamic initializer for 'DAT_00c31a8c''
// FUNCTION: 0x00ACF7C0 `dynamic initializer for 'DAT_00c31a90''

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

// FUNCTION: 0x005552B0
void GraphicsStructures::Mesh::SetDeviceBuffer0(Graphics::RenderStream *stream)
{
    deviceBuffer0 = stream;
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
        ECBase::ECString *candidate = &chunks[i]->name;
        if (candidate->EqualsNoCase(*key) == true)
        {
            return chunks[i];
        }
    }
    n = secondChunks.size();
    for (i = 0; i < n; ++i)
    {
        ECBase::ECString *candidate = &secondChunks[i]->name;
        if (candidate->EqualsNoCase(*key))
        {
            return secondChunks[i];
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

template <> bool std::vector<Multithreading::SynchSafePointer<void> *>::empty() const;

// FUNCTION: 0x005554D0
template <> Multithreading::SynchSafePointerList<GraphicsStructures::Mesh>::~SynchSafePointerList()
{
    Multithreading::SynchSafePointerList<GraphicsStructures::Mesh> *self = this;
    Multithreading::ScopedLock lock(&self->mutex, false);
    lock.Lock(-1);
    ECBase::ECDynArray<Multithreading::SynchSafePointer<void> *> *v = &self->holders;
    while (!v->empty())
    {
        ((Multithreading::SynchSafePointer<GraphicsStructures::Mesh> *)v->Back())->operator=(0);
        v = &self->holders;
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
            Graphics::GetSubmitDriver()->DestroyStream((Graphics::RenderStream *)deviceBuffer0);
        }
        if (deviceBuffer1 != 0)
        {
            Graphics::GetSubmitDriver()->DestroyStream((Graphics::RenderStream *)deviceBuffer1);
        }
    }
    chunks.DeleteAll(false);
}

// FUNCTION: 0x00555670 Multithreading::SynchSafePointerList<GraphicsStructures::Mesh>::SynchSafePointerList

// From src/Rendering/0x005556F0_GraphicsStructures_Mesh_Mesh.cpp
// FUNCTION: 0x005556F0
GraphicsStructures::Mesh::Mesh(Graphics::GraphicsDriver * flag)
    : Multithreading::SynchSafePointerList<GraphicsStructures::Mesh>(), name(), version(1), ownsDeviceBuffers(flag),
      deviceBuffer0(0), deviceBuffer1(0), chunks(0), secondChunks(0)
{
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// folded in the exe with Stub::GetAddress_0x8 (0x004F9390)
ECBase::ECString *GraphicsStructures::Mesh::GetName()
{
    return &name;
}
