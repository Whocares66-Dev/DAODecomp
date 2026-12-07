// The original translation unit of the object 0x0086FED0..0x00870850 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DStateCache.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DResetable.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "ECMemory/ECMemoryFunctions.h"

namespace ECMemory
{

}

void *__cdecl memset(void *dst, int value, unsigned int count);

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

#include "Console/ConsoleString.h"
#include "ECBase/ECString.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <string>
#include "Graphics/MemoryFootprintTally.h"

// From src/App/0x008449A0_Console_ConsoleString_SetText.cpp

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

// From src/Rendering/0x0086FF60_D3DDriver_D3DResetable_OnDeviceLost.cpp
// FUNCTION: 0x0086FF60
void D3DDriver::D3DResetable::OnDeviceLost(int unused)
{
    // 0x0086FF60 is shared by the index/vertex stream and vertex shader tables.
    // Their resource handle lies at +0x10 from the reset subobject, beyond the
    // 12-byte base. Keep this folded implementation without enlarging the base.
    IDirect3DResource9 *&d3dResource = reinterpret_cast<IDirect3DResource9 **>(this)[4];
    IDirect3DResource9 *resource = d3dResource;
    lost = true;
    if (resource != 0)
    {
        resource->Release();
    }
    d3dResource = 0;
}

// From
// src/Rendering/0x0086FF90_D3DDriver_D3DIndexStreamDriver_OnDeviceReset.cpp
// FUNCTION: 0x0086FF90
void D3DDriver::D3DIndexStreamDriver::OnDeviceReset(IDirect3DDevice9 *target)
{
    if (lost)
    {
        lost = false;
        IDirect3DIndexBuffer9 *ib = 0;
        target->CreateIndexBuffer(length, usage, (D3DFORMAT)format, D3DPOOL_DEFAULT, &ib, 0);
        if (shadowCopy != 0 && ib != 0)
        {
            void *data = 0;
            ib->Lock(0, 0, &data, 0);
            memcpy(data, shadowCopy, length);
            ib->Unlock();
            t.flag = false;
        }
        indexBuffer = ib;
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
    buffer->Lock(offset, size, (void **)&flags, mapped);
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
        buffer->Unlock();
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
void D3DDriver::D3DVertexStreamDriver::ResetFrequency(D3DStateCache *cache, int stream)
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
// src/Rendering/0x00870260_D3DDriver_D3DVertexStreamDriver_D3DVertexStreamDriver.cpp
// FUNCTION: 0x00870240 Graphics::RenderStream::~RenderStream
// FUNCTION: 0x00870260
D3DDriver::D3DVertexStreamDriver::~D3DVertexStreamDriver()
{
    IDirect3DVertexBuffer9 *buffer = vertexBuffer;
    buffer->Release();
    operator delete(shadowCopy);
}

// FUNCTION: 0x00870300
int Console::ConsoleString::GetId()
{
    return id;
}

// folded in the exe with Stub::GetAddress_0x4 (0x006EF100)
ECBase::ECString *Console::ConsoleString::GetText()
{
    return &str;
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
    char *dst = static_cast<char *>(::operator new(size));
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

// FUNCTION: 0x008704D0
template <> bool DefaultSet<unsigned int>::Contains(const unsigned int *key)
{
    return set.find(*key) != set.end();
}

// FUNCTION: 0x00870780
template <> void DefaultSet<unsigned int>::Insert(const unsigned int *value)
{
    set.insert(*value);
}

// From src/Rendering/0x008707A0_Graphics_MemoryFootprintTally_Add.cpp
// FUNCTION: 0x008707A0
void Graphics::MemoryFootprintTally::Add(unsigned int key, int bytes)
{
    int idx = 4;
    if (!(flags & 0x10))
    {
        if (flags & 8)
            idx = 3;
        else if (flags & 4)
            idx = 2;
        else if (flags & 2)
            idx = 1;
        else if (flags & 1)
            idx = 0;
    }
    unsigned int k = key;
    if (!seen.Contains(&k))
    {
        counts[idx] += bytes;
        seen.Insert(&k);
    }
}

// From
// src/Rendering/0x00870810_D3DDriver_D3DVertexStreamDriver_CollectResourceFootprint.cpp
// FUNCTION: 0x00870810
void D3DDriver::D3DVertexStreamDriver::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    tally->Add((unsigned int)vertexBuffer, bufferSize);
}

// folded in the exe with Stub::GetDword_0x38 (0x00870300)
char *D3DDriver::D3DVertexStreamDriver::GetShadowCopy()
{
    return shadowCopy;
}

// folded in the exe with the other +0x30 getters (0x004431A0)
IDirect3DVertexBuffer9 *D3DDriver::D3DVertexStreamDriver::GetVertexBuffer()
{
    return vertexBuffer;
}

// From
// src/Rendering/0x00870830_D3DDriver_D3DIndexStreamDriver_CollectResourceFootprint.cpp
// FUNCTION: 0x00870830
void D3DDriver::D3DIndexStreamDriver::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    tally->Add((unsigned int)indexBuffer, length);
}

// folded in the exe with D3DResetable::OnDeviceLost (0x0086FF60)
void D3DDriver::D3DVertexStreamDriver::OnDeviceLost(int)
{
    IDirect3DVertexBuffer9 *vb = vertexBuffer;
    lost = true;
    if (vb != 0)
    {
        vb->Release();
    }
    vertexBuffer = 0;
}
