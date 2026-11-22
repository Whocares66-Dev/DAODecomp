#pragma once
#include <windows.h>
#include <stdarg.h>
#include <stddef.h>
#define STDWSTRING_GS_BUFFER
#include <LocString.h>
void __cdecl _invalid_parameter_noinfo();
void* __cdecl operator new(unsigned int);
class CEzLcd {
public:
    char pad0[0x33c];
    CEzLcd(); ~CEzLcd();
    void FUN_008974F0(int); int IsConnected();
    void SetAsLCDForegroundApp(int); void ModifyControlsOnPage(int);
    int AddBitmap(); void SetBitmap(int,int); void SetOrigin(int,int,int);
    void AddNewPage(); int AddText(int,int,int,int);
    int Initialize(int,int,int,int,int,int);
    int ButtonIsPressed(int); int SetText(int,int); int SetVisible(int,int); void Update();
    void FUN_008978D0(int); void FUN_00897960();
    void FUN_00897440(int,void*); void FUN_00897460(int,int); void FUN_008974A0(int,int);
};

class CKeyboardLCD {
public:
    virtual ~CKeyboardLCD();  // slot 0, 0x005D94F0
    CKeyboardLCD();
    void Refresh();
    static void FormatText(wchar_t* buffer, const wchar_t* format, ...);
    void Initialize();
    void UpdateCharacterInfo(void* party, float dt, unsigned char force);
    void ShowLoading();
    CEzLcd* unk4;  // +0x4 own, 2 files; also: int unk4 (own, 2 files), CEzLcd* unk4 (own, 1 files), ? a120 (used, 1 files)
    int unk8;  // +0x8 own, 2 files; also: ? a124 (used, 1 files)
    int unkC;  // +0xC own, 2 files; also: ? a128 (used, 1 files)
    int unk10;  // +0x10 own, 2 files; also: int a120, a124, a128, a12c (used, 1 files)
    float unk14;  // +0x14 own, 2 files; also: int unk14 (own, 2 files), float f130 (used, 1 files)
    int unk18;  // +0x18 own, 2 files; also: ? a134 (used, 1 files)
    int unk1C;  // +0x1C own, 2 files; also: ? a138 (used, 1 files)
    int unk20;  // +0x20 own, 2 files; also: ? a13c (used, 1 files)
    int unk24;  // +0x24 own, 4 files; also: ? a140 (used, 1 files)
    int unk28;  // +0x28 own, 4 files; also: ? a144 (used, 1 files)
    int unk2C;  // +0x2C own, 4 files; also: int a134, a138, a13c, a140, a144, a148 (used, 1 files)
};
