// The original translation unit of the object 0x00554430..0x00554D70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/TextureInternal.h"
#include "Graphics/LockFlags.h"
#include "Graphics/Texture2D.h"
#include "Graphics/TextureCubeMap.h"
#include "Graphics/TextureVolume.h"
#include "Multithreading/Mutex.h"
#include <string.h>

int Graphics::TextureInternal::s_totalTextureBytes;

// From src/Rendering/0x00554430_Graphics_LockedRect_LockedRect.cpp
// FUNCTION: 0x00554430
Graphics::LockedRect::LockedRect()
{
    Pitch = 0;
    pBits = 0;
}

// From
// src/Rendering/0x00554440_Graphics_TextureInternal_RegisterTextureMemory.cpp
// FUNCTION: 0x00554440
void Graphics::TextureInternal::RegisterTextureMemory()
{
    int self;
    GetMemoryFootprint(&self, &registeredMemory);
    s_totalTextureBytes += registeredMemory;
}

// From src/Rendering/0x00554470_Graphics_TextureInternal_LockMutex.cpp
// FUNCTION: 0x00554470
void Graphics::TextureInternal::LockMutex()
{
    if (mutex == 0)
    {
        mutex = new Multithreading::Mutex(true, 0);
    }
    mutex->Lock(-1);
}

// From src/Rendering/0x005544F0_Graphics_TextureInternal_UnlockMutex.cpp
// FUNCTION: 0x005544F0
void Graphics::TextureInternal::UnlockMutex()
{
    mutex->Unlock();
}

// From src/Rendering/0x00554500_Graphics_TextureInternal_CopyRectFrom.cpp
// FUNCTION: 0x00554500
bool Graphics::TextureInternal::CopyRectFrom(Texture2D *source, const tagRECT *sourceRect,
                                             const tagRECT *destinationRect, int level, int unused)
{
    return false;
}

// From src/Rendering/0x00554510_Graphics_Texture2D_LockSystemCopy.cpp
// FUNCTION: 0x00554510
void Graphics::Texture2D::GetDynamicData(int level, const tagRECT *rect, LockedRect *locked)
{
    int size = GetBytesPerPixel() * GetHeight() * GetWidth();
    if (systemCopy == 0)
    {
        systemCopy = ::operator new(size);
    }
    locked->Pitch = GetBytesPerPixel() * GetWidth();
    int t1 = GetBytesPerPixel() * rect->left + rect->top * locked->Pitch;
    locked->pBits = static_cast<char *>(systemCopy) + t1;
    int s2 = GetBytesPerPixel() * rect->left;
    int d = (rect->bottom - rect->top) * locked->Pitch - s2;
    lockedSpan = (GetBytesPerPixel() * rect->right - locked->Pitch) + d;
}

// From src/Rendering/0x005545C0_Graphics_Texture2D_UnlockTopLevel.cpp
// FUNCTION: 0x005545C0
bool Graphics::Texture2D::UnlockTopLevel()
{
    UnlockLevel(0);
    return true;
}

// FUNCTION: 0x005545D0 General::Token::`scalar deleting destructor'

// From src/Rendering/0x005545F0_Graphics_TextureInternal_TextureInternal.cpp
// FUNCTION: 0x005545F0
Graphics::TextureInternal::TextureInternal() : nativeTexture(0), registeredMemory(0), flag1C(false), mutex(0)
{
}

// FUNCTION: 0x00554630 [thunk]:Graphics::TextureInternal::`vector deleting destructor'

// From src/Rendering/0x00554640_Graphics_TextureInternal_TextureInternal.cpp
// FUNCTION: 0x00554640
Graphics::TextureInternal::~TextureInternal()
{
    delete mutex;
    mutex = 0;
    if (nativeTexture != 0)
    {
        Graphics::GetSubmitDriver()->DestroyRenderTarget(nativeTexture);
        nativeTexture = 0;
    }
    s_totalTextureBytes -= registeredMemory;
}

// From src/Rendering/0x005546F0_Graphics_TextureCubeMap_TextureCubeMap.cpp
// FUNCTION: 0x005546F0
Graphics::TextureCubeMap::TextureCubeMap() : Graphics::TextureInternal()
{
    this->kind = 2;
}

