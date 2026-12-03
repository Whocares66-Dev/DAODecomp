// The original translation unit of the object 0x00876250..0x00876680 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/MemoryFootprintTally.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace D3DDriver
{
inline D3DTextureMixIn::~D3DTextureMixIn()
{
}

void *GetScratchTexture(int width, int height, unsigned format, unsigned pool);

void *GetScratchTexture(int w, int h, unsigned format, IDirect3DDevice9 *device);

} // namespace D3DDriver

#include "D3DDriver/D3DTextureCubeMap.h"

typedef int(__stdcall *CreateCubeTextureFn)(IDirect3DDevice9 *self, unsigned edgeLength, unsigned levels,
                                            unsigned usage, unsigned format, unsigned pool,
                                            IDirect3DCubeTexture9 **ppCubeTexture, void **pSharedHandle);

typedef void *(__thiscall *ManagerVfn)(void *self);

typedef void(__stdcall *LockFace5Fn)(void *self, unsigned, unsigned, unsigned, unsigned);

typedef void(__stdcall *LockFace6Fn)(void *self, unsigned, unsigned, unsigned, unsigned, unsigned);

namespace D3DDriver
{
void *GetScratchTexture(int w, int h, unsigned format, unsigned usage);

}

__forceinline unsigned CubeFaceFlags(unsigned a)
{
    return ((a & 1) ? 0x2000 : 0) | ((a & 2) ? 0x0010 : 0) | ((a & 4) ? 0x4000 : 0) | ((a & 8) ? 0x8000 : 0) |
           ((a & 0x10) ? 0x1000 : 0) | ((a & 0x20) ? 0x0800 : 0);
}

namespace D3DDriver
{
void *GetScratchTexture(int w, int h, unsigned format, void *device);

}

#include "D3DDriver/D3DTextureVolume.h"
#include "Graphics/RenderTarget.h"

// From src/Rendering/0x00876250_D3DDriver_D3DTexture2D_LockLevel.cpp
// FUNCTION: 0x00876250
void D3DDriver::D3DTexture2D::LockLevel(int level, int *rect, Graphics::LockedRect *out, unsigned mask)
{
    if (pool == 0)
    {
        int w = width >> level;
        int h = height >> level;
        if (!((unsigned)w > 0u))
        {
            w = 1;
        }
        if (!((unsigned)h > 0u))
        {
            h = 1;
        }
        void *m = D3DGraphicsDriverManager::Get();
        typedef void *(__thiscall * VFn)(void *);
        void *dev = ((VFn)(*(void ***)m)[7])(m);
        unsigned fmt2 = (unsigned)(size_t)((VFn)(*(void ***)dev)[62])(dev);
        void *scratch = GetScratchTexture(w, h, format, fmt2);
        unsigned flags = mask & 1;
        flags += flags;
        flags |= mask & 0xc;
        flags = flags * 16;
        flags |= mask & 0x10;
        flags *= 4;
        flags |= mask & 0x20;
        flags *= 8;
        flags |= mask & 2;
        flags *= 8;
        typedef long(__stdcall * LockFn)(void *, unsigned, void *, void *, unsigned);
        ((LockFn)(*(void ***)scratch)[19])(scratch, 0, out, 0, flags);
        return;
    }
    unsigned flags = mask & 1;
    flags += flags;
    flags |= mask & 0xc;
    flags = flags * 16;
    flags |= mask & 0x10;
    flags *= 4;
    flags |= mask & 0x20;
    flags *= 8;
    flags |= mask & 2;
    flags *= 8;
    typedef long(__stdcall * LockFn2)(void *, int, void *, void *, unsigned);
    ((LockFn2)(*(void ***)deviceTexture)[19])(deviceTexture, level, out, rect, flags);
}

// From src/Rendering/0x00876350_D3DDriver_D3DTextureCubeMap_LockFace.cpp
// FUNCTION: 0x00876350
void D3DDriver::D3DTextureCubeMap::LockFace(unsigned a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5)
{
    if (pool == 0)
    {
        unsigned size = (unsigned)((int)edgeLength >> (int)a2);
        if (!(size > 0))
        {
            size = 1;
        }
        void *mgr = D3DGraphicsDriverManager::Get();
        void *drv = ((ManagerVfn)(*(void ***)mgr)[7])(mgr);
        unsigned v = (unsigned)((ManagerVfn)(*(void ***)drv)[62])(drv);
        void *tex = GetScratchTexture(size, size, format, v);
        unsigned f = CubeFaceFlags(a5);
        ((LockFace5Fn)(*(void ***)tex)[19])(tex, 0, a4, 0, f);
        return;
    }
    unsigned f = CubeFaceFlags(a5);
    ((LockFace6Fn)(*(void ***)deviceTexture)[19])(deviceTexture, a1, a2, a4, a3, f);
}

