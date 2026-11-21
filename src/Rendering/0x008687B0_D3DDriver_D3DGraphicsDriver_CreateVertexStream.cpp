#include <d3d9.h>
#include <string.h>
namespace D3DDriver {
class D3DGraphicsDriver;
class D3DVertexStreamDriver {
public:
 int pad0[0x50/4];
 D3DVertexStreamDriver(IDirect3DVertexBuffer9*, unsigned int, unsigned int, void*, int, bool, bool, D3DGraphicsDriver*);
};
class D3DGraphicsDriver {
public:
 int pad0[0x100/4];
 IDirect3DDevice9* device;
 D3DVertexStreamDriver* CreateVertexStream(void*, unsigned int, unsigned int, int, bool, bool);
};
}
static __forceinline unsigned int ToUsage(unsigned int flags)
{
    unsigned int usage = ((flags & 1) << 1 | flags & 4) << 6 | flags & 2;
    usage *= 4;
    usage |= flags >> 3 & 1;
    return usage;
}
// FUNCTION: 0x008687B0
D3DDriver::D3DVertexStreamDriver* D3DDriver::D3DGraphicsDriver::CreateVertexStream(void* data, unsigned int size, unsigned int flags, int a4, bool a5, bool a6)
{
 unsigned int length = size;
 unsigned int usage = ToUsage(flags);
 IDirect3DVertexBuffer9* buffer;
 device->CreateVertexBuffer(size, usage, 0, D3DPOOL_DEFAULT, &buffer, 0);

 if (data) {
  void* locked = 0;
  buffer->Lock(0, 0, &locked, 0);
  memcpy(locked, data, length);
  buffer->Unlock();
 }
 return new D3DVertexStreamDriver(buffer, length, usage, data, a4, a5, a6, this);
}



