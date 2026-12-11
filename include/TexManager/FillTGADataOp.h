#pragma once

#include <windows.h>
#include <string.h>
#include <Graphics/Texture2D.h>

namespace TexManager
{
struct TGAHdr
{
    unsigned char idLength;
    unsigned char colorMapType;
    unsigned char imageType;
    unsigned char colorMapSpec[5];
    short xOrigin;
    short yOrigin;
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
    unsigned int unk0C; // +0x0C, zero in both entries
    unsigned int unk10; // +0x10
};

class TGA
{
  public:
    static bool IsRLETrueColor(const TGAHdr *header); // 0x0084C010
    static bool Is24BitTrueColor(const TGAHdr *header); // 0x0084C430
    static bool Is32BitTrueColor(const TGAHdr *header); // 0x0084C460
    static const TGAFmt *GetFormatInfo(const TGAHdr *header); // 0x0084C490
    static void *DecodeRLE(const unsigned char *pixels, const TGAHdr *header,
                           const TGAFmt *format); // 0x0084C220
    static void *DecodeUncompressed(const unsigned char *pixels, const TGAHdr *header,
                                    const TGAFmt *format); // 0x0084C0F0
};
class FillTGADataOp
{
  public:
    virtual bool Execute();       // new slot 0, matched, 0x0084C4C0
    Graphics::Texture2D *texture; // +0x4
    const void *fileData;         // +0x8
    const TGAHdr *header;         // +0xC
    const TGAFmt *format;         // +0x10
};
} // namespace TexManager
// The pixels follow the 18-byte file header (FillTGADataOp::Execute 0x0084C4C0 adds 0x12 to fileData).
