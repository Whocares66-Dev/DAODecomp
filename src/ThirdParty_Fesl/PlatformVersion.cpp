// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR
#include <windows.h>

// FUNCTION: 0x0041E700
const char *FUN_0041E700()
{
    OSVERSIONINFOEXA info;
    const char *result = "unknown";
    memset(&info, 0, sizeof(info));
    info.dwOSVersionInfoSize = sizeof(info);
    if (GetVersionExA((OSVERSIONINFOA *)&info))
    {
        if (info.dwMajorVersion == 5)
        {
            if (info.dwMinorVersion != 0)
            {
                if (info.wSuiteMask & 0x200)
                {
                    result = "xp_home";
                    goto done;
                }
                if (info.wProductType == 1)
                {
                    result = "xp_pro";
                    goto done;
                }
                if (GetSystemMetrics(0x57))
                {
                    result = "xp_media";
                    goto done;
                }
            }
        }
        else if (info.dwMajorVersion == 6)
            result = "vista";
    }
done:
    return result;
}
