// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CEzLcd.h"
#include <stddef.h>
#pragma hdrstop

void __cdecl _invalid_parameter_noinfo();

void __cdecl operator delete(void *);

extern "C" void _ReadWriteBarrier();

typedef unsigned long DWORD;

__declspec(dllimport) DWORD __stdcall GetTickCount();

struct TimerInit
{
    ~TimerInit()
    {
    }
    operator DWORD()
    {
        return GetTickCount();
    }
};

__forceinline void *operator new(unsigned int, CEzLcdPage *ptr)
{
    return ptr;
}

namespace
{
typedef CEzLcd StdLayoutClass0;
typedef char StdOffset0_unk8[offsetof(StdLayoutClass0, unk8) == 0x8 ? 1 : -1];
typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0xC ? 1 : -1];
typedef char StdOffset0_lcdOutput[offsetof(StdLayoutClass0, lcdOutput) == 0x214 ? 1 : -1];
typedef char StdOffset0_page[offsetof(StdLayoutClass0, page) == 0x2E4 ? 1 : -1];
typedef char StdOffset0_pages[offsetof(StdLayoutClass0, pages) == 0x2E8 ? 1 : -1];
typedef char StdOffset0_unk2F8[offsetof(StdLayoutClass0, unk2F8) == 0x2F8 ? 1 : -1];
typedef char StdOffset0_unk2FC[offsetof(StdLayoutClass0, unk2FC) == 0x2FC ? 1 : -1];
typedef char StdOffset0_unk300[offsetof(StdLayoutClass0, unk300) == 0x300 ? 1 : -1];
typedef char StdOffset0_unk304[offsetof(StdLayoutClass0, unk304) == 0x304 ? 1 : -1];
typedef char StdOffset0_unk308[offsetof(StdLayoutClass0, unk308) == 0x308 ? 1 : -1];
typedef char StdOffset0_unk30C[offsetof(StdLayoutClass0, unk30C) == 0x30C ? 1 : -1];
typedef char StdOffset0_unk310[offsetof(StdLayoutClass0, unk310) == 0x310 ? 1 : -1];
typedef char StdOffset0_unk314[offsetof(StdLayoutClass0, unk314) == 0x314 ? 1 : -1];
typedef char StdOffset0_unk318[offsetof(StdLayoutClass0, unk318) == 0x318 ? 1 : -1];
typedef char StdOffset0_unk31C[offsetof(StdLayoutClass0, unk31C) == 0x31C ? 1 : -1];
typedef char StdOffset0_unk320[offsetof(StdLayoutClass0, unk320) == 0x320 ? 1 : -1];
typedef char StdOffset0_unk324[offsetof(StdLayoutClass0, unk324) == 0x324 ? 1 : -1];
typedef char StdOffset0_unk328[offsetof(StdLayoutClass0, unk328) == 0x328 ? 1 : -1];
typedef char StdOffset0_unk32C[offsetof(StdLayoutClass0, unk32C) == 0x32C ? 1 : -1];
typedef char StdOffset0_unk330[offsetof(StdLayoutClass0, unk330) == 0x330 ? 1 : -1];
typedef char StdOffset0_unk334[offsetof(StdLayoutClass0, unk334) == 0x334 ? 1 : -1];
typedef char StdOffset0_unk338[offsetof(StdLayoutClass0, unk338) == 0x338 ? 1 : -1];
} // namespace

// From src/ThirdParty_LogitechLCD/0x00897440_CEzLcd_SetText.cpp
// FUNCTION: 0x00897440
int CEzLcd::SetText(int visible, int flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetText(visible, flags);
}

// From src/ThirdParty_LogitechLCD/0x00897460_CEzLcd_SetBitmap.cpp
// FUNCTION: 0x00897460
int CEzLcd::SetBitmap(int visible, int flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetBitmap(visible, reinterpret_cast<HBITMAP>(flags));
}

// From src/ThirdParty_LogitechLCD/0x00897480_CEzLcd_SetOrigin.cpp
// FUNCTION: 0x00897480
int CEzLcd::SetOrigin(int x, int y, int flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetOrigin(x, y, flags);
}

// From src/ThirdParty_LogitechLCD/0x008974A0_CEzLcd_SetVisible.cpp
// FUNCTION: 0x008974A0
int CEzLcd::SetVisible(int visible, int flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetVisible(visible, flags);
}

// From src/ThirdParty_LogitechLCD/0x008974C0_CEzLcd_ButtonIsPressed.cpp
// FUNCTION: 0x008974C0
int CEzLcd::ButtonIsPressed(int button)
{
    return buttonState[button];
}

// From src/ThirdParty_LogitechLCD/0x008974D0_CEzLcd_SetAsLCDForegroundApp.cpp
// FUNCTION: 0x008974D0
int CEzLcd::SetAsLCDForegroundApp(int flag)
{
    lcdOutput.SetAsForeground(flag);
    return 0;
}

