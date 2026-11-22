#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)
namespace D3DDriver {


struct D3DDeviceStateCache : D3DStateCache {
    void DrawPrimitiveUP(unsigned int primitiveType, unsigned int primitiveCount, void* vertexData, unsigned int stride);
};
}

// FUNCTION: 0x0086F4B0
void D3DDriver::D3DDeviceStateCache::DrawPrimitiveUP(unsigned int primitiveType, unsigned int primitiveCount, void* vertexData, unsigned int stride)
{
    this->Flush(0);
    void* device = *(void**)this;
    typedef void (__stdcall *DrawFn)(void*, unsigned int, unsigned int, void*, unsigned int);
    void** vtbl = *(void***)device;
    DrawFn fn = (DrawFn)vtbl[0x53];
    fn(device, primitiveType, primitiveCount, vertexData, stride);
}
