#include "D3DDriver/D3DBatch.h"
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00870D90
void D3DDriver::D3DBatch::DrawRange(D3DStateCache* cache, unsigned startVertex, unsigned primitiveCount, unsigned instances,
                                    unsigned offset, unsigned single, unsigned unused)
{
    BindVertexStreams(cache, instances, offset, single, unused);
    vertexDeclaration->Bind(cache);
    cache->DrawPrimitive(vf40(), startVertex, primitiveCount);
}
