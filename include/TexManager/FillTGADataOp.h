#pragma once

#include <windows.h>
#include <string.h>
#include <Graphics/LockedRect.h>

class Texture {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21(int level, RECT* rect, Graphics::LockedRect* locked, int flags);
    virtual void Slot22(int level);
};

class TexManager {
public:
    class TGA {
    public:
        static bool IsRLETrueColor(void* header);
        static void* DecodeRLE(void* pixels, void* header, void* format);
        static void* DecodeUncompressed(void* pixels, void* header, void* format);
    };
class FillTGADataOp {
public:
    virtual bool Execute();  // new slot 0, matched, 0x0084C4C0
    Texture* texture;  // +0x4 own, 1 files; also: ? texture (used, 1 files), void* texture (structs.csv, 1 files)
    void* fileData;  // +0x8 own, 1 files; also: const void* header (used, 1 files)
    void* header;  // +0xC own, 1 files; also: const void* header2 (used, 1 files)
    void* format;  // +0x10 own, 1 files; also: TGAFormatInfo* info (used, 1 files)
};
};
