#pragma once
#include "dao_vc8_intrin.h"
#include <new>
#include <wchar.h>
#include <vector>
#include "CLCDOutput.h"

class CEzLcd;

class CEzLcdPage : public CLCDManager
{
  public:
    // +0x70..+0x98: the constructor 0x00898220 stores the parent and the size
    // there and clears both button-state arrays.
    CEzLcd *lcd;   // +0x70: OnLCDButtonDown / OnLCDButtonUp forward each button to it
    int lcdWidth;  // +0x74: CEzLcd::AddNewPage 0x00897BC0 passes CEzLcd::lcdWidth
    int lcdHeight; // +0x78: and CEzLcd::lcdHeight
    int buttonState[4];
    int previousButtonState[4];
    CEzLcdPage(CEzLcd *, int, int);
    ~CEzLcdPage();
    // vftable 0x00B3189C +0x78 / +0x7C: 0x00898140 CEzLcdPage::OnLCDButtonDown,
    // 0x008981B0 CEzLcdPage::OnLCDButtonUp.
    virtual void OnLCDButtonDown(int button);
    virtual void OnLCDButtonUp(int button);
    int SetText(int, const wchar_t *);
    int SetVisible(int, int);  // 0x00898520
    CLCDBase *GetObjectW(int); // 0x00898360
    int SetText(int, const wchar_t *, int);
    int SetBitmap(int, HBITMAP);
    int SetOrigin(int, int, int);
};
struct HBITMAP__;
class CEzLcd
{
  public:
    virtual void OnLCDButtonDown(unsigned);
    virtual void OnLCDButtonUp(unsigned);
    // Initialize 0x00897C80 stores its last two arguments here; CKeyboardLCD::Initialize 0x006C97F0 passes
    // 160 and 43, the lgLcdBitmap160x43x1 screen size.
    int lcdWidth;                    // +0x4
    int lcdHeight;                   // +0x8
    wchar_t name[260];               // +0xC
    CLCDOutput lcdOutput;            // +0x214 (0xD0 bytes)
    CEzLcdPage *page;                // +0x2E4
    std::vector<CEzLcdPage *> pages; // +0x2E8
    int pageCount;                   // +0x2F8
    int currentPageIndex;            // +0x2FC: ShowPage 0x008978D0 stores its index
    int initNeeded;             // +0x300: Initialize sets it, Update 0x00897960 connects while it is set and clears it
    int initSucceeded;          // +0x304: the connect result (Update: result >= 0)
    int buttonState[4];         // +0x308: OnLCDButtonDown / OnLCDButtonUp set and clear one per button bit (1, 2, 4, 8)
    int previousButtonState[4]; // +0x318: Update copies buttonState here
    lgLcdConfigureContext *configureContext; // +0x328: copied into the connect context's onConfigure
    int isPersistent;                        // +0x32C: the connect context's isPersistent
    int isAutostartable;                     // +0x330: the connect context's isAutostartable
    int currentDeviceFamily;                 // +0x334: the family SelectDeviceFamily last opened
    int wantedDeviceFamily;                  // +0x338: SetDeviceFamilyToUse's argument; Update retries it every 2 s
    CEzLcd();
    ~CEzLcd();
    int SetText(int, const wchar_t *);
    int SetBitmap(int, HBITMAP__ *);
    int SetOrigin(int, int, int);
    int SetVisible(int, int);
    int ButtonIsPressed(int);
    int SetAsLCDForegroundApp(int);
    int AddText(int, int, int, int);
    int AddBitmap();
    int ModifyControlsOnPage(int);
    int SetDeviceFamilyToUse(int);
    void Update();
    int AddNewPage();
    int Initialize(const wchar_t *, int, int, lgLcdConfigureContext *, int, int);
    // Additional operations called by CKeyboardLCD (0x008974F0, 0x00897600,
    // 0x008978D0).
    int SelectDeviceFamily(int);
    int IsConnected();
    int ShowPage(int);
};
