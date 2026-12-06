#include "ATL/CW2AEX.h"
#include <windows.h>

namespace ATL
{
// ATL <statreg.h> CRegParser registry-script keyword constants (GOG .rdata 0x00AE87BC..0x00AE883B).
extern const wchar_t *const szStringVal = L"S";
extern const wchar_t *const multiszStringVal = L"M";
extern const wchar_t *const szDwordVal = L"D";
extern const wchar_t *const szBinaryVal = L"B";
extern const wchar_t *const szValToken = L"Val";
extern const wchar_t *const szForceRemove = L"ForceRemove";
extern const wchar_t *const szNoRemove = L"NoRemove";
extern const wchar_t *const szDelete = L"Delete";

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
