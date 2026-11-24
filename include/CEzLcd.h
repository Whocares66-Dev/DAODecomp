#pragma once
#include "dao_vc8_intrin.h"
#include <new>
#include <wchar.h>
#pragma intrinsic(_ReadWriteBarrier)
void __cdecl operator delete(void*);
class CEzLcd;
#include "CLCDOutput.h"
class CEzLcdPage : public CLCDManager { public:
 char pad[0x9c - sizeof(CLCDManager)]; CEzLcdPage(CEzLcd*, int, int); ~CEzLcdPage();
 int SetText(int,int); int SetBitmap(int,int); int SetOrigin(int,int,int); int SetVisible(int,int); int FUN_00897E10(int,int,int,int,int); int FUN_008980A0(int,int);
};
class LogitechLCDState { public: void Reset(); };
struct Pair { int a,b; };
struct Settings { const wchar_t* name; int a,b,c,d,e,f,g,h,i; };
#include <vector>
class CEzLcd { public:
 virtual void vfunction1(unsigned); virtual void vfunction2(unsigned);
 int unk4,unk8; wchar_t name[260]; CLCDOutput lcdOutput; CEzLcdPage* page; std::vector<CEzLcdPage*> pages;
 union { int unk2F8; int pageCount; }; int unk2FC,unk300,unk304;
 union { struct { int unk308,unk30C,unk310,unk314; }; int buttonState[4]; };
 int unk318,unk31C,unk320,unk324; Pair* unk328; int unk32C,unk330,unk334,unk338;
 CEzLcd(); ~CEzLcd(); int SetText(int,int); int SetBitmap(int,int); int SetOrigin(int,int,int); int SetVisible(int,int); int ButtonIsPressed(int); int SetAsLCDForegroundApp(int); int AddText(int,int,int,int); int AddBitmap(); int ModifyControlsOnPage(int); int FUN_00897530(int); void Update();
 __forceinline void AddPage(CLCDManager* const& entry, CEzLcdPage* p) { p->Initialize(); p->SetExpiration(-1); ((std::vector<CLCDManager*>&)pages).push_back(entry); }
 int AddNewPage(); int Initialize(const wchar_t*,int,int,Pair*,int,int);
 // Additional operations called by CKeyboardLCD (0x008974F0, 0x00897600, 0x008978D0).
 int FUN_008974F0(int); int IsConnected(); int FUN_008978D0(int);
};