// Updates the embedded object and returns its status as an HRESULT.
// From src/ThirdParty_LogitechLCD/0x008974F0_FUN_008974F0.cpp
// FUNCTION: 0x008974F0
int CEzLcd::SelectDeviceFamily(int arg)
{
    CLCDOutput *p = &lcdOutput;
    p->SetDeviceFamily(arg, 0);
    p->Update(GetTickCount());
    return p->IsOpened() == 1 ? 0 : 0x80004005;
}

// Tries the requested LCD mode, then tries the fallback modes in priority
// order.
// From src/ThirdParty_LogitechLCD/0x00897530_FUN_00897530.cpp
// FUNCTION: 0x00897530
int CEzLcd::FUN_00897530(int mode)
{
    unk338 = mode;
    if (lcdOutput.IsDeviceFamilySupported(mode, 0))
    {
        if (unk334 != mode && !SelectDeviceFamily(mode))
        {
            unk334 = mode;
            return 0;
        }
    }
    else
    {
        if (lcdOutput.IsDeviceFamilySupported(8, 0))
        {
            if (unk334 != 8 && !SelectDeviceFamily(8))
                unk334 = 8;
        }
        else if (lcdOutput.IsDeviceFamilySupported(4, 0))
        {
            if (unk334 != 4 && !SelectDeviceFamily(4))
                unk334 = 4;
        }
        else if (lcdOutput.IsDeviceFamilySupported(1, 0))
        {
            if (unk334 != 1 && !SelectDeviceFamily(1))
                unk334 = 1;
        }
        else if (lcdOutput.IsDeviceFamilySupported(2, 0))
        {
            if (unk334 != 2 && !SelectDeviceFamily(2))
                unk334 = 2;
        }
        else if (lcdOutput.IsDeviceFamilySupported(0x80000000, 0))
        {
            if (unk334 != 0x80000000 && !SelectDeviceFamily(0x80000000))
                unk334 = 0x80000000;
        }
    }
    return 0x80004005;
}

// From src/ThirdParty_LogitechLCD/0x00897610_FUN_00897610.cpp
// FUNCTION: 0x00897610
void CEzLcd::vfunction1(unsigned int param)
{
    switch (param)
    {
    case 1:
        unk308 = 1;
        return;
    case 2:
        unk30C = 1;
        return;
    case 4:
        unk310 = 1;
        return;
    case 8:
        unk314 = 1;
        return;
    }
}

// From src/ThirdParty_LogitechLCD/0x00897680_FUN_00897680.cpp
// FUNCTION: 0x00897680
void CEzLcd::vfunction2(unsigned value)
{
    switch (value)
    {
    case 1:
        unk308 = 0;
        break;
    case 2:
        unk30C = 0;
        break;
    case 4:
        unk310 = 0;
        break;
    case 8:
        unk314 = 0;
        break;
    }
}

// From src/ThirdParty_LogitechLCD/0x008976F0_CEzLcd_AddText.cpp
// FUNCTION: 0x008976F0
int CEzLcd::AddText(int p1, int p2, int p3, int p4)
{
    if (page == 0)
        return 0;
    return reinterpret_cast<int>(page->AddText(p1, p2, p3, p4, 1));
}

// From src/ThirdParty_LogitechLCD/0x00897720_CEzLcd_AddBitmap.cpp
// FUNCTION: 0x00897720
int CEzLcd::AddBitmap()
{
    if (page == 0)
        return 0;
    return reinterpret_cast<int>(page->AddBitmap(0xA0, 0x2B));
}

// 0x008E0E8B memmove_s; the original calls it with four stack arguments.
int __cdecl memmove_s(void *dst, size_t dstSize, const void *src, size_t count);

// Moves a range of 4-byte elements to the tail of a buffer.
// From src/ThirdParty_LogitechLCD/0x00897740_FUN_00897740.cpp
// FUNCTION: 0x00897740
void *FUN_00897740(const int *first, const int *last, int *end)
{
    int count = (int)(last - first);
    int *dst = end - count;
    if (count > 0)
        memmove_s(dst, count * 4, first, count * 4);
    return dst;
}

// From src/ThirdParty_LogitechLCD/0x00897770_CEzLcd_CEzLcd.cpp
// FUNCTION: 0x00897770
CEzLcd::~CEzLcd()
{
    _ReadWriteBarrier();
    std::vector<CEzLcdPage *>::iterator it = pages.begin();
    while (it != pages.end())
    {
        CEzLcdPage *current = *it;
        delete current;
        ++it;
    }
    lcdOutput.Shutdown();
}

// From src/ThirdParty_LogitechLCD/0x00897860_CEzLcd_ModifyControlsOnPage.cpp
// FUNCTION: 0x00897860
int CEzLcd::ModifyControlsOnPage(int index)
{
    if (index >= unk2F8)
        return 0;
    page = *(pages.begin() + index);
    return 1;
}

