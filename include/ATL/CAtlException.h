#pragma once

namespace ATL
{
class CAtlException
{
  public:
    CAtlException() throw() : m_hr(0x80004005L)
    {
    }
    CAtlException(long hr) throw() : m_hr(hr)
    {
    }
    operator long() const throw()
    {
        return m_hr;
    }

  public:
    long m_hr;
};
} // namespace ATL
