#pragma once
#include "D3DDriver/D3DResetable.h"
#include "Graphics/RenderStream.h"
#include <d3d9.h>
#include "Graphics/MemoryFootprintTally.h"
#include <string.h>

namespace Graphics
{
class VertexRenderStream : public RenderStream
{
  public:
    virtual ~VertexRenderStream() = 0;
    virtual IDirect3DVertexBuffer9 *GetVertexBuffer() = 0; // slot 7
};

inline VertexRenderStream::~VertexRenderStream()
{
}
} // namespace Graphics
namespace D3DDriver
{
class D3DGraphicsDriver;
class D3DStateCache;
class D3DVertexStream : public Graphics::VertexRenderStream
{
  public:
    D3DVertexStream(unsigned int size) : bufferSize(size)
    {
    }
    virtual ~D3DVertexStream() = 0;
    virtual unsigned int GetSizeInBytes() // slot 4, folded Stub::GetDword_0x1C at 0x0086A210
    {
        return bufferSize;
    }
    unsigned int bufferSize;
};
inline D3DVertexStream::~D3DVertexStream()
{
}

class D3DVertexStreamDriver : public D3DVertexStream, private D3DResetable
{
  public:
    D3DVertexStreamDriver(IDirect3DVertexBuffer9 *vb, unsigned int size, unsigned int usage, const void *initial,
                          int frequency, bool instanceData, bool indexedData, D3DGraphicsDriver *driver);
    virtual ~D3DVertexStreamDriver();
    virtual void *Lock(unsigned, unsigned, unsigned);
    virtual void Unlock();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *);
    virtual char *GetShadowCopy();                     // slot 6, folded Stub::GetDword_0x38 at 0x00870300
    virtual IDirect3DVertexBuffer9 *GetVertexBuffer(); // slot 7, folded at 0x004431A0 (+0x30)
    virtual void GetMemoryFootprint(int *, int *);
    virtual void OnDeviceReset(IDirect3DDevice9 *);
    virtual void OnDeviceLost(IDirect3DDevice9 *device);
    bool BindStream(D3DStateCache *cache, unsigned int stream, int offset, int stride, unsigned int instances,
                    bool force);
    void ResetFrequency(D3DStateCache *, int);
    bool locked;
    IDirect3DVertexBuffer9 *vertexBuffer;
    unsigned int usage;
    char *shadowCopy;
    int pad3C, pad40, pad44;
    int frequencyMode, streamFrequency;
};
} // namespace D3DDriver
