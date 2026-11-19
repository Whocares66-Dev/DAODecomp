#include <windows.h>

namespace Umbra { namespace Commander {
struct OcclusionQuery {
    void* getVertices();
    void* getTriangles();
    unsigned int getTriangleCount();
    unsigned int getVertexCount();
};
} }

namespace D3DDriver {
struct D3DDeviceStateCache {
    void DrawIndexedPrimitiveUP(unsigned int primitiveType, unsigned int minVertexIndex, unsigned int numVertices, unsigned int primitiveCount, void* indexData, unsigned int indexFormat, void* vertexData, unsigned int stride);
};

struct D3DGraphicsDriver {
    char pad0[0x1ac];
    D3DDeviceStateCache stateCache;
};

struct D3DUmbraRenderer {
    char pad0[0x4c];
    D3DGraphicsDriver* driver;

    void DrawQuery(Umbra::Commander::OcclusionQuery* query);
};
}

// FUNCTION: 0x00877640
void D3DDriver::D3DUmbraRenderer::DrawQuery(Umbra::Commander::OcclusionQuery* query)
{
    D3DDeviceStateCache* sc = &this->driver->stateCache;
    sc->DrawIndexedPrimitiveUP(4, 0, query->getVertexCount(), query->getTriangleCount(), query->getTriangles(), 0x66, query->getVertices(), 0xc);
}
