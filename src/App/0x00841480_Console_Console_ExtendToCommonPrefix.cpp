#include "Console/Console.h"

static __forceinline const wchar_t& CharAtSafe(const ECBase::ECString& s, unsigned int pos)
{
    if (pos <= s.length())
        return s[pos];
    return s[s.length()];
}

// FUNCTION: 0x00841480
void Console::Console::ExtendToCommonPrefix()
{
    unsigned int pos = (unsigned int)unkF8.length();
    unsigned int r = (unsigned int)unkF8.find_last_of(L" \t\n", pos);
    if (r != (unsigned int)-1)
        pos += (unsigned int)-1 - r;
    bool more = true;
    do {
        unsigned int i = 0;
        wchar_t c = 0;
        unsigned int n = unkDC.InlineSize();
        for (i = 0; i < n; ++i) {
            const ECBase::ECString& s = unkDC[i]->vf0C();
            if (s.length() <= pos) {
                more = false;
                break;
            }
            if (i == 0)
                c = CharAtSafe(s, pos);
            if (CharAtSafe(s, pos) != c) {
                more = false;
                break;
            }
        }
        if (more) {
            wchar_t buf[2];
            buf[0] = c;
            buf[1] = 0;
            unkF8 = unkF8 + ECBase::ECString(buf);
        }
        ++pos;
    } while (more);
}
