#include "D3DDriver/D3DDeviceStateCache.h"

// From
// src/Rendering/0x0086F4B0_D3DDriver_D3DDeviceStateCache_DrawPrimitiveUP.cpp

// FUNCTION: 0x0086F4B0
void D3DDriver::D3DDeviceStateCache::DrawPrimitiveUP(unsigned int primitiveType, unsigned int primitiveCount,
                                                     void *vertexData, unsigned int stride)
{
    this->Flush(0);
    device->DrawPrimitiveUP((D3DPRIMITIVETYPE)primitiveType, primitiveCount, vertexData, stride);
}

// From
// src/Rendering/0x0086F4E0_D3DDriver_D3DDeviceStateCache_DrawIndexedPrimitiveUP.cpp

// FUNCTION: 0x0086F4E0
void D3DDriver::D3DDeviceStateCache::DrawIndexedPrimitiveUP(unsigned int primitiveType, unsigned int minVertexIndex,
                                                            unsigned int numVertices, unsigned int primitiveCount,
                                                            void *indexData, unsigned int indexFormat, void *vertexData,
                                                            unsigned int stride)
{
    this->Flush(0);
    device->DrawIndexedPrimitiveUP((D3DPRIMITIVETYPE)primitiveType, minVertexIndex, numVertices, primitiveCount,
                                   indexData, (D3DFORMAT)indexFormat, vertexData, stride);
    this->SetStreamSource(0, first.slots[0].vertexBuffer, first.slots[0].offset, first.slots[0].stride, true);
}
