#pragma once
#include <stdlib.h>

// ATL's wide-to-narrow conversion buffer (atlconv.h is not part of the
// toolchain tree).
namespace ATL
{
extern unsigned int(__stdcall *g_pfnGetConversionACP)();
inline unsigned int _AtlGetConversionACP()
{
    return g_pfnGetConversionACP();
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
} // namespace ATL
