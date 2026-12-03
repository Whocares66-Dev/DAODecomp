#include <math.h>
#include "dao_vc8_intrin.h"
#include "Math/Float4.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <windows.h>
#include "TexManager.h"
#include "TexManager/DDS.h"
#include "TexManager/DDSResourceHelper.h"
#include "TexManager/FillTGADataOp.h"
#include "TexManager/PendingLoads.h"
#include "TexManager/TexturePool.h"
#include "ChunkPool.h"
#include "TexManager/TextureLoadTask.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Graphics/Texture.h"
#include "Graphics/TextureCubeMap.h"
#include "Graphics/TextureVolume.h"
#include "Stub.h"
#include <d3d9.h>
#include <string.h>

template <> void std::vector<void *>::push_back(void *const &);
template __declspec(noinline) void std::vector<TexManager::TextureLoadTask *>::resize(unsigned int);

extern unsigned int g_streamingThreadId;

namespace TexManager
{
unsigned int *g_threadLoadingSlots[2] = {reinterpret_cast<unsigned int *>(&g_graphicsThreadId),
                                         reinterpret_cast<unsigned int *>(&g_streamingThreadId)};
ECBase::ECString g_threadLoadingNames[2];
bool g_asyncLoadingEnabled;
bool g_texturePoolEnabled;

// VC8 passes the manager in ecx and this one-word handle reference on the
// stack.
struct TextureReference
{
    TextureManager::TexturePtr *handle;
};
void __fastcall ColorizeMipLevels(TextureManager *manager, TextureReference texture);
Graphics::TextureVolume *CreateVolumeTextureFallback(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                                     const DDSFormat *, int);

Graphics::TextureCubeMap *CreateCompressedCubeTextureFromDDS(const DDSFileHeader *, const void *,
                                                             Graphics::GraphicsDriver *, const DDSFormat *, int);
void *CreateCompressedVolumeTextureFromDDS(const DDSFileHeader *, const void *, Graphics::GraphicsDriver *,
                                           const DDSFormat *, int);
} // namespace TexManager

ECBase::ECString g_gpuMemoryOverTextureName(L"gpumemoryover.dds");
ECBase::ECString g_imageExtensionDds(L".dds");
ECBase::ECString g_imageExtensionTga(L".tga");
ECBase::ECString g_imageExtensionPng(L".png");
ECBase::ECString g_imageExtensionJpg(L".jpg");

// Built at startup (0x00AD3AA0; atexit destructor 0x00AD8BB0), right before TexManager::g_texturePoolEnabled.
#pragma bss_seg(push, ".bss$tm0")
static Multithreading::SynchSafePointer<Graphics::Texture> s_defaultTextureHandle(0);
#pragma bss_seg(pop)

// FUNCTION: 0x00AD3AA0 `dynamic initializer for 's_defaultTextureHandle''
// FUNCTION: 0x00AD8BB0 `dynamic atexit destructor for 's_defaultTextureHandle''
extern const int DAT_00B2B4C0;

namespace TexManager
{
struct TGAHdr
{
    int prefix[3];
    unsigned short width;
    unsigned short height;
    unsigned char bpp;
    unsigned char desc;
};

struct TGAFmt
{
    int srcBpp;
    int dstBpp;
    int format;
};
} // namespace TexManager

namespace
{
using TexManager::TGAFmt;
using TexManager::TGAHdr;

__forceinline unsigned MaxU(unsigned a, unsigned b)
{
    return a > b ? a : b;
}
} // namespace

// 0x00844F90 and 0x00844FA0 (folded getters), out of line but visible to the callers below.
__declspec(noinline) inline int TexManager::TextureManager::GetMipSkip()
{
    return mipSkip;
}

__declspec(noinline) inline TexManager::TexturePool *TexManager::TextureManager::GetTexturePool()
{
    return texturePool;
}

__declspec(noinline) inline Graphics::TextureInternal *Graphics::Texture::GetNativeTexture()
{
    return reinterpret_cast<Graphics::TextureInternal *>(nativeTexture);
}

__declspec(noinline) inline unsigned int Graphics::TextureInternal::GetLevels()
{
    return levels;
}

static __forceinline Graphics::TextureInternal *GetInternal(Multithreading::SynchSafePointer<Graphics::Texture> *t)
{
    return t->Get()->GetNativeTexture();
}

static __forceinline void Product(int a, int b, int &out, int &height)
{
    out = (int)((__int64)a * b);
    height = a;
}

struct DimensionsResult
{
    int w, h;
};
static __forceinline DimensionsResult Dimensions(Multithreading::SynchSafePointer<Graphics::Texture> *texture)
{
    DimensionsResult r;
    r.w = GetInternal(texture)->GetWidth();
    r.h = GetInternal(texture)->GetHeight();
    if (r.w == -1)
    {
        r.w = GetInternal(texture)->GetEdgeLength();
        r.h = r.w;
    }
    return r;
}

// FUNCTION: 0x00844ED0
void TexManager::SetThreadLoadingName(unsigned int threadId, const ECBase::ECString &name)
{
    int i = 0;
    do
    {
        if (*g_threadLoadingSlots[i] == threadId)
        {
            g_threadLoadingNames[i] = name;
            return;
        }
        i = i + 1;
    } while (i < 2);
}

// FUNCTION: 0x00844F30
void TexManager::EnableAsyncLoading()
{
    g_asyncLoadingEnabled = true;
}

// FUNCTION: 0x00844F40
void TexManager::TextureManager::SetFlag_0xA9(unsigned char flag, const wchar_t *name)
{
    this->flagA9 = flag;
    if (name != 0)
    {
        g_gpuMemoryOverTextureName.Assign(name);
    }
}

// FUNCTION: 0x00844F60
void TexManager::TextureManager::FlushPendingLoads()
{
    this->pendingLoads->WaitAndClear();
}

// FUNCTION: 0x00844F70
void TexManager::TextureManager::SetMipSkip(int mipSkip)
{
    if (this->mipSkip != mipSkip)
    {
        this->mipSkip = mipSkip;
    }
}

