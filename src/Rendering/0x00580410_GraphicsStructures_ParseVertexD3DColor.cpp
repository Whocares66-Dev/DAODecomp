// Candidate for 0x00580410 GraphicsStructures::ParseVertexD3DColor.
#include <ctype.h>
#include "dao_x87.h"
#include "WideStringStream.h"

// out of line in the exe (0x004D29A0)
template<> std::wistream& std::wistream::get(wchar_t& ch);

namespace GraphicsStructures {
// FUNCTION: 0x00580410
int __cdecl ParseVertexD3DColor(void* text, void* out)
{
    WideStringStream ss;
    ss.stream.clear();
    ss.stream << (const wchar_t*)text;
    int count = 0;
    for (;;) {
        float a, r, g, b;
        wchar_t ch;
        if (ss.AtEnd() == 0) {
            do {
                if (isdigit(ss.FUN_004D29C0()) != 0 || (wchar_t)ss.FUN_004D29C0() == L'.') break;
                ss.stream.get(ch);
            } while (ss.AtEnd() == 0);
        }
        if (ss.AtEnd() == 1) {
            return count * 4;
        }
        ss.stream >> r;
        ss.stream >> g;
        ss.stream >> b;
        ss.stream >> a;
        unsigned int ia = DAO_FloatToInt(a);
        unsigned int ir = DAO_FloatToInt(r);
        unsigned int ig = DAO_FloatToInt(g);
        unsigned int ib = DAO_FloatToInt(b);
        ((unsigned int*)out)[count] = (((((ir & 0xff) | (ia << 8)) << 8) | (ig & 0xff)) << 8) | (ib & 0xff);
        count++;
    }
}
}
