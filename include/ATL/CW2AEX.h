#pragma once
#include <stdlib.h>
#include <windows.h>

// ATL's wide-to-narrow conversion buffer (atlconv.h is not part of the
// toolchain tree).
namespace ATL
{
extern unsigned int(__stdcall *g_pfnGetConversionACP)();
inline unsigned int _AtlGetConversionACP()
{
    return g_pfnGetConversionACP();
}

__declspec(noreturn) void __cdecl AtlThrowImpl(int hr);
void __cdecl AtlThrowLastWin32();

template <class T> inline void AtlConvAllocMemory(T **buffer, int length, T *fixedBuffer, int fixedLength)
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

template <int t_nBufferLength = 128> class CW2AEX
{
  public:
    CW2AEX(const wchar_t *psz) : m_psz(m_szBuffer)
    {
        unsigned int codePage = _AtlGetConversionACP();
        Init(psz, codePage);
    }
    __forceinline ~CW2AEX()
    {
        if (m_psz != m_szBuffer)
            free(m_psz);
    }
    operator char *() const
    {
        return m_psz;
    }

  private:
    void Init(const wchar_t *psz,
              unsigned int nConvertCodePage); // 0x00477F60 (128)

  public:
    char *m_psz;
    char m_szBuffer[t_nBufferLength];
};

template <int N> void CW2AEX<N>::Init(const wchar_t *text, unsigned int codePage)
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
