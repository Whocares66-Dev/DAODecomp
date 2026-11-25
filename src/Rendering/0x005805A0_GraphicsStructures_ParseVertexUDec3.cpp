#include <ctype.h>
#include "WideStringStream.h"

// out of line in the exe (0x004D29A0)
template<> std::wistream& std::wistream::get(wchar_t& ch);

namespace GraphicsStructures {
// FUNCTION: 0x005805A0
int __cdecl ParseVertexUDec3(void* text, void* out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << (const wchar_t*)text;
    int count = 0;
    for (;;) {
        if (ss.AtEnd() == 0) {
            do {
                if (isdigit(ss.FUN_004D29C0()) != 0 || (wchar_t)ss.FUN_004D29C0() == L'.') break;
                wchar_t ch;
                ss.stream.get(ch);
            } while (ss.AtEnd() == 0);
        }
        if (ss.AtEnd() == 1) {
            return count * 4;
        }
        int p = 0, q = 0, r = 0;
        ss.stream >> p;
        ss.stream >> q;
        ss.stream >> r;
        ((int*)out)[count] = ((((r & 0x3ff) << 10) | (q & 0x3ff)) << 10) | (p & 0x3ff);
        count++;
    }
}
}
