#pragma once
#include "D3DDriver/D3DStateCache.h"

namespace D3DDriver {
struct D3DDeviceStateCache : D3DStateCache {
  void DrawPrimitiveUP(unsigned int primitiveType, unsigned int primitiveCount,
                       void *vertexData, unsigned int stride);
  void DrawIndexedPrimitiveUP(unsigned int primitiveType,
                              unsigned int minVertexIndex,
                              unsigned int numVertices,
                              unsigned int primitiveCount, void *indexData,
                              unsigned int indexFormat, void *vertexData,
                              unsigned int stride);
};
} // namespace D3DDriver