// FUNCTION: 0x00554710 [thunk]:Graphics::TextureCubeMap::`vector deleting destructor'

// From src/Rendering/0x00554720_Graphics_TextureCubeMap_TextureCubeMap.cpp
// FUNCTION: 0x00554720
Graphics::TextureCubeMap::~TextureCubeMap()
{
}

// From src/Rendering/0x00554740_Graphics_TextureVolume_TextureVolume.cpp
// FUNCTION: 0x00554740
Graphics::TextureVolume::TextureVolume()
{
    kind = 3;
}

// FUNCTION: 0x00554760 [thunk]:Graphics::TextureVolume::`vector deleting destructor'

// From src/Rendering/0x00554770_Graphics_TextureVolume_TextureVolume.cpp
// FUNCTION: 0x00554770
Graphics::TextureVolume::~TextureVolume()
{
}

// From src/Rendering/0x00554790_Graphics_Texture2D_Texture2D.cpp
// FUNCTION: 0x00554790
Graphics::Texture2D::Texture2D()
{
    systemCopy = 0;
    lockedSpan = 0;
    kind = 1;
}

// FUNCTION: 0x005547C0 [thunk]:Graphics::Texture2D::`vector deleting destructor'

// From src/Rendering/0x005547D0_Graphics_Texture2D_Texture2D.cpp
// FUNCTION: 0x005547D0
Graphics::Texture2D::~Texture2D()
{
    ::operator delete(systemCopy);
    systemCopy = 0;
}

// From src/Rendering/0x00554800_Graphics_Texture2D_WriteLevel.cpp
// FUNCTION: 0x00554800
bool Graphics::Texture2D::WriteLevel(void *src, int level, int unused)
{
    int width = GetWidth() >> level;
    int height = GetHeight() >> level;
    int scene = GetBytesPerPixel();
    LockedRect lr;
    RECT rect;
    rect.top = 0;
    rect.left = 0;
    rect.bottom = height;
    rect.right = width;
    LockLevel(level, &rect, &lr, 0);
    if (lr.pBits == 0)
    {
        UnlockLevel(level);
        return false;
    }
    memcpy(lr.pBits, src, scene * height * width);
    UnlockLevel(level);
    return true;
}

// From src/Rendering/0x005548C0_Graphics_Texture2D_ReadRect.cpp
// FUNCTION: 0x005548C0
bool Graphics::Texture2D::ReadRect(const tagRECT *rect, char *buffer, int level, int unused)
{
    Graphics::LockedRect lr;
    RECT lockRect;
    lockRect.top = 0;
    lockRect.left = 0;
    lockRect.bottom = GetHeight();
    lockRect.right = GetWidth();
    LockLevel(level, &lockRect, &lr, 0);
    char *bits = static_cast<char *>(lr.pBits);
    if (bits == 0)
    {
        UnlockLevel(level);
        return false;
    }
    int pixel = GetBytesPerPixel();
    int count = (rect->right - rect->left + 1) * pixel;
    ECBase::ECString text;
    for (int y = rect->top; y <= rect->bottom; ++y)
    {
        char *src = bits + lr.Pitch * y + rect->left * pixel;
        char *dest = buffer + (y - rect->top) * count;
        memcpy(dest, src, count);
    }
    UnlockLevel(level);
    return true;
}

// From src/Rendering/0x00554A10_Graphics_Texture2D_WriteRect.cpp
// FUNCTION: 0x00554A10
bool Graphics::Texture2D::WriteRect(const tagRECT *rect, char *buffer, int level, int unused)
{
    RECT area;
    LockedRect lr;
    area.top = 0;
    area.left = 0;
    area.bottom = (GetHeight() >> level) - 1;
    area.right = (GetWidth() >> level) - 1;
    LockLevel(level, &area, &lr, 0);
    char *bits = static_cast<char *>(lr.pBits);
    if (bits == 0)
    {
        UnlockLevel(level);
        return false;
    }
    int scene = GetBytesPerPixel();
    int count = (rect->right - rect->left + 1) * scene;
    int y = rect->top;
    if (y <= rect->bottom)
    {
        do
        {
            memcpy(bits + rect->left * scene + y * lr.Pitch, buffer + (y - rect->top) * count, count);
            ++y;
        } while (y <= rect->bottom);
    }
    UnlockLevel(level);
    return true;
}

