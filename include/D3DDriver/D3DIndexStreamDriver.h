#pragma once
#include "D3DDriver/D3DResetable.h"
#include "Graphics/RenderStream.h"
#include <d3d9.h>
#include "Graphics/MemoryFootprintTally.h"
#include <string.h>
#include "dao_vc8_intrin.h"
namespace Graphics
{
class IndexRenderStream : public RenderStream
{
  public:
    virtual D3DFORMAT GetIndexFormat() = 0;
    virtual IDirect3DIndexBuffer9 *GetD3DIndexBuffer() = 0;
};

} // namespace Graphics
namespace D3DDriver
{
class D3DGraphicsDriver;

class D3DIndexStream : public Graphics::IndexRenderStream
{
  public:
    virtual ~D3DIndexStream() = 0;
    D3DIndexStream(unsigned int len, D3DFORMAT fmt)
    {
        length = len;
        format = fmt;
    }
    virtual unsigned int GetSizeInBytes() // slot 4, folded Stub::GetDword_0x1C at 0x0086A210
    {
        return length;
    }
    virtual D3DFORMAT GetIndexFormat() // slot 7, folded Stub::GetDword_0x20 at 0x009601A0
    {
        return format;
    }
    unsigned int length; // +0x1C
    D3DFORMAT format;    // +0x20
};

inline D3DIndexStream::~D3DIndexStream()
{
}
class D3DIndexStreamDriver : public D3DIndexStream, private D3DResetable
{
  public:
    D3DIndexStreamDriver(IDirect3DIndexBuffer9 *buffer, unsigned int size, unsigned int usageFlags, D3DFORMAT fmt,
                         const void *initial, D3DGraphicsDriver *driver);
    virtual ~D3DIndexStreamDriver();
    virtual void *Lock(unsigned int, unsigned int, unsigned int);
    virtual void Unlock();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *);
    virtual char *GetShadowCopy();                      // slot 6, 0x004F6A90
    virtual IDirect3DIndexBuffer9 *GetD3DIndexBuffer(); // slot 8, 0x00A53690
    virtual void GetMemoryFootprint(int *, int *);
    virtual void OnDeviceReset(IDirect3DDevice9 *);
    virtual void OnDeviceLost(IDirect3DDevice9 *device);
    bool locked;
    char pad1[3];
    IDirect3DIndexBuffer9 *indexBuffer;
    unsigned int usage;
    char *shadowCopy;
    int shadow40, shadow44, shadow48;
};
} // namespace D3DDriver
