#include <istream>
namespace std {
// FUNCTION: 0x004D29F0
basic_istream<wchar_t, char_traits<wchar_t> >& operator>>(basic_istream<wchar_t, char_traits<wchar_t> >& stream, unsigned char& value)
{
    unsigned int temp = 0;
    stream >> temp;
    value = (unsigned char)temp;
    return stream;
}
}