// FUNCTION: 0x00844FB0
void TexManager::TextureManager::SetNextTextureSize(int width, int height)
{
    D3DDriver::D3DGraphicsDriverManager *mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    Graphics::GraphicsDriver *drv = mgr->GetCurrentDriver();
    if (drv != 0)
    {
        drv->SetTextureLoadSize(width, height);
    }
}

// FUNCTION: 0x008450A0
int TexManager::TextureManager::GetImageFormat(const ECBase::ECString *wpath)
{
    const ECBase::ECString *s = wpath;
    int result = 4;
    if ((int)s->size() > 4)
    {
        ECBase::ECString ext = s->CheckedSubstring(s->size() - 4, 0xffffffff);
        if (ext.operator==(g_imageExtensionDds))
        {
            result = 0;
        }
        else if (ext.operator==(g_imageExtensionTga))
        {
            result = 1;
        }
        else if (ext.operator==(g_imageExtensionPng))
        {
            result = 2;
        }
        else if (ext.operator==(g_imageExtensionJpg))
        {
            result = 3;
        }
    }
    return result;
}

// FUNCTION: 0x00845190
void __fastcall TexManager::ColorizeMipLevels(TextureManager *, TextureReference reference)
{
    Graphics::Texture2D *tex;
    DimensionsResult dims = Dimensions(reference.handle);
    int w = dims.w, h = dims.h;
    int levels = (int)GetInternal(reference.handle)->GetLevels();
    Math::Float4 c[2];
    c[0].x = 0.0f;
    int count, mipH;
    Product(h, w, count, mipH);
    c[0].y = 255.0f;
    c[0].z = 0.0f;
    c[0].w = 255.0f;
    c[1].x = 255.0f;
    c[1].y = 0.0f;
    c[1].z = 0.0f;
    c[1].w = 255.0f;
    Graphics::GraphicsDriver *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    tex = dev->CreateTexture2D(w, h, levels, 0, 3, 1);
    reference.handle->Get()->ReleaseNative();
    if (levels == 0)
    {
        levels = 1;
    }
    for (int i = 0; i < levels; ++i)
    {
        Graphics::LockedRect lr;
        RECT r;
        r.bottom = mipH;
        r.top = 0;
        r.left = 0;
        r.right = w;
        tex->LockLevel(i, reinterpret_cast<int *>(&r), &lr, 0);
        unsigned int *bits = (unsigned int *)lr.bits;
        float t;
        if (i == 0)
        {
            t = 0.0f;
        }
        else
        {
            t = (float)i / (levels - 1);
            t = sqrtf(t);
            t = sqrtf(t);
        }
        Math::Float4 a;
        Math::Float4 b;
        Math::Float4 sum;
        reinterpret_cast<Math::VectorUA4f *>(
            Math::Vector4f::Scaled_cdecl(reinterpret_cast<Math::Vector4f *>(&b), t,
                                         reinterpret_cast<const Math::Vector4f *>(&c[1])))
            ->Add(&sum, Math::Vector4f::Scaled_cdecl(reinterpret_cast<Math::Vector4f *>(&a), 1.0f - t,
                                                     reinterpret_cast<const Math::Vector4f *>(&c[0])));
        unsigned int color = dev->PackColor(&sum.x);
        for (int k = 0; k < count; ++k)
        {
            bits[k] = color;
        }
        tex->UnlockLevel(i);
        w = (w + 1) >> 1;
        mipH = (mipH + 1) >> 1;
        count = w * mipH;
    }
    reference.handle->Get()->SetNativeTexture(tex);
}

// FUNCTION: 0x00846B90
TexManager::TextureManager::TexturePtr TexManager::TextureManager::LoadTextureResource(const ECBase::ECString &name,
                                                                                       Resources *resource,
                                                                                       TexturePtr *existing, int flag)
{
    TexturePtr result(0);
    ECBase::ECString path;
    if (flag75 == 1)
    {
        if (existing)
        {
            AssignDefaultTexture(*existing);
            return *existing;
        }
    }
    else if (existing)
    {
        existing->Get()->SetOverrideTexture(0);
    }
    path = name;
    int fmt = GetImageFormat(&path);
    if ((unsigned char)resource->LockSource())
    {
        void *data = resource->Data();
        if (data)
        {
            switch (fmt)
            {
            case 0:
            case 4:
                result = (GetResourceTexture(resource));
                if (existing && existing->target && result.target)
                {
                    if (existing->Get()->GetNativeTexture() != result.Get()->GetNativeTexture())
                    {
                        existing->Get()->ReleaseNative();
                        existing->Get()->SetNativeTexture(result.Get()->GetNativeTexture());
                        result.Get()->SetNativeTexture(0);
                        result = (*existing);
                    }
                }
                break;
            case 1:
                result = (LoadTGA(data, existing, flag));
                break;
            case 2:
            case 3:
                result = (LoadWithD3DX(data, resource->Size(), existing, flag));
                break;
            }
            resource->Size();
        }
        resource->UnlockSource();
    }
    if (flag74 == 1 && result.target)
    {
        TextureReference ref = {&result};
        TexManager::ColorizeMipLevels(this, ref);
    }
    return result;
}

// FUNCTION: 0x008474F0
int TexManager::GetTextureWidth(const ECBase::ECString &name)
{
    TextureManager *manager = TextureManager::Get();
    TextureManager::TexturePtr texture = manager->FindCachedTexture(name);
    if (!texture.target)
        return -1;
    Graphics::TextureInternal *native = texture.Get()->GetNativeTexture();
    if (native)
        return native->GetWidth();
    return -1;
}

// FUNCTION: 0x008475B0
int TexManager::GetTextureHeight(const ECBase::ECString &name)
{
    TextureManager *manager = TextureManager::Get();
    TextureManager::TexturePtr texture = manager->FindCachedTexture(name);
    if (!texture.target)
        return -1;
    Graphics::TextureInternal *native = texture.Get()->GetNativeTexture();
    if (native)
        return native->GetHeight();
    return -1;
}