// Selects a page by index and locks it on the LCD.
// From src/ThirdParty_LogitechLCD/0x008978D0_FUN_008978D0.cpp
// FUNCTION: 0x008978D0
int CEzLcd::ShowPage(int index)
{
    if (index >= unk2F8)
        return 0;
    page = *(pages.begin() + index);
    lcdOutput.UnlockScreen();
    lcdOutput.LockScreen(page);
    unk2FC = index;
    return 1;
}

// From src/ThirdParty_LogitechLCD/0x00897960_CEzLcd_Update.cpp
// FUNCTION: 0x00897960
void CEzLcd::Update()
{
    if (unk300)
    {
        for (std::vector<CEzLcdPage *>::iterator it = pages.begin(); it != pages.end(); ++it)
            lcdOutput.AddScreen(*it);
        lcdOutput.UnlockScreen();
        lcdOutput.LockScreen(page);
        int a, b;
        if (unk328)
        {
            a = unk328->a;
            b = unk328->b;
        }
        else
        {
            a = 0;
            b = 0;
        }
        lgLcdConnectContextW args;
        args.appFriendlyName = name;
        args.isPersistent = unk32C;
        args.isAutostartable = unk330;
        args.onConfigure.configCallback = (lgLcdOnConfigureCB)a;
        args.onConfigure.configContext = (void *)b;
        int result = lcdOutput.Initialize(&args, 0);
        unk300 = 0;
        unk304 = result >= 0;
    }
    if (unk304)
    {
        for (int i = 0; i < 4; ++i)
            (&unk318)[i] = (&unk308)[i];
        if (unk338 != (int)0x80000000)
        {
            static DWORD last = TimerInit();
            DWORD now = GetTickCount();
            if (now - last > 2000)
            {
                FUN_00897530(unk338);
                last = now;
            }
        }
        lcdOutput.Update(GetTickCount());
        lcdOutput.Draw();
    }
}

// From src/ThirdParty_LogitechLCD/0x00897B40_CEzLcd_CEzLcd.cpp
// FUNCTION: 0x00897B40
CEzLcd::CEzLcd()
{
    pageCount = 0;
}

// From src/ThirdParty_LogitechLCD/0x00897BC0_CEzLcd_AddNewPage.cpp
// FUNCTION: 0x00897BC0
int CEzLcd::AddNewPage()
{
    CEzLcdPage *p = new CEzLcdPage(this, unk4, unk8);
    _ReadWriteBarrier();
    CEzLcdPage *entry = p;
    p->Initialize();
    p->SetExpiration(-1);
    pages.push_back(entry);
    int n = pages.size();
    unk2F8 = n;
    return n;
}

// From src/ThirdParty_LogitechLCD/0x00897C80_CEzLcd_Initialize.cpp
// FUNCTION: 0x00897C80
int CEzLcd::Initialize(const wchar_t *nameIn, int p2, int p3, Pair *volatile p4, int p5, int p6)
{
    if (unk2F8 != 0)
        return 0x80004005;

    unk4 = p5;
    unk8 = p6;
    wcscpy_s(name, 260, nameIn);

    ((volatile int &)unk300) = 1;
    ((volatile int &)unk304) = 0;
    ((volatile int &)unk334) = 0x80000000;
    ((volatile int &)unk338) = 0x80000000;
    // Read this argument between the sentinel and button-state initialization.
    Pair *p4Copy = p4;
    ((volatile int &)unk308) = 0;
    ((volatile int &)unk318) = 0;
    ((volatile int &)unk30C) = 0;
    ((volatile int &)unk31C) = 0;
    ((volatile int &)unk310) = 0;
    ((volatile int &)unk320) = 0;
    ((volatile int &)unk314) = 0;
    ((volatile int &)unk324) = 0;
    ((volatile int &)unk32C) = p3;
    unk328 = p4Copy;
    unk330 = p2;
    page = 0;
    unk2FC = 0;

    AddNewPage();
    ModifyControlsOnPage(0);
    lcdOutput.UnlockScreen();
    lcdOutput.LockScreen(page);

    lgLcdConnectContextExW s;
    int c, d;
    if (unk328)
    {
        c = unk328->a;
        d = unk328->b;
    }
    else
    {
        c = 0;
        d = 0;
    }
    s.appFriendlyName = name;
    s.isPersistent = unk32C;
    s.isAutostartable = unk330;
    s.onConfigure.configCallback = (lgLcdOnConfigureCB)c;
    s.onConfigure.configContext = (void *)d;
    s.dwAppletCapabilitiesSupported = 0;
    s.dwReserved1 = 0;
    s.onNotify.notificationCallback = 0;
    s.onNotify.notifyContext = 0;
    if (lcdOutput.Initialize(&s, 0) < 0)
    {
        unk304 = 0;
        return 0x80004005;
    }
    unk300 = 0;
    unk304 = 1;
    return 0;
}

int CEzLcd::IsConnected()
{
    return lcdOutput.IsOpened();
}
