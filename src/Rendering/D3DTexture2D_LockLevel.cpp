// The original translation unit of the object 0x00876250..0x00876680 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/MemoryFootprintTally.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DTextureVolume.h"
#include "Graphics/RenderTarget.h"

namespace D3DDriver
{
inline D3DTextureMixIn::~D3DTextureMixIn()
{
}

IDirect3DTexture9 *GetScratchTexture(int width, int height, int format, IDirect3DDevice9 *device);

} // namespace D3DDriver

__forceinline unsigned CubeFaceFlags(unsigned a)
{
    return ((a & 1) ? 0x2000 : 0) | ((a & 2) ? 0x0010 : 0) | ((a & 4) ? 0x4000 : 0) | ((a & 8) ? 0x8000 : 0) |
           ((a & 0x10) ? 0x1000 : 0) | ((a & 0x20) ? 0x0800 : 0);
}

// From src/Rendering/0x00876250_D3DDriver_D3DTexture2D_LockLevel.cpp
// FUNCTION: 0x00876250
void D3DDriver::D3DTexture2D::LockLevel(int level, const void *rect, Graphics::LockedRect *out, unsigned mask)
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
        D3DGraphicsDriverManager *m = D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *dev = m->GetCurrentDriver();
        IDirect3DDevice9 *d3dDev = static_cast<IDirect3DDevice9 *>(dev->GetDevice());
        IDirect3DTexture9 *scratch = GetScratchTexture(w, h, (int)format, d3dDev);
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
        scratch->LockRect(0, (D3DLOCKED_RECT *)out, 0, flags);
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
    deviceTexture->LockRect(level, (D3DLOCKED_RECT *)out, (const RECT *)rect, flags);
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
        D3DGraphicsDriverManager *mgr = D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *drv = mgr->GetCurrentDriver();
        IDirect3DDevice9 *d3dDev = static_cast<IDirect3DDevice9 *>(drv->GetDevice());
        IDirect3DTexture9 *tex = GetScratchTexture(size, size, (int)format, d3dDev);
        unsigned f = CubeFaceFlags(a5);
        tex->LockRect(0, (D3DLOCKED_RECT *)a4, 0, f);
        return;
    }
    unsigned f = CubeFaceFlags(a5);
    deviceTexture->LockRect((D3DCUBEMAP_FACES)a1, a2, (D3DLOCKED_RECT *)a4, (const RECT *)a3, f);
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
        Graphics::GraphicsDriver *a = mgr->GetCurrentDriver();
        IDirect3DDevice9 *dev = static_cast<IDirect3DDevice9 *>(a->GetDevice());
        IDirect3DTexture9 *scratch = GetScratchTexture(w, h, (int)format, dev);
        scratch->UnlockRect(0);
        IDirect3DSurface9 *scratchSurf;
        scratch->GetSurfaceLevel(0, &scratchSurf);
        IDirect3DSurface9 *levelSurf;
        deviceTexture->GetSurfaceLevel(level, &levelSurf);
        dev->UpdateSurface(scratchSurf, 0, levelSurf, 0);
        scratchSurf->Release();
        levelSurf->Release();
    }
    else
    {
        deviceTexture->UnlockRect(level);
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
        Graphics::GraphicsDriver *drv = mgr->GetCurrentDriver();
        IDirect3DDevice9 *dev = static_cast<IDirect3DDevice9 *>(drv->GetDevice());
        IDirect3DTexture9 *scratch = GetScratchTexture(size, size, (int)format, dev);
        scratch->UnlockRect(0);
        IDirect3DSurface9 *scratchSurf;
        scratch->GetSurfaceLevel(0, &scratchSurf);
        IDirect3DSurface9 *cubeSurf;
        deviceTexture->GetCubeMapSurface((D3DCUBEMAP_FACES)face, level, &cubeSurf);
        RECT srcRect;
        srcRect.left = 0;
        srcRect.top = 0;
        POINT destPoint;
        destPoint.x = 0;
        destPoint.y = 0;
        srcRect.right = size;
        srcRect.bottom = size;
        dev->UpdateSurface(scratchSurf, &srcRect, cubeSurf, &destPoint);
        scratchSurf->Release();
        cubeSurf->Release();
    }
    else
    {
        deviceTexture->UnlockRect((D3DCUBEMAP_FACES)face, level);
    }
}

// From src/Rendering/0x00876630_Graphics_RenderTarget_RenderTarget.cpp
// FUNCTION: 0x00876630
inline Graphics::RenderTarget::~RenderTarget()
{
}

#pragma inline_depth(0)
void EmitRenderTargetDestructor(Graphics::RenderTarget *p)
{
    p->Graphics::RenderTarget::~RenderTarget();
}
#pragma inline_depth()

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
