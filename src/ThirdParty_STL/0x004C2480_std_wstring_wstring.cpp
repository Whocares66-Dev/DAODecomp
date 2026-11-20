#include <string>
namespace ECBase {
class ECString : public std::wstring {
public:
    static const wchar_t s_emptyChars[];
    ECString(const wchar_t* s);
};
}
// FUNCTION: 0x004C2480 ECBase::ECString::ECString
ECBase::ECString::ECString(const wchar_t* s) {
    if (!s) s = s_emptyChars;
    assign(s, std::char_traits<wchar_t>::length(s));
}
