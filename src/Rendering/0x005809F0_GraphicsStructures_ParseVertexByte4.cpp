#include <ctype.h>
#include "WideStringStream.h"

// out of line in the exe (0x004D29A0)
template<> std::wistream& std::wistream::get(wchar_t& ch);

namespace GraphicsStructures {
// FUNCTION: 0x005809F0
int __cdecl ParseVertexByte4(void* volatile text, void* out) {
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << (const wchar_t*)text;
    int count = 0;
    for (;;) {
        while (ss.AtEnd() == 0) {
            if (isdigit(ss.FUN_004D29C0()) || (short)ss.FUN_004D29C0() == 0x2e) break;
            wchar_t ch; ss.stream.get(ch);
        }
        if (ss.AtEnd() == 1) return count * 4;
        int i = 0;
        do { unsigned short v; ss.stream >> v; ((unsigned char*)out)[count * 4 + i] = (unsigned char)v; i++; } while (i < 4);
        count++;
    }
}
}