// FUNCTION: 0x00847770
void TexManager::PreloadTexture(TextureManager::TexturePtr *resource, const void *data, unsigned size)
{
    if (resource && data && resource->target)
        TextureManager::Get()->MakeTextureHandle(data, size, resource, false);
}

// FUNCTION: 0x00847870
int TexManager::TextureShape::operator<(const TextureShape &other) const
{
    if (a < other.a || (a == other.a && b < other.b) || (a == other.a && b == other.b && c < other.c) ||
        (a == other.a && b == other.b && c == other.c && d < other.d) ||
        (a == other.a && b == other.b && c == other.c && d == other.d && e < other.e))
        return true;
    return false;
}

// FUNCTION: 0x008478F0
void TexManager::EnableTexturePool()
{
    g_texturePoolEnabled = true;
}

// FUNCTION: 0x0084A4D0
template <> bool ChunkPool<TexManager::TextureLoadTask>::Grow(unsigned int count)
{
    unsigned n = count;
    if (count <= 1)
        n = 1;
    char *block = static_cast<char *>(::operator new(n * sizeof(TexManager::TextureLoadTask)));
    if (!block)
        return false;
    reinterpret_cast<void *&>(count) = block;
    chunks.push_back(reinterpret_cast<void *&>(count));
    ECBase::ECDynArray<TexManager::TextureLoadTask *> &list = records;
    unsigned idx = list.InlineSize();
    list.resize(idx + n);
    if (n > 0)
    {
        count = idx * sizeof(TexManager::TextureLoadTask *);
        do
        {
            TexManager::TextureLoadTask **slot;
            if (list.RawFirst() == 0 || idx >= list.InlineSize())
            {
                slot = &ECBase::ECDynArray<TexManager::TextureLoadTask *>::s_default;
            }
            else
            {
                slot = list.RawFirst();
                _ReadWriteBarrier();
                slot = reinterpret_cast<TexManager::TextureLoadTask **>(reinterpret_cast<char *>(slot) + count);
            }
            _ReadWriteBarrier();
            count += sizeof(TexManager::TextureLoadTask *);
            *slot = reinterpret_cast<TexManager::TextureLoadTask *>(block);
            ++idx;
            block += sizeof(TexManager::TextureLoadTask);
            --n;
        } while (n != 0);
    }
    return true;
}

// FUNCTION: 0x0084AE70
__declspec(noinline) bool __cdecl TexManager::DDS::IsDXT1(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((p[4] & 4) != 0 && *(const int *)(p + 8) == 0x31545844)
        return true;
    return false;
}

// FUNCTION: 0x0084AE90
__declspec(noinline) bool __cdecl TexManager::DDS::IsDXT3(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((p[4] & 4) != 0 && *(const unsigned int *)(p + 8) == 0x33545844)
        return true;
    return false;
}

// FUNCTION: 0x0084AEB0
__declspec(noinline) bool __cdecl TexManager::DDS::IsDXT5(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((p[4] & 4) != 0 && *(const int *)(p + 8) == 0x35545844)
        return true;
    return false;
}

// FUNCTION: 0x0084AED0
__declspec(noinline) bool __cdecl TexManager::DDS::IsATI2(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((p[4] & 4) != 0 && *(const int *)(p + 8) == 0x32495441)
        return true;
    return false;
}

// FUNCTION: 0x0084AEF0
__declspec(noinline) bool __cdecl TexManager::DDS::IsCompressedFormatId(unsigned int formatId)
{
    if (formatId == 0 || formatId == 1 || formatId == 2 || formatId == 9)
        return true;
    return false;
}

// FUNCTION: 0x0084AF10
__declspec(noinline) bool __cdecl TexManager::DDS::IsA8R8G8B8(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((*(const unsigned int *)(p + 4) & 0x40) != 0 && (*(const unsigned int *)(p + 4) & 1) != 0 &&
        *(const int *)(p + 0xc) == 0x20 && *(const int *)(p + 0x10) == 0xff0000 && *(const int *)(p + 0x14) == 0xff00 &&
        *(const int *)(p + 0x18) == 0xff && *(const int *)(p + 0x1c) == (int)0xff000000)
        return true;
    return false;
}

// FUNCTION: 0x0084AF60
__declspec(noinline) bool __cdecl TexManager::DDS::IsR8G8B8(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((*(const unsigned int *)(p + 4) & 0x40) != 0 && (*(const unsigned int *)(p + 4) & 1) == 0 &&
        *(const int *)(p + 0xc) == 0x18 && *(const int *)(p + 0x10) == 0xff0000 && *(const int *)(p + 0x14) == 0xff00 &&
        *(const int *)(p + 0x18) == 0xff)
        return true;
    return false;
}

// FUNCTION: 0x0084AFA0
__declspec(noinline) bool __cdecl TexManager::DDS::IsX8R8G8B8(const void *ddspf)
{
    const unsigned int *p = (const unsigned int *)ddspf;
    if ((p[1] & 0x40) != 0 && (p[1] & 1) == 0 && p[3] == 0x20 && p[4] == 0xff0000 && p[5] == 0xff00 && p[6] == 0xff)
        return true;
    return false;
}

// FUNCTION: 0x0084AFE0
__declspec(noinline) bool __cdecl TexManager::DDS::IsA4R4G4B4(const void *ddspf)
{
    const unsigned int *p = (const unsigned int *)ddspf;
    if ((p[1] & 0x40) != 0 && (p[1] & 1) != 0 && p[3] == 0x10 && p[4] == 0xf00 && p[5] == 0xf0 && p[6] == 0xf &&
        p[7] == 0xf000)
        return true;
    return false;
}

// FUNCTION: 0x0084B020
__declspec(noinline) bool __cdecl TexManager::DDS::IsFloatFourCC(const void *ddspf)
{
    const unsigned char *p = (const unsigned char *)ddspf;
    if ((p[4] & 4) != 0 && (p[8] & 0x71) != 0)
        return true;
    return false;
}

