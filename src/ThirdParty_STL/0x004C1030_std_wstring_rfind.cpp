#include <string>
#include <wchar.h>
namespace ECBase {
class ECString : public std::wstring {
public:
    static const wchar_t s_emptyChars[];
    unsigned rfind(const wchar_t* s);
};
}
// FUNCTION: 0x004C1030 ECBase::ECString::rfind
unsigned ECBase::ECString::rfind(const wchar_t* s) {
    if (!s) s = s_emptyChars;
    return std::wstring::rfind(s, 0xffffffff, wcslen(s));
}
