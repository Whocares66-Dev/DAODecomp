#include <ctype.h>
#include "WideStringStream.h"

// out of line in the exe (0x004D29A0)
template<> std::wistream& std::wistream::get(wchar_t& ch);

namespace GraphicsStructures {
// FUNCTION: 0x005802C0
int __cdecl ParseIndexList(const wchar_t* text, int indexType, void* out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << text;
    int n = 0;

    for (;;) {
        char c = (char)ss.AtEnd();
        while (c == 0) {
            int d = isdigit(ss.FUN_004D29C0());
            if (d != 0) break;
            wchar_t ch;
            ss.stream.get(ch);
            c = (char)ss.AtEnd();
        }
        c = (char)ss.AtEnd();
        if (c == 1) {
            n = n * ((indexType != 0) ? 4 : 2);
            return n;
        }
        if (indexType == 0) {
            unsigned short v;
            ss.stream >> v;
            ((unsigned short*)out)[n] = v;
            n = n + 1;
        } else {
            if (indexType == 1) {
                unsigned int u;
                ss.stream >> u;
                ((unsigned int*)out)[n] = u;
            }
            n = n + 1;
        }
    }
}
}
