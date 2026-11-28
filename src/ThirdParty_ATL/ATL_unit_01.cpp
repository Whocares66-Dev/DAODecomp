#include <stdlib.h>
namespace ATL
{
template <int N> class CW2AEX
{
  public:
    void *m_psz;
    ~CW2AEX();
};
} // namespace ATL
// From src/ThirdParty_ATL/0x00477F40_ATL_CW2AEX_CW2AEX.cpp
// FUNCTION: 0x00477F40
template <> ATL::CW2AEX<128>::~CW2AEX()
{
    if (m_psz != (char *)this + 4)
        free(m_psz);
}

#include <windows.h>
#pragma optimize("sy", on)
#pragma optimize("y", off)
// Retrieves the current thread's ANSI code page, falling back to the system
// code page.
// From src/ThirdParty_ATL/0x00908DE8_FUN_00908DE8.cpp
// FUNCTION: 0x00908DE8
unsigned int FUN_00908DE8()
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

#include <windows.h>
namespace ATL
{
typedef UINT(WINAPI *ACPFunction)();
extern ACPFunction g_pfnGetConversionACP;
UINT WINAPI FUN_00908E4D();
UINT WINAPI _AtlGetThreadACPFake();
#pragma optimize("y", off)
#pragma optimize("s", on)
// From src/ThirdParty_ATL/0x00908E51_ATL__AtlGetThreadACPThunk.cpp
// FUNCTION: 0x00908E51
UINT WINAPI _AtlGetThreadACPThunk()
{
    OSVERSIONINFOA info;
    info.dwOSVersionInfoSize = sizeof(info);
    GetVersionExA(&info);
    ACPFunction fn =
        info.dwPlatformId == VER_PLATFORM_WIN32_NT && info.dwMajorVersion >= 5 ? FUN_00908E4D : _AtlGetThreadACPFake;
    InterlockedExchange((LONG *)&g_pfnGetConversionACP, (LONG)fn);
    return g_pfnGetConversionACP();
}
} // namespace ATL
