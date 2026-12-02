// The original translation unit of the object 0x0086FEB0..0x00870020 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DStateCache.h"

namespace ECMemory
{
void Free(void *p);

}

void *__cdecl memset(void *dst, int value, unsigned int count);

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DResetable.h"
#include "D3DDriver/D3DIndexStreamDriver.h"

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
    IDirect3DResource9 *&d3dResource = *reinterpret_cast<IDirect3DResource9 **>(reinterpret_cast<char *>(this) + 0x10);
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
