#include "PCH/GraphicsPCH.h"
#include <windows.h>
#include <string.h>
#include "TexManager.h"
#include "TexManager/FillTGADataOp.h"
#include "Graphics/GraphicsDriver.h"
#include "Graphics/LockedRect.h"
#include "Graphics/Texture2D.h"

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
