#include <windows.h>

struct LcdFunctions; // the interface table the LCD server's GetInterface returns
typedef LcdFunctions *(__stdcall *GetInterfaceProc)(int);

// The LCD server's library, its GetInterface entry and the path it was loaded from (read from the registry key).
HMODULE g_lcdServerModule;
GetInterfaceProc g_lcdGetInterfaceProc;
BYTE g_lcdServerBinaryPath[260];
LcdFunctions *g_lcdFunctions;
const char *g_lcdServerBinaryRegKey = "SOFTWARE\\Classes\\CLSID\\{FE750200-B72E-11d9-829B-0050DA1A72D3}\\ServerBinary";

#pragma optimize("s", on)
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
            g_lcdGetInterfaceProc = (GetInterfaceProc)GetProcAddress(g_lcdServerModule, "GetInterface");
            if (g_lcdGetInterfaceProc)
            {
                g_lcdFunctions = g_lcdGetInterfaceProc(3);
                result = g_lcdFunctions != 0;
            }
            if (!result)
                FUN_00908EB5();
        }
        RegCloseKey(key);
    }
    return result;
}
#pragma optimize("", on)
