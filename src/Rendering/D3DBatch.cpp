// The original translation unit of the object 0x00870850..0x008711C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x00870850..0x008711C0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "D3DDriver/D3DBatch.h"
#include "ECBase/ECDynArray.h"
#include <d3d9.h>
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DStateCache.h"
#include "D3DDriver/D3DBatchIndex.h"
#include "Graphics/Batch.h"

namespace D3DDriver
{
unsigned GetPrimitiveCount(unsigned count, unsigned primitiveType);

}

extern "C" void __cdecl _invalid_parameter_noinfo();

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// The folded ResetFrequency implementation preserves the stream argument in
// ECX.

namespace D3DDriver
{
typedef void(__thiscall *ResetFrequencyCall)(D3DVertexStreamDriver *, D3DStateCache *, int);

}

// From src/Rendering/0x00870850_D3DDriver_D3DBatch_SetElementCount.cpp
// FUNCTION: 0x00870850
void D3DDriver::D3DBatch::SetElementCount(unsigned count)
{
    primitiveCount = D3DDriver::GetPrimitiveCount(count, primitiveType);
}

// From src/Rendering/0x00870870_D3DDriver_D3DBatch_SetFirstVertex.cpp
// FUNCTION: 0x00870870
void D3DDriver::D3DBatch::SetFirstVertex(unsigned v)
{
    firstVertex = v;
}

// FUNCTION: 0x00870880
int D3DDriver::D3DBatchIndex::GetVertexCount()
{
    return vertexCount;
}

// From src/Rendering/0x00870890_Graphics_Batch_Batch.cpp
// FUNCTION: 0x00870890
Graphics::Batch::Batch(int flags, bool indexed) : flags(flags), indexed(indexed)
{
}

// From src/Rendering/0x00870910_Graphics_Batch_Batch.cpp
// FUNCTION: 0x00870910
Graphics::Batch::~Batch()
{
}

// From src/Rendering/0x008709B0_D3DDriver_D3DBatch_GetVertexStreamBuffer.cpp
// FUNCTION: 0x008709B0
IDirect3DVertexBuffer9 *D3DDriver::D3DBatch::GetVertexStreamBuffer(unsigned index)
{
    return (*vertexStreams.GetOrDefault(index))->GetVertexBuffer();
}

// From src/Rendering/0x00870A00_D3DDriver_D3DBatch_GetVertexStreamStride.cpp
// FUNCTION: 0x00870A00
unsigned D3DDriver::D3DBatch::GetVertexStreamStride(unsigned index)
{
    return streamStrides[index];
}

// From src/Rendering/0x00870A40_D3DDriver_D3DBatch_GetMemoryFootprint.cpp
// FUNCTION: 0x00870A40
void D3DDriver::D3DBatch::GetMemoryFootprint(int *bytes, int *other)
{
    if (vertexDeclaration != 0)
    {
        vertexDeclaration->GetMemoryFootprint(bytes, other);
    }
    *bytes = *bytes + 0x6c;
    int total = *bytes;
    int n = vertexStreams.InlineSize();
    total = total + n * 4;
    *bytes = total;
    n = streamNumbers.InlineSize();
    total = total + n * 4;
    *bytes = total;
    n = streamOffsets.InlineSize();
    total = total + n * 4;
    *bytes = total;
    n = streamStrides.InlineSize();
    *bytes = total + n * 4 - 0x6c;
}

// From src/Rendering/0x00870AE0_D3DDriver_D3DBatch_CollectResourceFootprint.cpp
// FUNCTION: 0x00870AE0
void D3DDriver::D3DBatch::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    for (unsigned i = 0; i < vertexStreams.size(); ++i)
    {
        D3DVertexStreamDriver *const &stream = (*vertexStreams.GetOrDefault(i));
        stream->CollectResourceFootprint(tally);
    }
}

// From src/Rendering/0x00870B50_D3DDriver_D3DBatch_BindVertexStreams.cpp
// FUNCTION: 0x00870B50
void D3DDriver::D3DBatch::BindVertexStreams(D3DStateCache *cache, unsigned int instances, unsigned int offset,
                                            unsigned int single, unsigned int unused)
{
    const VertexStreamBinding *binding = (const VertexStreamBinding *)single;
    if (binding != 0)
    {
        unsigned int streamOffset = offset;
        if (streamOffset == (unsigned int)-1)
            streamOffset = binding->offset;
        binding->stream->BindStream(cache, binding->number, streamOffset, binding->stride, instances, instances > 1);
        return;
    }
    unsigned int count = vertexStreams.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        const ECBase::ECDynArray<int> &offsets = streamOffsets;
        int streamOffset = offset != (unsigned int)-1 ? offset : offsets[i];
        const ECBase::ECDynArray<int> &strides = streamStrides;
        const ECBase::ECDynArray<int> &numbers = streamNumbers;
        const ECBase::ECDynArray<D3DVertexStreamDriver *> &streams = vertexStreams;
        streams[i]->BindStream(cache, numbers[i], streamOffset, strides[i], instances, instances > 1);
    }
}

