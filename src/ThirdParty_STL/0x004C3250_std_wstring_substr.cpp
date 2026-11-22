#define wstring VC8WString
#include <string>
#undef wstring

namespace std {
class wstring : public basic_string<wchar_t> {
public:
    __declspec(noinline) wstring();
    wstring substr(unsigned offset, unsigned count) const;
};
}
std::wstring::wstring() {}

// Returns the requested substring, or an empty string for an invalid offset.
// FUNCTION: 0x004C3250
std::wstring std::wstring::substr(unsigned offset, unsigned count) const
{
    wstring result;
    if (offset <= size()) {
        if (count > size() - offset)
            count = size() - offset;
        result.assign(std::basic_string<wchar_t>::substr(offset, count), 0, std::basic_string<wchar_t>::npos);
    }
    return result;
}