// FUNCTION: 0x0084B040
__declspec(noinline) bool __cdecl TexManager::DDS::IsL8(const void *ddspf)
{
    const int *p = (const int *)ddspf;
    if (p[3] == 8 && p[4] == 0xff && p[5] == 0 && p[6] == 0)
        return true;
    return false;
}

// FUNCTION: 0x0084B070
__declspec(noinline) bool __cdecl TexManager::DDS::IsCubeMap(const unsigned int *caps)
{
    if ((caps[0] & 8) != 0)
    {
        unsigned int f = caps[1];
        if ((f & 0x200) != 0 && (f & 0x400) != 0 && (f & 0x800) != 0 && (f & 0x1000) != 0 && (f & 0x2000) != 0 &&
            (f & 0x4000) != 0 && (f & 0x8000) != 0)
            return true;
    }
    return false;
}

// FUNCTION: 0x0084B0C0
__declspec(noinline) bool __cdecl TexManager::DDS::IsVolume(const unsigned char *ddsHeader)
{
    const unsigned int *p = (const unsigned int *)ddsHeader;
    if ((p[0x70 / 4] & 0x200000) != 0 && p[0x18 / 4] > 0)
    {
        if (p[0x18 / 4] == 1)
            return false;
        return true;
    }
    return false;
}

// FUNCTION: 0x0084B0E0
namespace TexManager
{
unsigned int *__cdecl DDS::GetFormatInfo(const void *pixelFormat)
{
    static const unsigned int s_formatInfo[50] = {
        0, 0x16, 4, 8, 8, 1, 0x18, 4, 0x10, 0x10, 2, 0x1A, 4, 0x10, 0x10, 9, 0x28, 4, 0x10, 0x10, 3, 3,   1, 4, 4,
        4, 4,    1, 3, 4, 5, 4,    1, 4,    4,    6, 0x25, 1, 2,    2,    7, 0x21, 1, 8,    8,    8, 0xC, 1, 1, 1};
    if (IsDXT1(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo);
    }
    if (IsDXT3(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 5);
    }
    if (IsDXT5(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 10);
    }
    if (IsATI2(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 15);
    }
    if (IsA8R8G8B8(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 20);
    }
    if (IsR8G8B8(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 25);
    }
    if (IsX8R8G8B8(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 30);
    }
    if (IsA4R4G4B4(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 35);
    }
    if (IsFloatFourCC(pixelFormat))
    {
        return const_cast<unsigned int *>(s_formatInfo + 40);
    }
    unsigned int mask = IsL8(pixelFormat) ? 0xffffffffu : 0u;
    return (unsigned int *)(mask & (unsigned int)(s_formatInfo + 45));
}
} // namespace TexManager

// FUNCTION: 0x0084B1B0
unsigned int TexManager::LargestPowerOfTwoBelow(unsigned int n)
{
    unsigned int uVar1 = 1;
    unsigned int uVar2 = 2;
    if (uVar2 >= n)
    {
        return uVar1;
    }
    do
    {
        uVar2 = uVar2 * 2;
        uVar1 = uVar1 * 2;
    } while (uVar2 < n);
    return uVar1;
}

// FUNCTION: 0x0084B1D0
Graphics::TextureVolume *TexManager::CreateVolumeTextureFallback(const DDSFileHeader *h, const void *data,
                                                                 Graphics::GraphicsDriver *device,
                                                                 const DDSFormat *formatInfo, int)
{
    int levels = 1;
    unsigned int uVar5 = h->width;
    unsigned int uVar4 = h->height;
    unsigned int uVar6 = h->depth;
    if ((h->flags & 0x20000) != 0)
    {
        levels = h->mipCount;
    }
    unsigned int uVar3 = device->GetCapabilities()->maxVolumeExtent;
    if ((uVar3 & (uVar3 - 1)) != 0)
    {
        uVar3 = LargestPowerOfTwoBelow(uVar3);
    }
    if (uVar5 >= uVar3)
    {
        uVar5 = uVar3;
    }
    if (uVar4 >= uVar3)
    {
        uVar4 = uVar3;
    }
    if (uVar6 >= uVar3)
    {
        uVar6 = uVar3;
    }
    if (levels != 1)
    {
        unsigned int mx = uVar4 > uVar6 ? uVar4 : uVar6;
        unsigned int m;
        if (uVar5 > (uVar4 > uVar6 ? uVar4 : uVar6))
        {
            m = uVar5;
        }
        else
        {
            m = uVar4 > uVar6 ? uVar4 : uVar6;
        }
        for (; m > 0; m = m >> 1)
        {
        }
    }
    return device->CreateVolumeTextureFromMemory(uVar5, uVar4, uVar6, levels, 0, formatInfo->format, h,
                                                 reinterpret_cast<unsigned>(data));
}