// From src/Rendering/0x00554B10_Graphics_Texture2D_CopyRectFrom.cpp
// FUNCTION: 0x00554B10
bool Graphics::Texture2D::CopyRectFrom(Texture2D *srcTexture, const tagRECT *srcRect, const tagRECT *dstRect, int level,
                                       int unused)
{
    LockedRect source;
    LockedRect destination;
    srcTexture->LockLevel(level, srcRect, &source, Graphics::LockReadOnly);
    const char *sourceBits = static_cast<const char *>(source.pBits);
    srcTexture->UnlockLevel(level);
    if (sourceBits == 0)
    {
        return false;
    }

    LockLevel(level, dstRect, &destination, 0);
    char *destinationBits = static_cast<char *>(destination.pBits);
    if (destinationBits == 0)
    {
        UnlockLevel(level);
        return false;
    }

    int sourcePitch = source.Pitch;
    int destinationPitch = destination.Pitch;
    int bytesPerUnit = GetBytesPerPixel();
    int height = srcRect->bottom - srcRect->top;
    int width = srcRect->right - srcRect->left;
    if (format == 0x16 || format == 0x17 || format == 0x18 || format == 0x19 || format == 0x1a || format == 0x28)
    {
        height /= 4;
        width /= 4;
    }

    for (int y = 0; y < height; ++y)
    {
        memcpy(destinationBits + y * destinationPitch, sourceBits + y * sourcePitch, width * bytesPerUnit);
    }
    UnlockLevel(level);
    return true;
}

// From src/Rendering/0x00554C50_Graphics_Texture2D_LockTopLevel.cpp
// FUNCTION: 0x00554C50
bool Graphics::Texture2D::LockTopLevel(int *width, int *height, int *pitch, void **bits)
{
    Graphics::LockedRect lr;
    RECT rect;
    rect.top = 0;
    rect.left = 0;
    rect.bottom = GetHeight();
    rect.right = GetWidth();
    LockLevel(0, &rect, &lr, 0);
    if (lr.pBits != 0)
    {
        *bits = lr.pBits;
        *width = GetWidth();
        *height = GetHeight();
        *pitch = lr.Pitch;
        return true;
    }
    return false;
}

void Graphics::TextureInternal::SetFormat(int value)
{
    format = value;
}

// FUNCTION: 0x00554CF0 Graphics::TextureInternal::`scalar deleting destructor'
// FUNCTION: 0x00554D10 Graphics::TextureCubeMap::`scalar deleting destructor'
// FUNCTION: 0x00554D30 Graphics::TextureVolume::`scalar deleting destructor'
// FUNCTION: 0x00554D50 Graphics::Texture2D::`scalar deleting destructor'

// the exe folds this trivial body with Stub::ReturnFalse_12 (0x004137D0)
bool Graphics::TextureInternal::WriteLevel(void *, int, int)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnMinusOne (0x004E13D0)
int Graphics::TextureInternal::GetWidth()
{
    return -1;
}

// the exe folds this trivial body with Stub::ReturnFalse_16 (0x00554620)
bool Graphics::TextureInternal::LockTopLevel(int *, int *, int *, void **)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_16 (0x00554620)
bool Graphics::TextureInternal::ReadRect(const tagRECT *, char *, int, int)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_16 (0x00554620)
bool Graphics::TextureInternal::WriteRect(const tagRECT *, char *, int, int)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool Graphics::TextureInternal::UnlockTopLevel()
{
    return 0;
}

// folded in the exe with Stub::GetDword_0x10 (0x0041F050)
int Graphics::TextureInternal::vf2C()
{
    return format;
}

// folded in the exe with SmartData::Attribute::Get (0x0053CC40)
int Graphics::TextureInternal::GetKind()
{
    return kind;
}

// folded in the exe with Stub::ZeroDwords_0_4_8 (0x0041CAF0)
Graphics::LockedBox::LockedBox()
{
    RowPitch = 0;
    SlicePitch = 0;
    pBits = 0;
}
