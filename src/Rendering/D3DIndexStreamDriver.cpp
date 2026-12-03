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

// folded in the exe with Stub::GetDword_0x3C (0x004F6A90)
void *D3DDriver::D3DIndexStreamDriver::GetShadowCopy()
{
    return shadowCopy;
}

// folded in the exe with Stub::GetDword_0x34 (0x00A53690)
IDirect3DIndexBuffer9 *D3DDriver::D3DIndexStreamDriver::GetD3DIndexBuffer()
{
    return indexBuffer;
}

// folded in the exe with D3DResetable::OnDeviceLost (0x0086FF60)
void D3DDriver::D3DIndexStreamDriver::OnDeviceLost(int)
{
    IDirect3DIndexBuffer9 *ib = indexBuffer;
    lost = true;
    if (ib != 0)
    {
        ib->Release();
    }
    indexBuffer = 0;
}