// FUNCTION: 0x0084B280
Graphics::Texture2D *TexManager::CreateTexture2DFromDDS(const DDSFileHeader *h, const void *data,
                                                        Graphics::GraphicsDriver *device, const DDSFormat *fi, int arg5)
{
    int maxSkip = TextureManager::Get()->GetMipSkip();
    unsigned int width = h->width;
    unsigned int height = h->height;
    unsigned int mips = 1;
    if (h->flags & 0x20000)
    {
        mips = h->mipCount;
    }
    const char *src = reinterpret_cast<const char *>(h) + 0x80;
    unsigned int count = fi->bpp * height * width;
    unsigned int skip = maxSkip - 1;
    if (mips > skip && skip > 0)
    {
        do
        {
            src += count;
            width = (width + 1) >> 1;
            height = (height + 1) >> 1;
            count = fi->bpp * height * width;
            mips--;
            skip--;
        } while (skip != 0);
    }
    if (width != 0 && height != 0)
    {
        TextureManager *mgr = TextureManager::Get();
        Graphics::Texture2D *tex = static_cast<Graphics::Texture2D *>(static_cast<Graphics::TextureInternal *>(
            mgr->GetTexturePool()->AcquireTexture(width, height, mips, fi->format, arg5)));
        if (tex != 0)
        {
            for (unsigned int level = 0; level < mips; level++)
            {
                Graphics::LockedRect lr;
                RECT rc;
                rc.top = 0;
                rc.left = 0;
                rc.bottom = height;
                rc.right = width;
                tex->LockLevel(level, reinterpret_cast<int *>(&rc), &lr, 0);
                char *dst = (char *)lr.bits;
                if (fi->id == 4)
                {
                    int j = 0;
                    for (unsigned int i = 0; i < count; i += fi->bpp)
                    {
                        memcpy(dst + j, src + i, 3);
                        j += fi->dstBpp;
                    }
                }
                else
                {
                    memcpy(dst, src, count);
                }
                tex->UnlockLevel(level);
                src += count;
                width = (width + 1) >> 1;
                height = (height + 1) >> 1;
                count = fi->bpp * height * width;
            }
            return tex;
        }
    }
    return 0;
}

// FUNCTION: 0x0084B450
Graphics::TextureCubeMap *TexManager::CreateCubeTextureFromDDS(const DDSFileHeader *header, const void *data,
                                                               Graphics::GraphicsDriver *device,
                                                               const DDSFormat *format, int pool)
{
    unsigned levels = 1;
    if (header->flags & 0x20000)
    {
        levels = header->mipCount;
    }

    unsigned edge = header->width;
    if (edge > static_cast<unsigned>(device->GetCapabilities()->maxTextureWidth) ||
        edge > static_cast<unsigned>(device->GetCapabilities()->maxTextureHeight))
    {
        return 0;
    }
    Graphics::TextureCubeMap *texture = device->CreateTextureCubeMap(header->width, levels, 0, format->format, pool);
    if (!texture)
    {
        return 0;
    }

    const unsigned char *src = reinterpret_cast<const unsigned char *>(header) + 0x80;
    struct
    {
        Graphics::LockedRect locked;
        RECT rect;
    } region;
    unsigned face = 0;
    do
    {
        __assume(format->bpp > 0);
        int width = header->width;
        int height = header->height;
        int byteCount = height * width * format->bpp;
        for (unsigned level = 0; level < levels; ++level)
        {
            region.rect.top = 0;
            region.rect.left = 0;
            region.rect.bottom = height;
            region.rect.right = width;
            texture->LockFace(face, level, reinterpret_cast<unsigned>(&region.rect),
                              reinterpret_cast<unsigned>(&region.locked), 0);

            unsigned char *dst = static_cast<unsigned char *>(region.locked.bits);
            if (format->id == 4)
            {
                unsigned dstOffset = 0;
                for (unsigned srcOffset = 0; srcOffset < static_cast<unsigned>(byteCount); srcOffset += format->bpp)
                {
                    memcpy(dst + dstOffset, src + srcOffset, 3);
                    dstOffset += format->dstBpp;
                }
            }
            else
            {
                memcpy(dst, src, byteCount);
            }
            texture->UnlockFace(face, level);
            src += byteCount;
            width = static_cast<unsigned>(width) >> 1;
            if (!width)
                width = 1;
            height = static_cast<unsigned>(height) >> 1;
            if (!height)
                height = 1;
            __assume(format->bpp > 0);
            byteCount = height * width * format->bpp;
        }
    } while (++face < 6);
    return texture;
}

// FUNCTION: 0x0084B630
Graphics::TextureVolume *TexManager::CreateVolumeTextureFromDDS(const DDSFileHeader *header, const void *data,
                                                                Graphics::GraphicsDriver *volatile device,
                                                                const DDSFormat *format, int arg5)
{
    unsigned width = header->width;
    unsigned height = header->height;
    unsigned depth = header->depth;
    unsigned levels = 1;
    if (header->flags & 0x20000)
    {
        levels = header->mipCount;
    }
    unsigned maxExtent = device->GetCapabilities()->maxVolumeExtent;
    if (width > maxExtent || height > maxExtent || depth > maxExtent)
    {
        return CreateVolumeTextureFallback(header, data, device, format, arg5);
    }

    unsigned byteCount = depth * height * width * format->dstBpp;
    Graphics::TextureVolume *created = const_cast<Graphics::GraphicsDriver *&>(device)->CreateVolumeTexture(
        width, height, depth, levels, 0, format->format);
    Graphics::TextureVolume *volatile texture = created;
    if (!created)
    {
        return 0;
    }

    const unsigned char *src = reinterpret_cast<const unsigned char *>(header) + 0x80;
    device = 0;
    unsigned nextLevel = 0;
    if (nextLevel < levels)
    {
        do
        {
            D3DBOX box;
            box.Left = 0;
            box.Top = 0;
            box.Front = 0;
            box.Right = width;
            box.Bottom = height;
            box.Back = depth;
            D3DLOCKED_BOX locked;
            reinterpret_cast<Stub *>(&locked)->ZeroDwords_0_4_8();
            texture->Lock(reinterpret_cast<unsigned>(const_cast<Graphics::GraphicsDriver *&>(device)), &box, &locked,
                          0);
            memcpy(locked.pBits, src, byteCount);
            texture->Unlock(reinterpret_cast<unsigned>(const_cast<Graphics::GraphicsDriver *&>(device)));

            unsigned halfWidth = width >> 1;
            if (halfWidth)
            {
                width = halfWidth;
            }
            else
            {
                width = 1;
            }
            height >>= 1;
            if (!height)
                height = 1;
            depth >>= 1;
            if (!depth)
                depth = 1;
            src += byteCount;
            byteCount = depth * height * width * format->dstBpp;
            nextLevel = reinterpret_cast<unsigned>(device) + 1;
            device = reinterpret_cast<Graphics::GraphicsDriver *>(nextLevel);
        } while (nextLevel < levels);
        return texture;
    }
    return created;
}

