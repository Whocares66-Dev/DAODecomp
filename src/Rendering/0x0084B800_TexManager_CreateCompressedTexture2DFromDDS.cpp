// Candidate for 0x0084B800 TexManager::CreateCompressedTexture2DFromDDS.
#include <string.h>
#include <windows.h>

#include "Graphics/LockedRect.h"

namespace TexManager {
struct DDSHeader {
    int pad0[2];
    unsigned int flags;
    unsigned int height;
    unsigned int width;
    int pad1[2];
    unsigned int mipCount;
};

struct DDSFormat {
    int pad0;
    int format;
    unsigned int blockDim;
    int pad1;
    int bytesPerBlock;
};

}

namespace Graphics {
class GraphicsDriver {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50(); virtual void unk54(); virtual void unk58(); virtual void unk5C();
    virtual void unk60(); virtual void unk64(); virtual void unk68(); virtual void unk6C();
    virtual void unk70(); virtual void unk74(); virtual void unk78(); virtual void unk7C();
    virtual void unk80(); virtual void unk84(); virtual void unk88(); virtual void unk8C();
    virtual void unk90(); virtual void unk94(); virtual void unk98(); virtual void unk9C();
    virtual void unkA0(); virtual void unkA4();
    virtual int* GetCaps();
};

}
namespace TexManager {
class TextureObject {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50();
    virtual void LockRect(unsigned int level, void* rect, Graphics::LockedRect* locked, int flags);
    virtual void UnlockRect(unsigned int level);
};

class TexturePool {
public:
    TextureObject* AcquireTexture(int width, int height, int levels, int format, int flags);
};

class TextureManager {
public:
    static TextureManager* Get();
    TexturePool* GetPool();
    int GetMipSkip();
};
void* CreateCompressedTexture2DFromDDS(const void* ddsHeader, const void* data, Graphics::GraphicsDriver* device, const DDSFormat* formatInfo, int keepSmallMips);
}

static __forceinline unsigned int MaxU(unsigned int a, unsigned int b) { return a > b ? a : b; }

// FUNCTION: 0x0084B800
void* TexManager::CreateCompressedTexture2DFromDDS(const void* ddsHeader, const void* data, Graphics::GraphicsDriver* device, const DDSFormat* formatInfo, int keepSmallMips)
{
    const DDSFormat* fi = (const DDSFormat*)formatInfo;
    int n;
    const DDSHeader* h = (const DDSHeader*)ddsHeader;
    unsigned int mips = 1;
    unsigned int W = h->width;
    unsigned int H = h->height;
    if ((h->flags & 0x20000) != 0) {
        mips = h->mipCount;
    }
    if (keepSmallMips == 0) {
        for (;;) {
            if ((W >> (mips - 1)) >= 4 && (H >> (mips - 1)) >= 4) {
                break;
            }
            mips--;
        }
    }
    unsigned int size = ((MaxU(fi->blockDim, W) / fi->blockDim) * MaxU(fi->blockDim, H) / fi->blockDim) * fi->bytesPerBlock;

    TexManager::TextureManager* tm = TexManager::TextureManager::Get();
    n = tm->GetMipSkip();
    int lw = (int)W << (n - 1);
    int lh = (int)H << (n - 1);
    Graphics::GraphicsDriver* dev = device;
    int lim1 = dev->GetCaps()[1];
    int lim2 = dev->GetCaps()[2];
    while (lw > lim1 || lh > lim2) {
        n++;
        lw = lw / 2;
        lh = lh / 2;
    }

    const char* pSrc = (const char*)ddsHeader + 0x80;
    unsigned int i;
    unsigned int nm1 = (unsigned int)(n - 1);
    if (mips > nm1) {
      i = 0;
      if (nm1 > 0) {
        do {
            unsigned int w2 = W >> 1;
            if ((w2 & 3) != 0) {
                break;
            }
            unsigned int h2 = H >> 1;
            if ((h2 & 3) != 0) {
                break;
            }
            if (w2 > 0) W = w2; else W = 1;
            if (h2 > 0) H = h2; else H = 1;
            pSrc += size;
            size = ((MaxU(fi->blockDim, W) / fi->blockDim) * MaxU(fi->blockDim, H) / fi->blockDim) * fi->bytesPerBlock;
            mips--;
            i++;
        } while (i < nm1);
      }
    }

    if (W != 0 && H != 0) {
        TexManager::TextureManager* tm2 = TexManager::TextureManager::Get();
        TextureObject* tex = tm2->GetPool()->AcquireTexture(W, H, mips, fi->format, keepSmallMips);
        if (tex != 0) {
            unsigned int k = 0;
            if (mips > 0) {
                do {
                    RECT rc;
                    rc.bottom = H;
                    rc.top = 0;
                    rc.left = 0;
                    rc.right = W;
                    Graphics::LockedRect lr;
                    tex->LockRect(k, &rc, &lr, 0);
                    unsigned int across = (fi->blockDim - rc.left + rc.right - 1) / fi->blockDim;
                    unsigned int rowBytes = across * fi->bytesPerBlock;
                    char* bits = (char*)lr.bits;
                    const char* rowSrc = pSrc;
                    for (unsigned int r = 0; r < (fi->blockDim - rc.top + rc.bottom - 1) / fi->blockDim; ++r) {
                        memcpy(bits, rowSrc, rowBytes);
                        bits += lr.pitch;
                        rowSrc += rowBytes;
                    }
                    tex->UnlockRect(k);
                    unsigned int w2 = W >> 1;
                    if (w2) W = w2; else W = 1;
                    unsigned int h2 = H >> 1;
                    if (h2) H = h2; else H = 1;
                    pSrc += size;
                    size = ((MaxU(fi->blockDim, W) / fi->blockDim) * MaxU(fi->blockDim, H) / fi->blockDim) * fi->bytesPerBlock;
                } while (++k < mips);
            }
            return tex;
        }
    }
    return 0;
}


