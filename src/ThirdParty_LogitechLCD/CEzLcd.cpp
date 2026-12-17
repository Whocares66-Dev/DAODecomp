// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CEzLcd.h"
#include <stddef.h>
#include <string.h>
#pragma hdrstop

void __cdecl operator delete(void *);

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

inline void *operator new(unsigned int, CEzLcdPage *ptr)
{
    return ptr;
}

namespace
{
typedef CEzLcd StdLayoutClass0;
typedef char StdOffset0_lcdHeight[offsetof(StdLayoutClass0, lcdHeight) == 0x8 ? 1 : -1];
typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0xC ? 1 : -1];
typedef char StdOffset0_lcdOutput[offsetof(StdLayoutClass0, lcdOutput) == 0x214 ? 1 : -1];
typedef char StdOffset0_page[offsetof(StdLayoutClass0, page) == 0x2E4 ? 1 : -1];
typedef char StdOffset0_pages[offsetof(StdLayoutClass0, pages) == 0x2E8 ? 1 : -1];
typedef char StdOffset0_pageCount[offsetof(StdLayoutClass0, pageCount) == 0x2F8 ? 1 : -1];
typedef char StdOffset0_currentPageIndex[offsetof(StdLayoutClass0, currentPageIndex) == 0x2FC ? 1 : -1];
typedef char StdOffset0_initNeeded[offsetof(StdLayoutClass0, initNeeded) == 0x300 ? 1 : -1];
typedef char StdOffset0_initSucceeded[offsetof(StdLayoutClass0, initSucceeded) == 0x304 ? 1 : -1];
typedef char StdOffset0_buttonState[offsetof(StdLayoutClass0, buttonState) == 0x308 ? 1 : -1];
typedef char StdOffset0_previousButtonState[offsetof(StdLayoutClass0, previousButtonState) == 0x318 ? 1 : -1];
typedef char StdOffset0_configureContext[offsetof(StdLayoutClass0, configureContext) == 0x328 ? 1 : -1];
typedef char StdOffset0_isPersistent[offsetof(StdLayoutClass0, isPersistent) == 0x32C ? 1 : -1];
typedef char StdOffset0_isAutostartable[offsetof(StdLayoutClass0, isAutostartable) == 0x330 ? 1 : -1];
typedef char StdOffset0_currentDeviceFamily[offsetof(StdLayoutClass0, currentDeviceFamily) == 0x334 ? 1 : -1];
typedef char StdOffset0_wantedDeviceFamily[offsetof(StdLayoutClass0, wantedDeviceFamily) == 0x338 ? 1 : -1];
} // namespace

// FUNCTION: 0x00897440
int CEzLcd::SetText(int visible, const wchar_t *flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetText(visible, flags);
}

// FUNCTION: 0x00897460
int CEzLcd::SetBitmap(int visible, HBITMAP__ *flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetBitmap(visible, flags);
}

// FUNCTION: 0x00897480
int CEzLcd::SetOrigin(int x, int y, int flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetOrigin(x, y, flags);
}

// FUNCTION: 0x008974A0
int CEzLcd::SetVisible(int visible, int flags)
{
    if (page == 0)
        return 0x80004005;
    return page->SetVisible(visible, flags);
}

// FUNCTION: 0x008974C0
int CEzLcd::ButtonIsPressed(int button)
{
    return buttonState[button];
}

// FUNCTION: 0x008974D0
int CEzLcd::SetAsLCDForegroundApp(int flag)
{
    lcdOutput.SetAsForeground(flag);
    return 0;
}

// Updates the embedded object and returns its status as an HRESULT.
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
// FUNCTION: 0x00897530
int CEzLcd::FUN_00897530(int mode)
{
    wantedDeviceFamily = mode;
    if (lcdOutput.IsDeviceFamilySupported(mode, 0))
    {
        if (currentDeviceFamily != mode && !SelectDeviceFamily(mode))
        {
            currentDeviceFamily = mode;
            return 0;
        }
    }
    else
    {
        if (lcdOutput.IsDeviceFamilySupported(8, 0))
        {
            if (currentDeviceFamily != 8 && !SelectDeviceFamily(8))
                currentDeviceFamily = 8;
        }
        else if (lcdOutput.IsDeviceFamilySupported(4, 0))
        {
            if (currentDeviceFamily != 4 && !SelectDeviceFamily(4))
                currentDeviceFamily = 4;
        }
        else if (lcdOutput.IsDeviceFamilySupported(1, 0))
        {
            if (currentDeviceFamily != 1 && !SelectDeviceFamily(1))
                currentDeviceFamily = 1;
        }
        else if (lcdOutput.IsDeviceFamilySupported(2, 0))
        {
            if (currentDeviceFamily != 2 && !SelectDeviceFamily(2))
                currentDeviceFamily = 2;
        }
        else if (lcdOutput.IsDeviceFamilySupported(0x80000000, 0))
        {
            if (currentDeviceFamily != 0x80000000 && !SelectDeviceFamily(0x80000000))
                currentDeviceFamily = 0x80000000;
        }
    }
    return 0x80004005;
}

// FUNCTION: 0x00897610
void CEzLcd::vfunction1(unsigned int param)
{
    switch (param)
    {
    case 1:
        buttonState[0] = 1;
        return;
    case 2:
        buttonState[1] = 1;
        return;
    case 4:
        buttonState[2] = 1;
        return;
    case 8:
        buttonState[3] = 1;
        return;
    }
}

// FUNCTION: 0x00897680
void CEzLcd::vfunction2(unsigned value)
{
    switch (value)
    {
    case 1:
        buttonState[0] = 0;
        break;
    case 2:
        buttonState[1] = 0;
        break;
    case 4:
        buttonState[2] = 0;
        break;
    case 8:
        buttonState[3] = 0;
        break;
    }
}

