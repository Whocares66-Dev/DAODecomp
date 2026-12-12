// The original translation unit of the object 0x0086FED0..0x00870850 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DStateCache.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DResetable.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include "ECMemory/ECMemory.h"
#include "Console/ConsoleString.h"
#include "ECBase/ECString.h"
#include "Graphics/MemoryFootprintTally.h"
#include <string.h>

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

// Folded with D3DIndexStreamDriver and D3DVertexShader. Each resource is at
// +0x10 relative to the D3DResetable subobject.
// FUNCTION: 0x0086FF60
void D3DDriver::D3DVertexStreamDriver::OnDeviceLost(IDirect3DDevice9 *)
{
    IDirect3DVertexBuffer9 *vb = vertexBuffer;
    lost = true;
    if (vb != 0)
    {
        vb->Release();
    }
    vertexBuffer = 0;
}

// FUNCTION: 0x0086FF90
void D3DDriver::D3DIndexStreamDriver::OnDeviceReset(IDirect3DDevice9 *target)
{
    if (lost)
    {
        lost = false;
        IDirect3DIndexBuffer9 *ib = 0;
        target->CreateIndexBuffer(length, usage, format, D3DPOOL_DEFAULT, &ib, 0);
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
    void *data;
    vb->Lock(offset, size, &data, m);
    return data;
}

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
    void *data;
    buffer->Lock(offset, size, &data, mapped);
    return data;
}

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

// FUNCTION: 0x008701C0
void D3DDriver::D3DVertexStreamDriver::ResetFrequency(D3DStateCache *cache, int stream)
{
    cache->SetStreamSourceFreq(stream, 1, false);
}

// FUNCTION: 0x008701E0
void D3DDriver::D3DVertexStreamDriver::GetMemoryFootprint(int *objectBytes, int *bufferBytes)
{
    *objectBytes = 0;
    *bufferBytes = 0;
    *objectBytes += sizeof(*this);
    *objectBytes = bufferSize + *objectBytes;
    *bufferBytes += bufferSize;
}

// FUNCTION: 0x00870210
void D3DDriver::D3DIndexStreamDriver::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += sizeof(*this);
    *size = *size + length;
    *extra += length;
}

// FUNCTION: 0x00870240 D3DDriver::D3DVertexStream::~D3DVertexStream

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

// FUNCTION: 0x00870310 [thunk]:D3DDriver::D3DVertexStreamDriver::`vector deleting destructor'
// FUNCTION: 0x00870320 [thunk]:D3DDriver::D3DVertexStreamDriver::`vector deleting destructor'
// FUNCTION: 0x00870330
D3DDriver::D3DVertexStreamDriver::D3DVertexStreamDriver(IDirect3DVertexBuffer9 *vb, unsigned int size,
                                                        unsigned int usage, const void *init, int p5, bool p6, bool p7,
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

// FUNCTION: 0x00870440 D3DDriver::D3DVertexStreamDriver::`scalar deleting destructor'
// FUNCTION: 0x00870460 std::_Tree<std::_Tset_traits<unsigned int,std::less<unsigned int>,std::allocator<unsigned int>,1> >::find
// FUNCTION: 0x008704D0
template <> bool DefaultSet<unsigned int>::Contains(const unsigned int *key)
{
    return set.find(*key) != set.end();
}

// FUNCTION: 0x00870510 std::_Tree<std::_Tset_traits<unsigned int,std::less<unsigned int>,std::allocator<unsigned int>,1> >::_Insert
// FUNCTION: 0x00870710 std::_Tree<std::_Tset_traits<unsigned int,std::less<unsigned int>,std::allocator<unsigned int>,1> >::insert
// FUNCTION: 0x00870780 DefaultSet<unsigned int>::Insert
// FUNCTION: 0x008707A0
void Graphics::MemoryFootprintTally::Add(const void *resource, int bytes)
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
    unsigned int k = reinterpret_cast<unsigned int>(resource);
    if (!seen.Contains(&k))
    {
        counts[idx] += bytes;
        seen.Insert(k);
    }
}

// FUNCTION: 0x00870810
void D3DDriver::D3DVertexStreamDriver::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    tally->Add(vertexBuffer, bufferSize);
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

// FUNCTION: 0x00870830
void D3DDriver::D3DIndexStreamDriver::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    tally->Add(indexBuffer, length);
}