// FUNCTION: 0x00870C90
void D3DDriver::D3DBatchIndex::UnbindStreams(D3DStateCache *volatile cache, StreamBinding *binding, int unused)
{
    if (binding != 0)
    {
        const VertexStreamBinding *streamBinding = reinterpret_cast<const VertexStreamBinding *>(binding);
        reinterpret_cast<ResetFrequencyCall>(&D3DVertexStreamDriver::ResetFrequency)(streamBinding->stream, cache,
                                                                                     streamBinding->number);
    }
    else
    {
        unsigned count = vertexStreams.size();
        for (unsigned i = 0; i < count; ++i)
        {
            reinterpret_cast<ResetFrequencyCall>(&D3DVertexStreamDriver::ResetFrequency)(
                *vertexStreams.GetOrDefault(i), cache, *streamNumbers.GetOrDefault(i));
        }
    }
    cache->SetIndices(0, false);
}

// FUNCTION: 0x00870D40
void D3DDriver::D3DBatch::Draw(D3DStateCache *cache, unsigned a2, unsigned a3, unsigned a4, unsigned a5)
{
    BindVertexStreams(cache, a2, a3, a4, a5);
    vertexDeclaration->Bind(cache);
    cache->DrawPrimitive(vf40(), firstVertex, primitiveCount);
}

// From src/Rendering/0x00870D90_D3DDriver_D3DBatch_DrawRange.cpp
// FUNCTION: 0x00870D90
void D3DDriver::D3DBatch::DrawRange(D3DStateCache *cache, unsigned startVertex, unsigned primitiveCount,
                                    unsigned instances, unsigned offset, unsigned single, unsigned unused)
{
    BindVertexStreams(cache, instances, offset, single, unused);
    vertexDeclaration->Bind(cache);
    cache->DrawPrimitive(vf40(), startVertex, primitiveCount);
}

// From src/Rendering/0x00870DE0_D3DDriver_D3DBatchIndex_Draw.cpp
// FUNCTION: 0x00870DE0
void D3DDriver::D3DBatchIndex::Draw(D3DStateCache *cache, unsigned a2, unsigned a3, unsigned a4, unsigned a5)
{
    bool force = false;
    Graphics::IndexRenderStream *stream = (Graphics::IndexRenderStream *)a5;
    D3DBatch::BindVertexStreams(cache, a2, a3, a4, a5);
    if (stream)
        cache->SetIndices(stream->GetD3DIndexBuffer(), false);
    else
        cache->SetIndices(indexStream->GetD3DIndexBuffer(), false);
    vertexDeclaration->Bind(cache);
    cache->DrawIndexedPrimitive(static_cast<D3DPRIMITIVETYPE>(vf40()), firstVertex, minVertexIndex, vertexCount,
                                startIndex, primitiveCount);
    UnbindStreams(cache, (StreamBinding *)a4, (int)stream);
}

// From src/Rendering/0x00870E70_D3DDriver_D3DBatchIndex_DrawRange.cpp
// FUNCTION: 0x00870E70
void D3DDriver::D3DBatchIndex::DrawRange(D3DStateCache *cache, int baseVertexIndex, int minVertexIndex, int numVertices,
                                         int startIndex, int primCount, int instances, int offset, int single,
                                         Graphics::IndexRenderStream *indexStreamOverride)
{
    BindVertexStreams(cache, instances, offset, single, (unsigned)indexStreamOverride);
    if (indexStreamOverride)
        cache->SetIndices(indexStreamOverride->GetD3DIndexBuffer(), false);
    else
        cache->SetIndices(indexStream->GetD3DIndexBuffer(), false);
    vertexDeclaration->Bind(cache);
    cache->DrawIndexedPrimitive((D3DPRIMITIVETYPE)vf40(), baseVertexIndex, minVertexIndex, numVertices, startIndex,
                                primCount);
    UnbindStreams(cache, (StreamBinding *)single, (int)indexStreamOverride);
}

// From src/Rendering/0x00870F00_D3DDriver_D3DBatchIndex_GetMemoryFootprint.cpp
// FUNCTION: 0x00870F00
void D3DDriver::D3DBatchIndex::GetMemoryFootprint(int *bytes, int *other)
{
    D3DDriver::D3DBatch::GetMemoryFootprint(bytes, other);
    *bytes += 0x10;
}

// From
// src/Rendering/0x00870F20_D3DDriver_D3DBatchIndex_CollectResourceFootprint.cpp
// FUNCTION: 0x00870F20
void D3DDriver::D3DBatchIndex::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    D3DDriver::D3DBatch::CollectResourceFootprint(tally);
    indexStream->CollectResourceFootprint(tally);
}

