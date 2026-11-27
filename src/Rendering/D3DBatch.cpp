#include "D3DDriver/D3DBatch.h"
#include "ECBase/ECDynArray.h"
#include <d3d9.h>
#include "D3DDriver/D3DVertexStreamDriver.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DStateCache.h" // verified class header (tools/adopt.py)

namespace D3DDriver {
unsigned GetPrimitiveCount(unsigned count, unsigned primitiveType);
}

extern "C" void __cdecl _invalid_parameter_noinfo();

__forceinline IDirect3DVertexBuffer9 *
GetNativeVertexBuffer(D3DDriver::D3DVertexStreamDriver *stream) {
  typedef IDirect3DVertexBuffer9 *(__thiscall *
                                   Getter)(D3DDriver::D3DVertexStreamDriver *);
  return reinterpret_cast<Getter>((*reinterpret_cast<void ***>(stream))[7])(
      stream);
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

// From src/Rendering/0x00870850_D3DDriver_D3DBatch_SetElementCount.cpp
// FUNCTION: 0x00870850
void D3DDriver::D3DBatch::SetElementCount(unsigned count) {
  primitiveCount = D3DDriver::GetPrimitiveCount(count, primitiveType);
}

// From src/Rendering/0x00870870_D3DDriver_D3DBatch_SetFirstVertex.cpp
// FUNCTION: 0x00870870
void D3DDriver::D3DBatch::SetFirstVertex(unsigned v) { firstVertex = v; }

// From src/Rendering/0x008709B0_D3DDriver_D3DBatch_GetVertexStreamBuffer.cpp
// FUNCTION: 0x008709B0
IDirect3DVertexBuffer9 *
D3DDriver::D3DBatch::GetVertexStreamBuffer(unsigned index) {
  return GetNativeVertexBuffer((*vertexStreams.GetOrDefault(index)));
}

// From src/Rendering/0x00870A00_D3DDriver_D3DBatch_GetVertexStreamStride.cpp
// FUNCTION: 0x00870A00
unsigned D3DDriver::D3DBatch::GetVertexStreamStride(unsigned index) {
  return streamStrides[index];
}

// From src/Rendering/0x00870A40_D3DDriver_D3DBatch_GetMemoryFootprint.cpp
// FUNCTION: 0x00870A40
void D3DDriver::D3DBatch::GetMemoryFootprint(int *bytes, int *other) {
  if (vertexDeclaration != 0) {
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
void D3DDriver::D3DBatch::CollectResourceFootprint(
    Graphics::MemoryFootprintTally *tally) {
  for (unsigned i = 0; i < vertexStreams.size(); ++i) {
    D3DVertexStreamDriver *const &stream = (*vertexStreams.GetOrDefault(i));
    stream->CollectResourceFootprint(tally);
  }
}

// From src/Rendering/0x00870B50_D3DDriver_D3DBatch_BindVertexStreams.cpp
// FUNCTION: 0x00870B50
void D3DDriver::D3DBatch::BindVertexStreams(D3DStateCache *cache,
                                            unsigned int instances,
                                            unsigned int offset,
                                            unsigned int single,
                                            unsigned int unused) {
  const VertexStreamBinding *binding = (const VertexStreamBinding *)single;
  if (binding != 0) {
    unsigned int streamOffset = offset;
    if (streamOffset == (unsigned int)-1)
      streamOffset = binding->offset;
    binding->stream->BindStream(cache, binding->number, streamOffset,
                                binding->stride, instances, instances > 1);
    return;
  }
  unsigned int count = vertexStreams.size();
  for (unsigned int i = 0; i < count; ++i) {
    const ECBase::ECDynArray<int> &offsets = streamOffsets;
    int streamOffset = offset != (unsigned int)-1 ? offset : offsets[i];
    const ECBase::ECDynArray<int> &strides = streamStrides;
    const ECBase::ECDynArray<int> &numbers = streamNumbers;
    const ECBase::ECDynArray<D3DVertexStreamDriver *> &streams = vertexStreams;
    streams[i]->BindStream(cache, numbers[i], streamOffset, strides[i],
                           instances, instances > 1);
  }
}

// FUNCTION: 0x00870D40
void D3DDriver::D3DBatch::Draw(D3DStateCache *cache, unsigned a2, unsigned a3,
                               unsigned a4, unsigned a5) {
  BindVertexStreams(cache, a2, a3, a4, a5);
  vertexDeclaration->Bind(cache);
  cache->DrawPrimitive(vf40(), firstVertex, primitiveCount);
}

// From src/Rendering/0x00870D90_D3DDriver_D3DBatch_DrawRange.cpp
// FUNCTION: 0x00870D90
void D3DDriver::D3DBatch::DrawRange(D3DStateCache *cache, unsigned startVertex,
                                    unsigned primitiveCount, unsigned instances,
                                    unsigned offset, unsigned single,
                                    unsigned unused) {
  BindVertexStreams(cache, instances, offset, single, unused);
  vertexDeclaration->Bind(cache);
  cache->DrawPrimitive(vf40(), startVertex, primitiveCount);
}

// From src/Rendering/0x00870F40_D3DDriver_D3DBatch_D3DBatch.cpp
// FUNCTION: 0x00870F40
D3DDriver::D3DBatch::~D3DBatch() { delete vertexDeclaration; }

// FUNCTION: 0x00871050
D3DDriver::D3DBatch::D3DBatch(int typeTag, unsigned elementCount,
                              unsigned primitive, unsigned startVertex,
                              D3DVertexDeclaration *declaration,
                              bool indexedBatch)
    : Graphics::Batch(typeTag, indexedBatch), vertexStreams(0),
      streamNumbers(0), streamOffsets(0), streamStrides(0) {
  primitiveCount = elementCount;
  primitiveType = primitive;
  firstVertex = startVertex;
  vertexDeclaration = declaration;
}

// FUNCTION: 0x00871110
void D3DDriver::D3DBatch::AddVertexStream(void *stream, unsigned number,
                                          unsigned offset, unsigned stride,
                                          bool clear) {
  if (clear) {
    vertexStreams.Clear(false);
  }
  D3DVertexStreamDriver *s = static_cast<D3DVertexStreamDriver *>(stream);
  vertexStreams.push_back(s);
  streamNumbers.push_back(reinterpret_cast<const int &>(number));
  streamOffsets.push_back(reinterpret_cast<const int &>(offset));
  streamStrides.push_back(reinterpret_cast<const int &>(stride));
}