// From src/Rendering/0x00876450_D3DDriver_D3DTexture2D_UnlockLevel.cpp
// FUNCTION: 0x00876450
void D3DDriver::D3DTexture2D::UnlockLevel(int level)
{
    if (pool == 0)
    {
        int w = width >> level;
        int h = height >> level;
        if ((unsigned)w <= 0)
        {
            w = 1;
        }
        if ((unsigned)h <= 0)
        {
            h = 1;
        }
        D3DGraphicsDriverManager *mgr = D3DGraphicsDriverManager::Get();
        void *a = ((void *(__thiscall *)(void *))(*(void ***)mgr)[7])(mgr);
        IDirect3DDevice9 *dev = (IDirect3DDevice9 *)((void *(__thiscall *)(void *))(*(void ***)a)[62])(a);
        IDirect3DTexture9 *scratch = (IDirect3DTexture9 *)GetScratchTexture(w, h, format, dev);
        ((void(__stdcall *)(IDirect3DTexture9 *, unsigned))(*(void ***)scratch)[20])(scratch, 0);
        void *scratchSurf;
        ((void(__stdcall *)(IDirect3DTexture9 *, unsigned, void **))(*(void ***)scratch)[18])(scratch, 0, &scratchSurf);
        void *levelSurf;
        ((void(__stdcall *)(IDirect3DTexture9 *, int, void **))(*(void ***)deviceTexture)[18])(deviceTexture, level,
                                                                                               &levelSurf);
        ((void(__stdcall *)(IDirect3DDevice9 *, void *, void *, void *, void *))(*(void ***)dev)[30])(dev, scratchSurf,
                                                                                                      0, levelSurf, 0);
        ((unsigned(__stdcall *)(void *))(*(void ***)scratchSurf)[2])(scratchSurf);
        ((unsigned(__stdcall *)(void *))(*(void ***)levelSurf)[2])(levelSurf);
    }
    else
    {
        ((void(__stdcall *)(IDirect3DTexture9 *, unsigned))(*(void ***)deviceTexture)[20])(deviceTexture, level);
    }
}

// From src/Rendering/0x00876530_D3DDriver_D3DTextureCubeMap_UnlockFace.cpp
// FUNCTION: 0x00876530
void D3DDriver::D3DTextureCubeMap::UnlockFace(int face, unsigned level)
{
    if (pool == 0)
    {
        int size = (int)edgeLength >> level;
        if (!((unsigned)size > 0))
        {
            size = 1;
        }
        D3DGraphicsDriverManager *mgr = D3DGraphicsDriverManager::Get();
        void *drv = ((void *(__thiscall *)(void *))(*(void ***)mgr)[7])(mgr);
        void *dev = ((void *(__thiscall *)(void *))(*(void ***)drv)[62])(drv);
        void *scratch = GetScratchTexture(size, size, format, dev);
        ((void(__stdcall *)(void *, int))(*(void ***)scratch)[20])(scratch, 0);
        void *scratchSurf;
        ((int(__stdcall *)(void *, unsigned, void **))(*(void ***)scratch)[18])(scratch, 0, &scratchSurf);
        void *cubeSurf;
        ((int(__stdcall *)(void *, int, unsigned, void **))(*(void ***)deviceTexture)[18])(deviceTexture, face, level,
                                                                                           &cubeSurf);
        int srcRect[4];
        srcRect[0] = 0;
        srcRect[1] = 0;
        int destPoint[2];
        destPoint[0] = 0;
        destPoint[1] = 0;
        srcRect[2] = size;
        srcRect[3] = size;
        ((int(__stdcall *)(void *, void *, int *, void *, int *))(*(void ***)dev)[30])(dev, scratchSurf, srcRect,
                                                                                       cubeSurf, destPoint);
        ((int(__stdcall *)(void *))(*(void ***)scratchSurf)[2])(scratchSurf);
        ((int(__stdcall *)(void *))(*(void ***)cubeSurf)[2])(cubeSurf);
    }
    else
    {
        ((void(__stdcall *)(void *, int, unsigned))(*(void ***)deviceTexture)[20])(deviceTexture, face, level);
    }
}

// From src/Rendering/0x00876630_Graphics_RenderTarget_RenderTarget.cpp
// FUNCTION: 0x00876630
Graphics::RenderTarget::~RenderTarget()
{
}

// folded in the exe with Stub::GetDword_0x18 (0x0096BDF0)
int Graphics::RenderTarget::GetWidth()
{
    return width;
}

// folded in the exe with Stub::GetDword_0x20 (0x009601A0), through the D3DTextureMixIn subobject
IDirect3DBaseTexture9 *D3DDriver::D3DTexture2D::GetBaseTexture()
{
    return deviceTexture;
}