// From src/Rendering/0x00870F40_D3DDriver_D3DBatch_D3DBatch.cpp
// FUNCTION: 0x00870F40
D3DDriver::D3DBatch::~D3DBatch()
{
    delete vertexDeclaration;
}

// From src/Rendering/0x00870FE0_D3DDriver_D3DBatchIndex_D3DBatchIndex.cpp
// FUNCTION: 0x00870FE0
D3DDriver::D3DBatchIndex::~D3DBatchIndex()
{
}

// FUNCTION: 0x00871050
D3DDriver::D3DBatch::D3DBatch(int typeTag, unsigned elementCount, unsigned primitive, unsigned startVertex,
                              D3DVertexDeclaration *declaration, bool indexedBatch)
    : Graphics::Batch(typeTag, indexedBatch), vertexStreams(0), streamNumbers(0), streamOffsets(0), streamStrides(0)
{
    primitiveCount = elementCount;
    primitiveType = primitive;
    firstVertex = startVertex;
    vertexDeclaration = declaration;
}

// FUNCTION: 0x00871110
void D3DDriver::D3DBatch::AddVertexStream(void *stream, unsigned number, unsigned offset, unsigned stride, bool clear)
{
    if (clear)
    {
        vertexStreams.Clear(false);
    }
    D3DVertexStreamDriver *s = static_cast<D3DVertexStreamDriver *>(stream);
    vertexStreams.push_back(s);
    streamNumbers.push_back(reinterpret_cast<const int &>(number));
    streamOffsets.push_back(reinterpret_cast<const int &>(offset));
    streamStrides.push_back(reinterpret_cast<const int &>(stride));
}

// From src/Rendering/0x00871170_D3DDriver_D3DBatchIndex_D3DBatchIndex.cpp
// FUNCTION: 0x00871170
D3DDriver::D3DBatchIndex::D3DBatchIndex(int typeTag, unsigned primitiveCount, unsigned primitiveType,
                                        unsigned firstVertex, unsigned vertexCount, unsigned startIndex,
                                        unsigned minVertexIndex, D3DVertexDeclaration *declaration)
    : D3DBatch(typeTag, primitiveCount, primitiveType, firstVertex, declaration, true)
{
    this->minVertexIndex = minVertexIndex;
    this->startIndex = startIndex;
    this->vertexCount = vertexCount;
}

// FUNCTION: 0x006C5100
void D3DDriver::D3DBatchIndex::SetStartIndex(unsigned int index)
{
    startIndex = index;
}

// Graphics::Batch's trivial virtuals: the exe folds each with a shared body (Stub::GetDword_0x8 0x007B51E0,
// Stub::NoOp_4 0x00455850, Stub::ReturnZero 0x004137B0)
unsigned int Graphics::Batch::GetFlags()
{
    return flags;
}

void Graphics::Batch::SetElementCount(unsigned)
{
}

void Graphics::Batch::SetFirstVertex(unsigned)
{
}

int Graphics::Batch::GetParam()
{
    return 0;
}

void Graphics::Batch::SetStartIndex(unsigned int)
{
}

int Graphics::Batch::GetStartIndex()
{
    return 0;
}

void Graphics::Batch::SetVertexCount(unsigned int)
{
}

int Graphics::Batch::GetVertexCount()
{
    return 0;
}

void Graphics::Batch::SetMinVertexIndex(unsigned int)
{
}

int Graphics::Batch::GetResourceContext()
{
    return 0;
}

void Graphics::Batch::SetIndexStream(void *)
{
}

// folded in the exe with 0x0041CB20
void Graphics::Batch::AddVertexStream(void *, unsigned, unsigned, unsigned, bool)
{
}

// folded in the exe with Graphics::MaterialInternalParamTemp::GetParam (0x005097F0)
int D3DDriver::D3DBatch::GetParam()
{
    return static_cast<int>(firstVertex);
}

// folded in the exe with GJPEGInputImpl_jpeglib::GetHeight (0x0090AA50)
unsigned D3DDriver::D3DBatch::vf40()
{
    return primitiveType;
}

// folded in the exe with 0x0042F940
int D3DDriver::D3DBatchIndex::GetStartIndex()
{
    return static_cast<int>(startIndex);
}

// folded in the exe with Console::Console::SetFont (0x00840D30)
void D3DDriver::D3DBatchIndex::SetVertexCount(unsigned int count)
{
    vertexCount = count;
}

// folded in the exe with Graphics::MaterialObject::GetResourceContext (0x004FE900)
int D3DDriver::D3DBatchIndex::GetResourceContext()
{
    return (int)minVertexIndex;
}
