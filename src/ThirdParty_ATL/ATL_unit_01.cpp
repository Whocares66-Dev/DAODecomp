#include "ATL/CW2AEX.h"
#include <windows.h>

namespace ATL
{
__declspec(noreturn) void __cdecl AtlThrowImpl(int hr);

template <class T> __declspec(noinline) void AtlConvAllocMemory(T **buffer, int length, T *fixedBuffer, int fixedLength)
{
    if (!buffer)
        AtlThrowImpl(E_INVALIDARG);
    if (length < 0)
        AtlThrowImpl(E_INVALIDARG);
    if (!fixedBuffer)
        AtlThrowImpl(E_INVALIDARG);

    if (*buffer != fixedBuffer)
    {
        if (length > fixedLength)
        {
            T *block = static_cast<T *>(_recalloc(*buffer, length, sizeof(T)));
            if (!block)
                AtlThrowImpl(E_OUTOFMEMORY);
            *buffer = block;
        }
        else
        {
            free(*buffer);
            *buffer = fixedBuffer;
        }
    }
    else if (length > fixedLength)
    {
        *buffer = static_cast<T *>(calloc(length, sizeof(T)));
    }
    else
    {
        *buffer = fixedBuffer;
    }

    if (!*buffer)
        AtlThrowImpl(E_OUTOFMEMORY);
}

} // namespace ATL
// FUNCTION: 0x00474E30 ATL::AtlConvAllocMemory<char>
template void ATL::AtlConvAllocMemory(char **, int, char *, int);

namespace ATL
{
#pragma optimize("sy", on)
#pragma optimize("y", off)
typedef UINT(WINAPI *ACPFunction)();

extern ACPFunction g_pfnGetConversionACP;

} // namespace ATL
#pragma optimize("", on)
// FUNCTION: 0x00477F40 ATL::CW2AEX<128>::~CW2AEX
template __declspec(noinline) ATL::CW2AEX<128>::~CW2AEX();

namespace ATL
{
void __cdecl AtlThrowLastWin32();

template <int N> __declspec(noinline) void CW2AEX<N>::Init(const wchar_t *text, unsigned int codePage)
{
    if (!text)
    {
        m_psz = 0;
        return;
    }

    int length = lstrlenW(text) + 1;
    int capacity = length * 4;
    AtlConvAllocMemory(&m_psz, capacity, m_szBuffer, N);
    int failed = WideCharToMultiByte(codePage, 0, text, length, m_psz, capacity, 0, 0) == 0;
    if (failed)
    {
        if (GetLastError() == ERROR_INSUFFICIENT_BUFFER)
        {
            capacity = WideCharToMultiByte(codePage, 0, text, length, 0, 0, 0, 0);
            AtlConvAllocMemory(&m_psz, capacity, m_szBuffer, N);
            failed = WideCharToMultiByte(codePage, 0, text, length, m_psz, capacity, 0, 0) == 0;
        }
        if (failed)
            AtlThrowLastWin32();
    }
}

} // namespace ATL
// FUNCTION: 0x00477F60 ATL::CW2AEX<128>::Init
template void ATL::CW2AEX<128>::Init(const wchar_t *, unsigned int);

namespace ATL
{
#pragma optimize("sy", on)
#pragma optimize("y", off)
// Retrieves the current thread's ANSI code page, falling back to the system
// code page.
// From src/ThirdParty_ATL/0x00908DE8_FUN_00908DE8.cpp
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
UINT WINAPI FUN_00908E4D()
{
    return CP_THREAD_ACP;
}

#pragma optimize("", on)
#pragma optimize("sy", on)
#pragma optimize("y", off)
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
#pragma optimize("", on)
// The code-page getter the conversion helpers call: the thunk picks the platform's variant on first use.
ATL::ACPFunction ATL::g_pfnGetConversionACP = ATL::_AtlGetThreadACPThunk;
