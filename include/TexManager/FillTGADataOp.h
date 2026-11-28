#pragma once

#include <windows.h>
#include <string.h>
#include <Graphics/Texture2D.h>

namespace TexManager
{
struct TGAHdr;
struct TGAFmt;
class TGA
{
  public:
    static bool IsRLETrueColor(void *header);       // 0x0084C010
    static bool Is24BitTrueColor(void *header);     // 0x0084C430
    static bool Is32BitTrueColor(void *header);     // 0x0084C460
    static const void *GetFormatInfo(void *header); // 0x0084C490
    static void *DecodeRLE(void *pixels, void *header,
                           void *format); // 0x0084C220
    static void *DecodeUncompressed(const void *pixels, const TGAHdr *header,
                                    const TGAFmt *format); // 0x0084C0F0
};
class FillTGADataOp
{
  public:
    virtual bool Execute();       // new slot 0, matched, 0x0084C4C0
    Graphics::Texture2D *texture; // +0x4 own, 1 files; also: ? texture (used, 1
                                  // files), void* texture (structs.csv, 1 files)
    void *fileData;               // +0x8 own, 1 files; also: const void* header (used, 1 files)
    void *header;                 // +0xC own, 1 files; also: const void* header2 (used, 1 files)
    void *format;                 // +0x10 own, 1 files; also: TGAFormatInfo* info (used, 1 files)
};
} // namespace TexManager
