#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {
struct D3DDeviceStateCache : D3DStateCache {
    void DrawIndexedPrimitiveUP(unsigned int primitiveType, unsigned int minVertexIndex, unsigned int numVertices, unsigned int primitiveCount, void* indexData, unsigned int indexFormat, void* vertexData, unsigned int stride);
};
}

// FUNCTION: 0x0086F4E0
void D3DDriver::D3DDeviceStateCache::DrawIndexedPrimitiveUP(unsigned int primitiveType, unsigned int minVertexIndex, unsigned int numVertices, unsigned int primitiveCount, void* indexData, unsigned int indexFormat, void* vertexData, unsigned int stride)
{
    this->Flush(0);
    device->DrawIndexedPrimitiveUP((D3DPRIMITIVETYPE)primitiveType, minVertexIndex, numVertices, primitiveCount, indexData, (D3DFORMAT)indexFormat, vertexData, stride);
    this->SetStreamSource(0, first.slots[0].vertexBuffer, first.slots[0].offset, first.slots[0].stride, true);
}
