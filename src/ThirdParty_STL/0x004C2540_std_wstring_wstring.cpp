#include <string>
namespace ECBase {
class ECString : public std::wstring {
public:
    static wchar_t s_emptyChars[];
    ECString(const wchar_t*, unsigned);
};
}
// FUNCTION: 0x004C2540
ECBase::ECString::ECString(const wchar_t* s, unsigned n)
{
    if (!s) s = s_emptyChars;
    for (unsigned i = 0; i < n; ++i) {
        if (!s[i]) { n = i; break; }
    }
    assign(s, n);
}
