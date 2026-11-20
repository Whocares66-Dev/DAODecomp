#include <windows.h>
// Checks whether the Windows major version is at least 6.
// FUNCTION: 0x00A1E260
int FUN_00A1E260()
{
    OSVERSIONINFOA info;
    int result = 0;
    info.dwOSVersionInfoSize = sizeof(info);
    if (GetVersionExA(&info))
        result = info.dwMajorVersion >= 6;
    return result;
}
