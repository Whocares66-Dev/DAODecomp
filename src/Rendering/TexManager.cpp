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
#include <d3d9.h>
#include <string.h>
#include <ddraw.h>
#include "Graphics/GraphicsDriver.h"
#include "Graphics/LockedRect.h"

template <> void std::vector<void *>::push_back(void *const &);
template __declspec(noinline) void std::vector<TexManager::TextureLoadTask *>::resize(unsigned int);

extern unsigned int g_streamingThreadId;

namespace TexManager
{
unsigned int *g_threadLoadingSlots[2] = {reinterpret_cast<unsigned int *>(&g_graphicsThreadId), &g_streamingThreadId};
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

// FUNCTION: 0x00844F10
void TexManager::TextureManager::DestroyInstance()
{
    if (s_instance != 0)
    {
        delete s_instance;
        s_instance = 0;
    }
}

// FUNCTION: 0x00AD3AA0 `dynamic initializer for 's_defaultTextureHandle''
// FUNCTION: 0x00AD8BB0 `dynamic atexit destructor for 's_defaultTextureHandle''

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

static __forceinline Math::Vector4f *AsVec4(Math::Float4 *p)
{
    return reinterpret_cast<Math::Vector4f *>(p);
}

// FUNCTION: 0x0084A4D0
template <> bool ChunkPool<TexManager::TextureLoadTask>::Grow(unsigned int count)
{
    unsigned n = count;
    if (count <= 1)
        n = 1;
    TexManager::TextureLoadTask *block =
        static_cast<TexManager::TextureLoadTask *>(::operator new(n * sizeof(TexManager::TextureLoadTask)));
    if (!block)
        return false;
    void *&chunk = reinterpret_cast<void *&>(count);
    chunk = block;
    chunks.push_back(chunk);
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
            *slot = block;
            ++idx;
            ++block;
            --n;
        } while (n != 0);
    }
    return true;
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
    this->texture->LockLevel(0, &rect, &lr, 0);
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

Graphics::TextureCubeMap *CreateCompressedCubeTextureFromDDS(const DDSFileHeader *header, const void *data,
                                                             Graphics::GraphicsDriver *device, const DDSFormat *fmt,
                                                             int keepSmallMips);
} // namespace TexManager