// FUNCTION: 0x0084B7C0
void *__cdecl TexManager::CreateUncompressedTextureFromDDS(const DDSFileHeader *dds, const void *data,
                                                           Graphics::GraphicsDriver *device,
                                                           const DDSFormat *formatInfo, int pool)
{
    bool isVolume = TexManager::DDS::IsVolume((const unsigned char *)dds);
    if (TexManager::DDS::IsCubeMap((const unsigned int *)((char *)dds + 0x6c)))
    {
        return TexManager::CreateCubeTextureFromDDS(dds, data, device, formatInfo, pool);
    }
    if (isVolume)
    {
        return TexManager::CreateVolumeTextureFromDDS(dds, data, device, formatInfo, pool);
    }
    return TexManager::CreateTexture2DFromDDS(dds, data, device, formatInfo, pool);
}

// FUNCTION: 0x0084B800
Graphics::Texture2D *TexManager::CreateCompressedTexture2DFromDDS(const DDSFileHeader *h, const void *data,
                                                                  Graphics::GraphicsDriver *device, const DDSFormat *fi,
                                                                  int keepSmallMips)
{
    int n;
    unsigned int mips = 1;
    unsigned int W = h->width;
    unsigned int H = h->height;
    if ((h->flags & 0x20000) != 0)
    {
        mips = h->mipCount;
    }
    if (keepSmallMips == 0)
    {
        for (;;)
        {
            if ((W >> (mips - 1)) >= 4 && (H >> (mips - 1)) >= 4)
            {
                break;
            }
            mips--;
        }
    }
    unsigned int size = ((MaxU(fi->blockDim, W) / fi->blockDim) * MaxU(fi->blockDim, H) / fi->blockDim) * fi->dstBpp;

    TexManager::TextureManager *tm = TexManager::TextureManager::Get();
    n = tm->GetMipSkip();
    int lw = (int)W << (n - 1);
    int lh = (int)H << (n - 1);
    Graphics::GraphicsDriver *dev = device;
    int lim1 = dev->GetCapabilities()->maxTextureWidth;
    int lim2 = dev->GetCapabilities()->maxTextureHeight;
    while (lw > lim1 || lh > lim2)
    {
        n++;
        lw = lw / 2;
        lh = lh / 2;
    }

    const char *pSrc = reinterpret_cast<const char *>(h) + 0x80;
    unsigned int i;
    unsigned int nm1 = (unsigned int)(n - 1);
    if (mips > nm1)
    {
        i = 0;
        if (nm1 > 0)
        {
            do
            {
                unsigned int w2 = W >> 1;
                if ((w2 & 3) != 0)
                {
                    break;
                }
                unsigned int h2 = H >> 1;
                if ((h2 & 3) != 0)
                {
                    break;
                }
                if (w2 > 0)
                    W = w2;
                else
                    W = 1;
                if (h2 > 0)
                    H = h2;
                else
                    H = 1;
                pSrc += size;
                size = ((MaxU(fi->blockDim, W) / fi->blockDim) * MaxU(fi->blockDim, H) / fi->blockDim) * fi->dstBpp;
                mips--;
                i++;
            } while (i < nm1);
        }
    }

    if (W != 0 && H != 0)
    {
        TextureManager *tm2 = TextureManager::Get();
        Graphics::Texture2D *tex = static_cast<Graphics::Texture2D *>(static_cast<Graphics::TextureInternal *>(
            tm2->GetTexturePool()->AcquireTexture(W, H, mips, fi->format, keepSmallMips)));
        if (tex != 0)
        {
            unsigned int k = 0;
            if (mips > 0)
            {
                do
                {
                    RECT rc;
                    rc.bottom = H;
                    rc.top = 0;
                    rc.left = 0;
                    rc.right = W;
                    Graphics::LockedRect lr;
                    tex->LockLevel(k, reinterpret_cast<int *>(&rc), &lr, 0);
                    unsigned int across = (fi->blockDim - rc.left + rc.right - 1) / fi->blockDim;
                    unsigned int rowBytes = across * fi->dstBpp;
                    char *bits = (char *)lr.bits;
                    const char *rowSrc = pSrc;
                    for (unsigned int r = 0; r < (fi->blockDim - rc.top + rc.bottom - 1) / fi->blockDim; ++r)
                    {
                        memcpy(bits, rowSrc, rowBytes);
                        bits += lr.pitch;
                        rowSrc += rowBytes;
                    }
                    tex->UnlockLevel(k);
                    unsigned int w2 = W >> 1;
                    if (w2)
                        W = w2;
                    else
                        W = 1;
                    unsigned int h2 = H >> 1;
                    if (h2)
                        H = h2;
                    else
                        H = 1;
                    pSrc += size;
                    size = ((MaxU(fi->blockDim, W) / fi->blockDim) * MaxU(fi->blockDim, H) / fi->blockDim) * fi->dstBpp;
                } while (++k < mips);
            }
            return tex;
        }
    }
    return 0;
}

// FUNCTION: 0x0084BF60
void *__cdecl TexManager::CreateCompressedTextureFromDDS(const DDSFileHeader *dds, const void *data,
                                                         Graphics::GraphicsDriver *device, const DDSFormat *formatInfo,
                                                         int pool)
{
    bool isVolume = TexManager::DDS::IsVolume((const unsigned char *)dds);
    if (TexManager::DDS::IsCubeMap((const unsigned int *)((char *)dds + 0x6c)))
    {
        return TexManager::CreateCompressedCubeTextureFromDDS(dds, data, device, formatInfo, pool);
    }
    if (isVolume)
    {
        return TexManager::CreateCompressedVolumeTextureFromDDS(dds, data, device, formatInfo, pool);
    }
    return TexManager::CreateCompressedTexture2DFromDDS(dds, data, device, formatInfo, pool);
}

