// FLAGS: /O1 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <windows.h>

namespace ATL
{
typedef UINT(WINAPI *ACPFunction)();

extern ACPFunction g_pfnGetConversionACP;

// Retrieves the current thread's ANSI code page, falling back to the system
// code page.
// FUNCTION: 0x00908DE8
UINT WINAPI _AtlGetThreadACPFake()
{
    unsigned int codePage = 0;
    char buffer[7];
    LCID locale = GetThreadLocale();
    if (GetLocaleInfoA(locale, LOCALE_IDEFAULTANSICODEPAGE, buffer, 7))
    {
        const char *p = buffer;
        while (*p)
        {
            codePage = codePage * 10 + *p++ - '0';
        }
    }
    if (!codePage)
        codePage = GetACP();
    return codePage;
}

// The NT variant of the code-page getter: the thread's ANSI code page is
// requested by passing CP_THREAD_ACP on.
// FUNCTION: 0x00908E4D
UINT WINAPI _AtlGetThreadACPReal()
{
    return CP_THREAD_ACP;
}

// FUNCTION: 0x00908E51
UINT WINAPI _AtlGetThreadACPThunk()
{
    OSVERSIONINFOA info;
    info.dwOSVersionInfoSize = sizeof(info);
    GetVersionExA(&info);
    ACPFunction fn = info.dwPlatformId == VER_PLATFORM_WIN32_NT && info.dwMajorVersion >= 5 ? _AtlGetThreadACPReal
                                                                                            : _AtlGetThreadACPFake;
    InterlockedExchange((LONG *)&g_pfnGetConversionACP, (LONG)fn);
    return g_pfnGetConversionACP();
}

} // namespace ATL

// The code-page getter the conversion helpers call: the thunk picks the platform's variant on first use.
ATL::ACPFunction ATL::g_pfnGetConversionACP = ATL::_AtlGetThreadACPThunk;
