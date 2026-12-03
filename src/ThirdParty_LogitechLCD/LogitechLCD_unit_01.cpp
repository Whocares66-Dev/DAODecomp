#include <windows.h>
#include "CEzLcd.h"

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

#include "CEzLcd.h"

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

#include <new>
// Emit the exe's out-of-line std::bad_alloc::bad_alloc(const char *) COMDAT.
#pragma inline_depth(0)
// FUNCTION: 0x00401040 std::bad_alloc::bad_alloc
void Emit_bad_alloc_ctor(const char *message)
{
    std::bad_alloc e(message);
}
#pragma inline_depth()

// Candidate for 0x00899830 FUN_00899830.
// From src/ThirdParty_LogitechLCD/0x00899830_FUN_00899830.cpp
// FUNCTION: 0x00899830
void __stdcall FUN_00899830(unsigned *destination, const unsigned *source)
{
    if (destination != 0)
        *destination = *source;
}

#include "CLCDStreamingText.h"

// From src/ThirdParty_LogitechLCD/0x00899E10_CLCDStreamingText_Show.cpp
// FUNCTION: 0x00899E10
void CLCDStreamingText::Show(BOOL bShow)
{
    CLCDCollection::Show(bShow);
}

#include <windows.h>
#pragma optimize("s", on)
struct LcdFunctions; // the interface table the LCD server's GetInterface returns
// The LCD server's library, its GetInterface entry and the path it was loaded from (read from the registry key).
HMODULE g_lcdServerModule;
FARPROC g_lcdGetInterfaceProc;
BYTE g_lcdServerBinaryPath[260];
LcdFunctions *g_lcdFunctions;
const char *g_lcdServerBinaryRegKey = "SOFTWARE\\Classes\\CLSID\\{FE750200-B72E-11d9-829B-0050DA1A72D3}\\ServerBinary";
// Releases the loaded library and clears its associated state.
// From src/ThirdParty_LogitechLCD/0x00908EB5_FUN_00908EB5.cpp
// FUNCTION: 0x00908EB5
int FUN_00908EB5()
{
    if (g_lcdServerModule)
    {
        FreeLibrary(g_lcdServerModule);
        g_lcdServerModule = 0;
    }
    g_lcdFunctions = 0;
    return 1;
}

#include <windows.h>
int FUN_00908EB5();
#pragma optimize("s", on)
#pragma optimize("y", off)
// Opens the registered library and retrieves its interface.
// From src/ThirdParty_LogitechLCD/0x00908ED7_FUN_00908ED7.cpp
// FUNCTION: 0x00908ED7
int FUN_00908ED7()
{
    HKEY key;
    DWORD type, size;
    int result = 0;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, g_lcdServerBinaryRegKey, 0, KEY_READ, &key) == ERROR_SUCCESS)
    {
        size = 260;
        if (RegQueryValueExA(key, 0, 0, &type, g_lcdServerBinaryPath, &size) == ERROR_SUCCESS &&
            (g_lcdServerModule = LoadLibraryA((char *)g_lcdServerBinaryPath)) != 0)
        {
            g_lcdGetInterfaceProc = GetProcAddress(g_lcdServerModule, "GetInterface");
            if (g_lcdGetInterfaceProc)
            {
                g_lcdFunctions = ((LcdFunctions * (__stdcall *)(int)) g_lcdGetInterfaceProc)(3);
                result = g_lcdFunctions != 0;
            }
            if (!result)
                FUN_00908EB5();
        }
        RegCloseKey(key);
    }
    return result;
}
