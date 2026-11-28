#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DStateCache.h"

namespace ECMemory
{
void Free(void *p);
}

void *__cdecl memset(void *dst, int value, unsigned int count);

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

// From
// src/Rendering/0x0086FED0_D3DDriver_D3DVertexStreamDriver_OnDeviceReset.cpp
// FUNCTION: 0x0086FED0
void D3DDriver::D3DVertexStreamDriver::OnDeviceReset(IDirect3DDevice9 *device)
{
    if (lost)
    {
        lost = false;
        IDirect3DVertexBuffer9 *vb = 0;
        device->CreateVertexBuffer(bufferSize, usage, 0, D3DPOOL_DEFAULT, &vb, 0);
        if (shadowCopy && vb)
        {
            void *data = 0;
            vb->Lock(0, 0, &data, 0);
            memcpy(data, shadowCopy, bufferSize);
            vb->Unlock();
            t.flag = false;
        }
        vertexBuffer = vb;
    }
}

// From src/Rendering/0x00870020_D3DDriver_D3DVertexStreamDriver_Lock.cpp
// FUNCTION: 0x00870020
void *D3DDriver::D3DVertexStreamDriver::Lock(unsigned offset, unsigned size, unsigned flags)
{
    if (locked == true)
        return 0;
    locked = true;
    t.flag = true;
    unsigned m = flags & 1;
    m += m;
    m = (m | (flags & 0xc)) * 16;
    m |= flags & 0x10;
    m *= 4;
    m |= flags & 0x20;
    m *= 8;
    m |= flags & 2;
    m *= 8;
    IDirect3DVertexBuffer9 *vb = vertexBuffer;
    vb->Lock(offset, size, (void **)&flags, m);
    return (void *)flags;
}

// From src/Rendering/0x008700A0_D3DDriver_D3DVertexStreamDriver_Unlock.cpp
// FUNCTION: 0x008700A0
void D3DDriver::D3DVertexStreamDriver::Unlock()
{
    if (locked)
    {
        locked = false;
        IDirect3DVertexBuffer9 *vb = vertexBuffer;
        vb->Unlock();
    }
}

// From src/Rendering/0x00870150_D3DDriver_D3DVertexStreamDriver_BindStream.cpp
// FUNCTION: 0x00870150
bool D3DDriver::D3DVertexStreamDriver::BindStream(D3DStateCache *cache, unsigned int stream, int offset, int stride,
                                                  unsigned int flags, bool force)
{
    int mode = frequencyMode;
    if (mode == 1 || (force && mode == 0))
    {
        cache->SetStreamSourceFreq(stream, flags | 0x40000000, false);
    }
    else if (mode == 2)
    {
        cache->SetStreamSourceFreq(stream, 0x80000001, false);
    }
    else if (mode == 0)
    {
        if (streamFrequency != 1)
            cache->SetStreamSourceFreq(stream, streamFrequency, false);
    }
    cache->SetStreamSource(stream, vertexBuffer, offset, stride, false);
    return true;
}

// From
// src/Rendering/0x008701C0_D3DDriver_D3DVertexStreamDriver_ResetFrequency.cpp
// FUNCTION: 0x008701C0
void __stdcall D3DDriver::D3DVertexStreamDriver::ResetFrequency(D3DStateCache *cache, int stream)
{
    cache->SetStreamSourceFreq(stream, 1, false);
}

// From
// src/Rendering/0x008701E0_D3DDriver_D3DVertexStreamDriver_GetMemoryFootprint.cpp
// FUNCTION: 0x008701E0
void D3DDriver::D3DVertexStreamDriver::GetMemoryFootprint(int *objectBytes, int *bufferBytes)
{
    *objectBytes = 0;
    *bufferBytes = 0;
    *objectBytes += 0x50;
    *objectBytes = bufferSize + *objectBytes;
    *bufferBytes += bufferSize;
}

// From
// src/Rendering/0x00870260_D3DDriver_D3DVertexStreamDriver_D3DVertexStreamDriver.cpp
// FUNCTION: 0x00870260
D3DDriver::D3DVertexStreamDriver::~D3DVertexStreamDriver()
{
    IDirect3DVertexBuffer9 *buffer = vertexBuffer;
    buffer->Release();
    operator delete(shadowCopy);
}

// From
// src/Rendering/0x00870330_D3DDriver_D3DVertexStreamDriver_D3DVertexStreamDriver.cpp
// FUNCTION: 0x00870330
D3DDriver::D3DVertexStreamDriver::D3DVertexStreamDriver(IDirect3DVertexBuffer9 *vb, unsigned int size,
                                                        unsigned int usage, void *init, int p5, bool p6, bool p7,
                                                        D3DGraphicsDriver *drv)
    : D3DVertexStream(size), D3DResetable(drv)
{
    locked = false;
    vertexBuffer = vb;
    this->usage = usage;
    frequencyMode = 0;
    streamFrequency = p5;
    if (p6 == true)
        frequencyMode = 2;
    else if (p7 == true)
        frequencyMode = 1;
    void *dst = ::operator new(size);
    shadowCopy = dst;
    if (init != 0)
    {
        memcpy(dst, init, size);
        t.flag = false;
    }
    else
    {
        memset(dst, 0, size);
    }
    pad3C = 0;
    pad40 = 0;
    pad44 = 0;
    unk4 = 9;
}

// From
// src/Rendering/0x00870810_D3DDriver_D3DVertexStreamDriver_CollectResourceFootprint.cpp
// FUNCTION: 0x00870810
void D3DDriver::D3DVertexStreamDriver::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    tally->Add((unsigned int)vertexBuffer, bufferSize);
}
