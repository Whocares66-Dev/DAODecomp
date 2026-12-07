#pragma once

#include <windows.h>
#include <string.h>
#include <Graphics/Texture2D.h>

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

class TGA
{
  public:
    static bool IsRLETrueColor(void *header);       // 0x0084C010
    static bool Is24BitTrueColor(void *header);     // 0x0084C430
    static bool Is32BitTrueColor(void *header);     // 0x0084C460
    static const void *GetFormatInfo(void *header); // 0x0084C490
    static void *DecodeRLE(unsigned char *pixels, void *header,
                           void *format); // 0x0084C220
    static void *DecodeUncompressed(const unsigned char *pixels, const TGAHdr *header,
                                    const TGAFmt *format); // 0x0084C0F0
};
class FillTGADataOp
{
  public:
    virtual bool Execute();       // new slot 0, matched, 0x0084C4C0
    Graphics::Texture2D *texture; // +0x4
    void *fileData;               // +0x8
    unsigned short *header;                 // +0xC
    void *format;                 // +0x10
};
} // namespace TexManager
