#include "D3DDriver/D3DIndexStreamDriver.h"

namespace ECMemory
{
void Free(void *p);
}

// From
// src/Rendering/0x0086A220_D3DDriver_D3DIndexStreamDriver_D3DIndexStreamDriver.cpp
// FUNCTION: 0x0086A220
D3DDriver::D3DIndexStreamDriver::D3DIndexStreamDriver(IDirect3DIndexBuffer9 *buffer, unsigned int size,
                                                      unsigned int usageFlags, unsigned int fmt, const void *initial,
                                                      D3DGraphicsDriver *driver)
    : D3DIndexStream(size, fmt), D3DResetable(driver)
{
    locked = false;
    indexBuffer = buffer;
    usage = usageFlags;
    void *dst = ::operator new(size);
    shadowCopy = dst;
    if (initial != 0)
    {
        memcpy(dst, initial, size);
        t.flag = false;
    }
    else
    {
        memset(dst, 0, size);
    }
    unk4 = 10;
    shadow40 = 0;
    shadow44 = 0;
    shadow48 = 0;
}

// From
// src/Rendering/0x0086A330_D3DDriver_D3DIndexStreamDriver_D3DIndexStreamDriver.cpp
// FUNCTION: 0x0086A330
D3DDriver::D3DIndexStreamDriver::~D3DIndexStreamDriver()
{
    IDirect3DIndexBuffer9 *buffer = indexBuffer;
    buffer->Release();
    operator delete(shadowCopy);
}

// From src/Rendering/0x008700C0_D3DDriver_D3DIndexStreamDriver_Lock.cpp
// FUNCTION: 0x008700C0
void *D3DDriver::D3DIndexStreamDriver::Lock(unsigned int offset, unsigned int size, unsigned int flags)
{
    locked = true;
    t.flag = true;
    IDirect3DIndexBuffer9 *buffer = indexBuffer;
    unsigned int a = (flags & 1) * 2;
    a = (a | (flags & 0xc)) * 16;
    a = (a | (flags & 0x10)) * 4;
    a = (a | (flags & 0x20)) * 8;
    unsigned int mapped = (a | (flags & 2)) * 8;
    void *const *vtbl = *(void *const *const *)buffer;
    ((int(__stdcall *)(IDirect3DIndexBuffer9 *, unsigned int, unsigned int, unsigned int *, unsigned int))vtbl[11])(
        buffer, offset, size, &flags, mapped);
    return (void *)flags;
}

// From src/Rendering/0x00870130_D3DDriver_D3DIndexStreamDriver_Unlock.cpp
// FUNCTION: 0x00870130
void D3DDriver::D3DIndexStreamDriver::Unlock()
{
    if (locked)
    {
        locked = false;
        IDirect3DIndexBuffer9 *buffer = indexBuffer;
        void *const *vtbl = *(void *const *const *)buffer;
        ((void(__stdcall *)(IDirect3DIndexBuffer9 *))vtbl[12])(buffer);
    }
}

// From
// src/Rendering/0x00870210_D3DDriver_D3DIndexStreamDriver_GetMemoryFootprint.cpp
// FUNCTION: 0x00870210
void D3DDriver::D3DIndexStreamDriver::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x4c;
    *size = *size + length;
    *extra += length;
}

// From
// src/Rendering/0x00870830_D3DDriver_D3DIndexStreamDriver_CollectResourceFootprint.cpp
// FUNCTION: 0x00870830
void D3DDriver::D3DIndexStreamDriver::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    tally->Add((unsigned int)indexBuffer, length);
}

// folded in the exe with Stub::GetDword_0x3C (0x004F6A90)
void * D3DDriver::D3DIndexStreamDriver::GetShadowCopy()
{
    return shadowCopy;
}

// folded in the exe with Stub::GetDword_0x34 (0x00A53690)
IDirect3DIndexBuffer9 * D3DDriver::D3DIndexStreamDriver::GetD3DIndexBuffer()
{
    return indexBuffer;
}
