#pragma once

#include <windows.h>
#include <string.h>
#include <Graphics/Texture2D.h>

namespace TexManager {
    class TGA {
    public:
        static bool IsRLETrueColor(void* header);
        static void* DecodeRLE(void* pixels, void* header, void* format);
        static void* DecodeUncompressed(void* pixels, void* header, void* format);
    };
class FillTGADataOp {
public:
    virtual bool Execute();  // new slot 0, matched, 0x0084C4C0
    Graphics::Texture2D* texture;  // +0x4 own, 1 files; also: ? texture (used, 1 files), void* texture (structs.csv, 1 files)
    void* fileData;  // +0x8 own, 1 files; also: const void* header (used, 1 files)
    void* header;  // +0xC own, 1 files; also: const void* header2 (used, 1 files)
    void* format;  // +0x10 own, 1 files; also: TGAFormatInfo* info (used, 1 files)
};
}
