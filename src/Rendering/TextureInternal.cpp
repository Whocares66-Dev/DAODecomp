// The original translation unit of the object 0x00554430..0x00554D70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// The original translation unit of the object 0x00554430..0x00554D70 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Graphics/LockedRect.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/TextureInternal.h"
#include "Graphics/Texture2D.h"
#include "Graphics/TextureCubeMap.h"
#include "Graphics/TextureVolume.h"
#include "ECBase/ECString.h"
#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
#include <new>

int Graphics::TextureInternal::s_totalTextureBytes;

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

// From src/Rendering/0x00554430_Graphics_LockedRect_LockedRect.cpp
// FUNCTION: 0x00554430
Graphics::LockedRect::LockedRect()
{
    pitch = 0;
    bits = 0;
}

// From
// src/Rendering/0x00554440_Graphics_TextureInternal_RegisterTextureMemory.cpp
// FUNCTION: 0x00554440
void Graphics::TextureInternal::RegisterTextureMemory()
{
    int self;
    Graphics::IMemoryFootprint *fp = reinterpret_cast<Graphics::IMemoryFootprint *>(reinterpret_cast<char *>(this) + 4);
    fp->GetMemoryFootprint(&self, &registeredMemory);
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
bool Graphics::TextureInternal::CopyRectFrom(Texture2D *source, int *sourceRect, int *destinationRect, int level,
                                             int unused)
{
    return false;
}

// From src/Rendering/0x00554510_Graphics_Texture2D_LockSystemCopy.cpp
// FUNCTION: 0x00554510
void Graphics::Texture2D::GetDynamicData(int level, int *rect, LockedRect *locked)
{
    int size = GetBytesPerPixel() * GetHeight() * GetWidth();
    if (systemCopy == 0)
    {
        systemCopy = ::operator new(size);
    }
    locked->pitch = GetBytesPerPixel() * GetWidth();
    int t1 = GetBytesPerPixel() * rect[0] + rect[1] * locked->pitch;
    locked->bits = (char *)systemCopy + t1;
    int s2 = GetBytesPerPixel() * rect[0];
    int d = (rect[3] - rect[1]) * locked->pitch - s2;
    lockedSpan = (GetBytesPerPixel() * rect[2] - locked->pitch) + d;
}

// From src/Rendering/0x005545C0_Graphics_Texture2D_UnlockTopLevel.cpp
// FUNCTION: 0x005545C0
bool Graphics::Texture2D::UnlockTopLevel()
{
    UnlockLevel(0);
    return true;
}

// From src/Rendering/0x005545F0_Graphics_TextureInternal_TextureInternal.cpp
// FUNCTION: 0x005545F0
Graphics::TextureInternal::TextureInternal() : nativeTexture(0), registeredMemory(0), flag1C(false), mutex(0)
{
}

// From src/Rendering/0x00554640_Graphics_TextureInternal_TextureInternal.cpp
// FUNCTION: 0x00554640
Graphics::TextureInternal::~TextureInternal()
{
    Multithreading::Mutex *m = mutex;
    if (m != 0)
    {
        m->~Mutex();
        operator delete(m);
    }
    mutex = 0;
    if (nativeTexture != 0)
    {
        void *drv = Graphics::GetSubmitDriver();
        typedef void(__thiscall * Fn)(void *, void *);
        Fn f = (Fn)(*(void ***)drv)[0xd8 / 4];
        f(drv, nativeTexture);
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
    int rect[4];
    rect[1] = 0;
    rect[0] = 0;
    rect[3] = height;
    rect[2] = width;
    LockLevel(level, rect, &lr, 0);
    if (lr.bits == 0)
    {
        UnlockLevel(level);
        return false;
    }
    memcpy(lr.bits, src, scene * height * width);
    UnlockLevel(level);
    return true;
}

// From src/Rendering/0x005548C0_Graphics_Texture2D_ReadRect.cpp
// FUNCTION: 0x005548C0
bool Graphics::Texture2D::ReadRect(int *rect, void *buffer, int level, int unused)
{
    Graphics::Texture2D *self = this;
    int lvl = level;
    void *dst = buffer;
    Graphics::LockedRect lr;
    int lockRectBuf[4];
    int *lockRect = (int *)lockRectBuf;
    lockRect[1] = 0;
    lockRect[0] = 0;
    lockRect[3] = self->GetHeight();
    lockRect[2] = self->GetWidth();
    self->LockLevel(lvl, lockRect, &lr, 0);
    void *bits = lr.bits;
    if (bits == 0)
    {
        self->UnlockLevel(lvl);
        return false;
    }
    int pixel = self->GetBytesPerPixel();
    int count = (rect[2] - rect[0] + 1) * pixel;
    ECBase::ECString text;
    for (int y = rect[1]; y <= rect[3]; ++y)
    {
        char *src = (char *)bits + lr.pitch * y + rect[0] * pixel;
        char *dest = (char *)dst + (y - rect[1]) * count;
        memcpy(dest, src, count);
    }
    self->UnlockLevel(lvl);
    return true;
}

// From src/Rendering/0x00554A10_Graphics_Texture2D_WriteRect.cpp
// FUNCTION: 0x00554A10
bool Graphics::Texture2D::WriteRect(int *rect, void *buffer, int level, int unused)
{
    int mip = level;
    int zero = 0;
    int area[4];
    LockedRect lr;
    area[1] = zero;
    area[0] = zero;
    area[3] = (GetHeight() >> mip) - 1;
    area[2] = (GetWidth() >> mip) - 1;
    LockLevel(mip, area, &lr, 0);
    void *bits = lr.bits;
    if (bits == 0)
    {
        UnlockLevel(mip);
        return false;
    }
    int scene = GetBytesPerPixel();
    int count = (rect[2] - rect[0] + 1) * scene;
    int y = rect[1];
    if (y <= rect[3])
    {
        do
        {
            memcpy((char *)bits + rect[0] * scene + y * lr.pitch, (char *)buffer + (y - rect[1]) * count, count);
            ++y;
        } while (y <= rect[3]);
    }
    UnlockLevel(level);
    return true;
}

// From src/Rendering/0x00554B10_Graphics_Texture2D_CopyRectFrom.cpp
// FUNCTION: 0x00554B10
bool Graphics::Texture2D::CopyRectFrom(Texture2D *srcTexture, int *srcRect, int *dstRect, int level, int unused)
{
    LockedRect source;
    LockedRect destination;
    srcTexture->LockLevel(level, srcRect, &source, 2);
    const char *sourceBits = static_cast<const char *>(source.bits);
    srcTexture->UnlockLevel(level);
    if (sourceBits == 0)
    {
        return false;
    }

    LockLevel(level, dstRect, &destination, 0);
    char *destinationBits = static_cast<char *>(destination.bits);
    if (destinationBits == 0)
    {
        UnlockLevel(level);
        return false;
    }

    int sourcePitch = source.pitch;
    int destinationPitch = destination.pitch;
    int bytesPerUnit = GetBytesPerPixel();
    int height = srcRect[3] - srcRect[1];
    int width = srcRect[2] - srcRect[0];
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
    int rect[4];
    rect[1] = 0;
    rect[0] = 0;
    rect[3] = GetHeight();
    rect[2] = GetWidth();
    LockLevel(0, rect, &lr, 0);
    if (lr.bits != 0)
    {
        *bits = lr.bits;
        *width = GetWidth();
        *height = GetHeight();
        *pitch = lr.pitch;
        return true;
    }
    return false;
}

void Graphics::TextureInternal::SetFormat(int value)
{
    format = value;
}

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
bool Graphics::TextureInternal::ReadRect(int *, void *, int, int)
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse_16 (0x00554620)
bool Graphics::TextureInternal::WriteRect(int *, void *, int, int)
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
__declspec(noinline) Graphics::LockedBox::LockedBox() : RowPitch(0), SlicePitch(0), pBits(0)
{
}
