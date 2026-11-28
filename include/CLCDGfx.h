#pragma once

#include <windows.h>
#include <string.h>

class CLCDGfx
{
  public:
    CLCDGfx();          // 0x0089B680
    virtual ~CLCDGfx(); // slot 0, 0x0089B960
    void Shutdown();
    HRESULT Initialize(int width, int height);
    int unk4;          // +0x4 own, 1 files [type?]
    int unk8;          // +0x8
    void *unkC;        // +0xC own, 1 files
    BITMAPINFO *unk10; // +0x10 own, 1 files
    HDC unk14;         // +0x14 own, 1 files [width from tsv]
    HBITMAP unk18;     // +0x18 own, 1 files [width from tsv]
    int unk1C;         // +0x1C own, 1 files
    void *unk20;       // +0x20 own, 1 files
};