// FUNCTION: 0x008976F0
int CEzLcd::AddText(int p1, int p2, int p3, int p4)
{
    if (page == 0)
        return 0;
    return reinterpret_cast<int>(page->AddText(p1, p2, p3, p4, 1));
}

// FUNCTION: 0x00897720
int CEzLcd::AddBitmap()
{
    if (page == 0)
        return 0;
    return reinterpret_cast<int>(page->AddBitmap(0xA0, 0x2B));
}

// Moves a range of 4-byte elements to the tail of a buffer.
// FUNCTION: 0x00897740
void *FUN_00897740(const int *first, const int *last, int *end)
{
    int count = (int)(last - first);
    int *dst = end - count;
    if (count > 0)
        memmove_s(dst, count * 4, first, count * 4);
    return dst;
}

// FUNCTION: 0x00897770
CEzLcd::~CEzLcd()
{
    std::vector<CEzLcdPage *>::iterator it = pages.begin();
    while (it != pages.end())
    {
        CEzLcdPage *current = *it;
        delete current;
        ++it;
    }
    lcdOutput.Shutdown();
}

// FUNCTION: 0x00897860
int CEzLcd::ModifyControlsOnPage(int index)
{
    if (index >= pageCount)
        return 0;
    page = *(pages.begin() + index);
    return 1;
}

// Selects a page by index and locks it on the LCD.
// FUNCTION: 0x008978D0
int CEzLcd::ShowPage(int index)
{
    if (index >= pageCount)
        return 0;
    page = *(pages.begin() + index);
    lcdOutput.UnlockScreen();
    lcdOutput.LockScreen(page);
    currentPageIndex = index;
    return 1;
}

// FUNCTION: 0x00897960
void CEzLcd::Update()
{
    if (initNeeded)
    {
        for (std::vector<CEzLcdPage *>::iterator it = pages.begin(); it != pages.end(); ++it)
            lcdOutput.AddScreen(*it);
        lcdOutput.UnlockScreen();
        lcdOutput.LockScreen(page);
        lgLcdOnConfigureCB configCallback;
        void *configContext;
        if (configureContext)
        {
            configCallback = configureContext->configCallback;
            configContext = configureContext->configContext;
        }
        else
        {
            configCallback = 0;
            configContext = 0;
        }
        lgLcdConnectContextW args;
        args.appFriendlyName = name;
        args.isPersistent = isPersistent;
        args.isAutostartable = isAutostartable;
        args.onConfigure.configCallback = configCallback;
        args.onConfigure.configContext = configContext;
        int result = lcdOutput.Initialize(&args, 0);
        initNeeded = 0;
        initSucceeded = result >= 0;
    }
    if (initSucceeded)
    {
        for (int i = 0; i < 4; ++i)
            previousButtonState[i] = buttonState[i];
        if (wantedDeviceFamily != (int)0x80000000)
        {
            static DWORD last = TimerInit();
            DWORD now = GetTickCount();
            if (now - last > 2000)
            {
                FUN_00897530(wantedDeviceFamily);
                last = now;
            }
        }
        lcdOutput.Update(GetTickCount());
        lcdOutput.Draw();
    }
}

// FUNCTION: 0x00897B40
CEzLcd::CEzLcd()
{
    pageCount = 0;
}

// FUNCTION: 0x00897BC0
int CEzLcd::AddNewPage()
{
    CEzLcdPage *p = new CEzLcdPage(this, lcdWidth, lcdHeight);
    CEzLcdPage *entry = p;
    p->Initialize();
    p->SetExpiration(-1);
    pages.push_back(entry);
    int n = pages.size();
    pageCount = n;
    return n;
}

// FUNCTION: 0x00897C80
int CEzLcd::Initialize(const wchar_t *nameIn, int autostartable, int persistent, lgLcdConfigureContext *configure,
                       int width, int height)
{
    if (pageCount != 0)
        return 0x80004005;

    lcdWidth = width;
    lcdHeight = height;
    wcscpy_s(name, 260, nameIn);

    initNeeded = 1;
    initSucceeded = 0;
    currentDeviceFamily = 0x80000000;
    wantedDeviceFamily = 0x80000000;
    for (int i = 0; i < 4; ++i)
    {
        buttonState[i] = 0;
        previousButtonState[i] = 0;
    }
    configureContext = configure;
    isPersistent = persistent;
    isAutostartable = autostartable;
    page = 0;
    currentPageIndex = 0;

    AddNewPage();
    ModifyControlsOnPage(0);
    lcdOutput.UnlockScreen();
    lcdOutput.LockScreen(page);

    lgLcdConnectContextExW s;
    lgLcdOnConfigureCB configCallback;
    void *configContext;
    if (configureContext)
    {
        configCallback = configureContext->configCallback;
        configContext = configureContext->configContext;
    }
    else
    {
        configCallback = 0;
        configContext = 0;
    }
    s.appFriendlyName = name;
    s.isPersistent = isPersistent;
    s.isAutostartable = isAutostartable;
    s.onConfigure.configCallback = configCallback;
    s.onConfigure.configContext = configContext;
    s.dwAppletCapabilitiesSupported = 0;
    s.dwReserved1 = 0;
    s.onNotify.notificationCallback = 0;
    s.onNotify.notifyContext = 0;
    if (lcdOutput.Initialize(&s, 0) < 0)
    {
        initSucceeded = 0;
        return 0x80004005;
    }
    initNeeded = 0;
    initSucceeded = 1;
    return 0;
}

int CEzLcd::IsConnected()
{
    return lcdOutput.IsOpened();
}