// FUNCTION: 0x0084BFA0
void *TexManager::MakeTexture(const DDSFileHeader *header, const void *data, Graphics::GraphicsDriver *device, int pool)
{
    if (header->magic == 0x20534444 && header->size == 0x7c && (header->flags & 0x1000) != 0 &&
        (header->flags & 1) != 0)
    {
        const DDSFormat *formatInfo =
            reinterpret_cast<const DDSFormat *>(DDS::GetFormatInfo(reinterpret_cast<const char *>(header) + 0x4C));
        if (formatInfo != 0)
        {
            if (DDS::IsCompressedFormatId(formatInfo->id) == true)
            {
                return CreateCompressedTextureFromDDS(header, data, device, formatInfo, pool);
            }
            return CreateUncompressedTextureFromDDS(header, data, device, formatInfo, pool);
        }
    }
    return 0;
}

// FUNCTION: 0x0084C010
namespace TexManager
{
bool __cdecl TGA::IsRLETrueColor(void *header)
{
    unsigned char local[12] = {0, 0, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    if (memcmp(local, header, 12) == 0)
        return true;
    return false;
}
} // namespace TexManager

// FUNCTION: 0x0084C0F0
namespace TexManager
{
void *__cdecl TGA::DecodeUncompressed(const void *pixels, const TGAHdr *header, const TGAFmt *format)
{
    unsigned row, col, srow, w, ht, srcBpp, dstBpp;
    unsigned char *d;
    const unsigned char *s;
    unsigned size = header->width * header->height * format->dstBpp;
    unsigned pad = format->dstBpp - format->srcBpp;
    bool flip = (header->desc & 0x20) == 0;
    unsigned char *dst = (unsigned char *)::operator new(size);
    if (pad == 0 && !flip)
    {
        memcpy(dst, pixels, header->width * header->height * format->srcBpp);
        return dst;
    }
    d = dst;
    srcBpp = format->srcBpp;
    dstBpp = format->dstBpp;
    w = header->width;
    ht = header->height;
    for (row = 0; row < ht; ++row)
    {
        srow = flip ? (ht - row - 1) : row;
        s = (const unsigned char *)pixels + w * srow * srcBpp;
        for (col = 0; col < header->width; ++col)
        {
            memcpy(d, s, srcBpp);
            if (pad > 0)
            {
                memset(srcBpp + d, 0xff, pad);
            }
            d += dstBpp;
            s += srcBpp;
        }
    }
    return dst;
}
} // namespace TexManager

// FUNCTION: 0x0084C220
namespace TexManager
{
void *__cdecl TGA::DecodeRLE(void *pixels, void *header, void *format)
{
    const unsigned char *src = (const unsigned char *)pixels;
    const TGAHdr *h = (const TGAHdr *)header;
    const TGAFmt *f = (const TGAFmt *)format;
    unsigned size = (unsigned)h->height * (unsigned)h->width * (unsigned)f->dstBpp;
    int pad = f->dstBpp - f->srcBpp;
    unsigned char *p = (unsigned char *)::operator new(size);
    unsigned out = 0;
    if (p != 0)
    {
        unsigned pos = 0;
        unsigned char *dst = (unsigned char *)::operator new(f->srcBpp);
        do
        {
            unsigned char bVar2 = src[pos];
            pos++;
            if (bVar2 < 0x80)
            {
                bVar2 = bVar2 + 1;
                unsigned uVar3 = (unsigned)bVar2;
                if ((unsigned)f->dstBpp * uVar3 + out > size)
                {
                    operator delete(dst);
                    operator delete(p);
                    return 0;
                }
                if (pad == 0)
                {
                    memcpy(p + out, src + pos, (size_t)f->srcBpp * uVar3);
                    out = out + f->srcBpp * uVar3;
                    pos = pos + f->srcBpp * uVar3;
                }
                else
                {
                    for (unsigned short i = 0; i < (unsigned short)bVar2; ++i)
                    {
                        memcpy(p + out, src + pos, (size_t)f->srcBpp);
                        memset(p + f->srcBpp + out, 0xff, (size_t)pad);
                        out = out + f->dstBpp;
                        pos = pos + f->srcBpp;
                    }
                }
            }
            else
            {
                bVar2 = bVar2 + 0x81;
                if ((unsigned)bVar2 * (unsigned)f->dstBpp + out > size)
                {
                    operator delete(dst);
                    operator delete(p);
                    return 0;
                }
                memcpy(dst, src + pos, (size_t)f->srcBpp);
                pos = pos + f->srcBpp;
                if (f->srcBpp == 3)
                {
                    for (unsigned short i = 0; i < (unsigned short)bVar2; ++i)
                    {
                        p[out] = dst[0];
                        p[out + 1] = dst[1];
                        p[out + 2] = dst[2];
                        p[out + 3] = 0xff;
                        out = out + 4;
                    }
                }
                else
                {
                    for (unsigned short i = 0; i < (unsigned short)bVar2; ++i)
                    {
                        p[out] = dst[0];
                        p[out + 1] = dst[1];
                        p[out + 2] = dst[2];
                        p[out + 3] = dst[3];
                        out = out + 4;
                    }
                }
            }
        } while (out < size);
        operator delete(dst);
        return p;
    }
    return 0;
}
} // namespace TexManager

// FUNCTION: 0x0084C430
namespace TexManager
{
bool __cdecl TGA::Is24BitTrueColor(void *header)
{
    if (IsRLETrueColor(header) || ((const unsigned char *)header)[2] == 2)
    {
        if (((const unsigned char *)header)[0x10] == 0x18)
        {
            return true;
        }
    }
    return false;
}
} // namespace TexManager

// FUNCTION: 0x0084C460
namespace TexManager
{
bool __cdecl TGA::Is32BitTrueColor(void *header)
{
    const unsigned char *p = (const unsigned char *)header;
    if (IsRLETrueColor(header) || p[2] == 2)
    {
        if (p[0x10] == 0x20)
        {
            return true;
        }
    }
    return false;
}
} // namespace TexManager

// FUNCTION: 0x0084C490
namespace TexManager
{
const void *__cdecl TGA::GetFormatInfo(void *header)
{
    static const int s_formatInfo[5] = {3, 4, 4, 0, 0};
    if (Is24BitTrueColor(header))
    {
        return s_formatInfo;
    }
    unsigned mask = Is32BitTrueColor(header) ? 0xffffffffu : 0u;
    return (const void *)(mask & (unsigned)&DAT_00B2B4C0);
}
} // namespace TexManager

// FUNCTION: 0x0084C4C0
__declspec(noinline) bool TexManager::FillTGADataOp::Execute()
{
    void *header = this->header;
    unsigned char *pixels = (unsigned char *)this->fileData + 0x12;
    void *pvVar2;
    if (TexManager::TGA::IsRLETrueColor(header))
    {
        pvVar2 = TexManager::TGA::DecodeRLE(pixels, header, this->format);
    }
    else
    {
        pvVar2 = TexManager::TGA::DecodeUncompressed(pixels, static_cast<TGAHdr *>(header),
                                                     static_cast<TGAFmt *>(this->format));
    }
    if (pvVar2 == 0)
    {
        return false;
    }
    Graphics::LockedRect lr;
    RECT rect;
    rect.bottom = ((unsigned short *)this->header)[7];
    rect.top = 0;
    rect.left = 0;
    rect.right = ((unsigned short *)this->header)[6];
    this->texture->LockLevel(0, (int *)&rect, &lr, 0);
    unsigned size = (unsigned)((unsigned short *)this->header)[7] * (unsigned)((unsigned short *)this->header)[6] *
                    *(unsigned *)((char *)this->format + 4);
    memcpy(lr.bits, pvVar2, size);
    this->texture->UnlockLevel(0);
    operator delete(pvVar2);
    return true;
}

TexManager::FillTGADataOp *MakeFillTGADataOp()
{
    return new TexManager::FillTGADataOp;
}

// FUNCTION: 0x0084C590
Graphics::Texture2D *TexManager::CreateTextureFromTGA(void *tgaHeader, Graphics::GraphicsDriver *device)
{
    const TGAFmt *info = static_cast<const TGAFmt *>(TGA::GetFormatInfo(tgaHeader));
    if (info == 0)
    {
        return 0;
    }
    const TGAHdr *hdr = static_cast<const TGAHdr *>(tgaHeader);
    Graphics::Texture2D *tex = device->CreateTexture2D(hdr->width, hdr->height, 0, 4, info->format, 1);
    FillTGADataOp op;
    op.texture = tex;
    op.fileData = tgaHeader;
    op.header = tgaHeader;
    op.format = const_cast<TGAFmt *>(info);
    op.Execute();
    return tex;
}

#include <ddraw.h>
#include "Graphics/GraphicsDriver.h"
#include "Graphics/LockedRect.h"

namespace TexManager
{
static __forceinline unsigned int CompressedSize(unsigned int width, const volatile unsigned int &storedHeight,
                                                 const DDSFormat *fmt)
{
    unsigned int blockSize = fmt->blockDim;
    unsigned int paddedWidth = blockSize;
    if (blockSize <= width)
        paddedWidth = width;
    unsigned int paddedHeight = storedHeight;
    if (blockSize > paddedHeight)
        paddedHeight = blockSize;
    return (((paddedWidth / blockSize) * paddedHeight) / blockSize) * fmt->dstBpp;
}

static __forceinline unsigned MaxU(unsigned a, unsigned b)
{
    return a > b ? a : b;
}

// From src/Rendering/0x0084BD50_TexManager_CreateCompressedCubeTextureFromDDS.cpp
// FUNCTION: 0x0084BD50
Graphics::TextureCubeMap *CreateCompressedCubeTextureFromDDS(const DDSFileHeader *header, const void *data,
                                                             Graphics::GraphicsDriver *device, const DDSFormat *fmt,
                                                             int keepSmallMips)
{
    unsigned int levels = 1;
    unsigned int initialHeight = header->height;
    unsigned int height = initialHeight;
    unsigned int width = header->width;
    if (width <= (unsigned int)device->GetCapabilities()->maxTextureWidth &&
        initialHeight <= (unsigned int)device->GetCapabilities()->maxTextureHeight)
    {
        if (header->flags & 0x20000)
            levels = header->mipCount;
        if (!keepSmallMips)
        {
            while ((width >> (levels - 1)) < 4 || (initialHeight >> (levels - 1)) < 4)
                --levels;
        }

        unsigned int initialCount = CompressedSize(width, height, fmt);
        Graphics::TextureCubeMap *texture =
            device->CreateTextureCubeMap(header->width, levels, 0, fmt->format, keepSmallMips);
        if (texture)
        {
            const char *source = reinterpret_cast<const char *>(header) + sizeof(DWORD) + sizeof(DDSURFACEDESC2);
            for (unsigned int face = 0; face < 6; ++face)
            {
                unsigned int count = initialCount;
                unsigned int mipWidth = header->width;
                height = header->height;
                for (unsigned int level = 0; level < levels; ++level)
                {
                    RECT region;
                    region.bottom = height;
                    region.top = 0;
                    region.left = 0;
                    region.right = mipWidth;
                    Graphics::LockedRect locked;
                    texture->LockFace(face, level, (unsigned int)&region, (unsigned int)&locked, 0);
                    memcpy(locked.bits, source, count);
                    texture->UnlockFace(face, level);
                    unsigned int halfWidth = mipWidth >> 1;
                    if ((int)halfWidth > 0)
                        mipWidth = halfWidth;
                    else
                        mipWidth = 1;
                    unsigned int halfHeight = height >> 1;
                    if ((int)halfHeight > 0)
                        height = halfHeight;
                    else
                        height = 1;
                    source += count;
                    count = ((MaxU(fmt->blockDim, mipWidth) / fmt->blockDim) * MaxU(fmt->blockDim, height) /
                             fmt->blockDim) *
                            fmt->dstBpp;
                }
            }
            return texture;
        }
    }
    return 0;
}
} // namespace TexManager
