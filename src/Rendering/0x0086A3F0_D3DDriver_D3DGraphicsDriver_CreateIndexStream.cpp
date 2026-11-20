#include <d3d9.h>
#include <string.h>
namespace D3DDriver {
class D3DGraphicsDriver;
class D3DIndexStreamDriver {
public:
    int pad0[0x4c / 4];
    D3DIndexStreamDriver(IDirect3DIndexBuffer9*, unsigned int, unsigned int, unsigned int, const void*, D3DGraphicsDriver*);
};
class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;
    D3DIndexStreamDriver* CreateIndexStream(const void*, unsigned int, unsigned int, unsigned int);
};
}
static inline unsigned int ToUsage(unsigned int flags)
{
    unsigned int usage = ((flags & 1) << 1 | flags & 4) << 6 | flags & 2;
    usage *= 4;
    usage |= flags >> 3 & 1;
    return usage;
}
// FUNCTION: 0x0086A3F0
D3DDriver::D3DIndexStreamDriver* D3DDriver::D3DGraphicsDriver::CreateIndexStream(const void* initial, unsigned int size, unsigned int flags, unsigned int fmtIndex)
{
    static const unsigned int s_indexFormatToD3D[2] = { 0x65, 0x66 };
    D3DFORMAT fmt = (D3DFORMAT)s_indexFormatToD3D[fmtIndex];
    unsigned int usage = ToUsage(flags);
    IDirect3DIndexBuffer9* ib;
    device->CreateIndexBuffer(size, usage, fmt, D3DPOOL_DEFAULT, &ib, 0);
    if (initial != 0) {
        void* locked = 0;
        ib->Lock(0, 0, &locked, 0);
        memcpy(locked, initial, size);
        ib->Unlock();
    }
    return new D3DIndexStreamDriver(ib, size, usage, fmt, initial, this);
}
