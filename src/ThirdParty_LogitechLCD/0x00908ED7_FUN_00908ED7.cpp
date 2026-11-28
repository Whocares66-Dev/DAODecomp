#include <windows.h>
extern const char *DAT_00C16A84;
extern HMODULE DAT_00C3F9C8;
extern FARPROC DAT_00C3F9CC;
extern BYTE DAT_00C3F9D0[260];
extern int DAT_00C4DAE4;
int FUN_00908EB5();
#pragma optimize("s", on)
#pragma optimize("y", off)
// Opens the registered library and retrieves its interface.
// FUNCTION: 0x00908ED7
int FUN_00908ED7()
{
    HKEY key;
    DWORD type, size;
    int result = 0;
    if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, DAT_00C16A84, 0, KEY_READ, &key) == ERROR_SUCCESS)
    {
        size = 260;
        if (RegQueryValueExA(key, 0, 0, &type, DAT_00C3F9D0, &size) == ERROR_SUCCESS &&
            (DAT_00C3F9C8 = LoadLibraryA((char *)DAT_00C3F9D0)) != 0)
        {
            DAT_00C3F9CC = GetProcAddress(DAT_00C3F9C8, "GetInterface");
            if (DAT_00C3F9CC)
            {
                DAT_00C4DAE4 = ((int(__stdcall *)(int))DAT_00C3F9CC)(3);
                result = DAT_00C4DAE4 != 0;
            }
            if (!result)
                FUN_00908EB5();
        }
        RegCloseKey(key);
    }
    return result;
}
