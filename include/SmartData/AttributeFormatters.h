#pragma once
#include <sstream>
#include "ECBase/ECString.h"

namespace String
{
inline __declspec(noinline) void __cdecl FromFloat(float *value, ECBase::ECString *textOut)
{
    std::wstringstream ss;
    ss << *value;
    textOut->Assign(ss.str().c_str());
}
} // namespace String

namespace SmartData
{
namespace Detail
{
typedef std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > WStringStream;

struct IntToTextFrame
{
    int ssStorage[0x15];
    int iosStorage[13];
    __forceinline IntToTextFrame()
    {
        ((WStringStream *)ssStorage)
            ->std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_stringstream(
                (std::ios_base::openmode)3);
    }
    __forceinline ~IntToTextFrame()
    {
        ((WStringStream *)ssStorage)->WStringStream::~basic_stringstream();
        ((std::ios_base *)iosStorage)->std::ios_base::~ios_base();
    }
};
} // namespace Detail
} // namespace SmartData

inline __declspec(noinline) void __cdecl FormatUIntToWString(unsigned int *value, ECBase::ECString *out)
{
    SmartData::Detail::IntToTextFrame f;
    ((std::basic_ostream<wchar_t, std::char_traits<wchar_t> > *)&f.ssStorage[2])->operator<<((long)*value);
    out->Assign(((SmartData::Detail::WStringStream *)f.ssStorage)->str().c_str());
}

inline __declspec(noinline) void __cdecl IntegerToECString(int value, ECBase::ECString *out)
{
    std::wstringstream stream;
    stream << (unsigned __int64)(__int64)value;
    out->Assign(stream.str().c_str());
}
