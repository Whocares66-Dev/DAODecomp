#include <windows.h>
#include "CEzLcd.h"
#include "CLCDStreamingText.h"
#pragma hdrstop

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

// From src/ThirdParty_LogitechLCD/0x00898550_FUN_00898550.cpp
// FUNCTION: 0x00898550
int CEzLcdPage::SetText(int handle, int text)
{
    return FUN_008983D0(handle, reinterpret_cast<const wchar_t *>(text), 0);
}

// Candidate for 0x00899830 FUN_00899830.
// From src/ThirdParty_LogitechLCD/0x00899830_FUN_00899830.cpp
// FUNCTION: 0x00899830
void __stdcall FUN_00899830(unsigned *destination, const unsigned *source)
{
    if (destination != 0)
        *destination = *source;
}

// From src/ThirdParty_LogitechLCD/0x00899E10_CLCDStreamingText_Show.cpp
// FUNCTION: 0x00899E10
void CLCDStreamingText::Show(BOOL bShow)
{
    CLCDCollection::Show(bShow);
}
