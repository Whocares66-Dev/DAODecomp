#pragma once
#include "D3DDriver/D3DStateCache.h"

namespace D3DDriver
{
struct D3DDeviceStateCache : D3DStateCache
{
    void DrawPrimitiveUP(D3DPRIMITIVETYPE primitiveType, unsigned int primitiveCount, const void *vertexData,
                         unsigned int stride);
    void DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE primitiveType, unsigned int minVertexIndex, unsigned int numVertices,
                                unsigned int primitiveCount, const void *indexData, D3DFORMAT indexFormat,
                                const void *vertexData, unsigned int stride);
};
} // namespace D3DDriver
