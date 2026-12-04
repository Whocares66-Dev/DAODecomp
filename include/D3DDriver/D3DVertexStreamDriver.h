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
    virtual int GetStreamFlags()
    {
        return unk4;
    }
    virtual void *Lock(unsigned, unsigned, unsigned) = 0;
    virtual void Unlock() = 0;
    virtual unsigned int GetBufferSize()
    {
        return bufferSize;
    }
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *) = 0;
    virtual void *GetShadowCopy() = 0;
    virtual IDirect3DVertexBuffer9 *GetVertexBuffer() = 0;
    unsigned int bufferSize;
};
inline D3DVertexStream::~D3DVertexStream()
{
}

class D3DVertexStreamDriver : public D3DVertexStream, private D3DResetable
{
  public:
    D3DVertexStreamDriver(IDirect3DVertexBuffer9 *, unsigned int, unsigned int, void *, int, bool, bool,
                          D3DGraphicsDriver *);
    virtual ~D3DVertexStreamDriver();
    virtual void *Lock(unsigned, unsigned, unsigned);
    virtual void Unlock();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *);
    virtual void *GetShadowCopy();                     // slot 6, folded Stub::GetDword_0x38 at 0x00870300
    virtual IDirect3DVertexBuffer9 *GetVertexBuffer(); // slot 7, folded at 0x004431A0 (+0x30)
    virtual void GetMemoryFootprint(int *, int *);
    virtual void OnDeviceReset(IDirect3DDevice9 *);
    virtual void OnDeviceLost(int);
    bool BindStream(D3DStateCache *, unsigned int, int, int, unsigned int, bool);
    static void __stdcall ResetFrequency(D3DStateCache *, int);
    bool locked;
    IDirect3DVertexBuffer9 *vertexBuffer;
    unsigned int usage;
    void *shadowCopy;
    int pad3C, pad40, pad44;
    int frequencyMode, streamFrequency;
};
} // namespace D3DDriver
