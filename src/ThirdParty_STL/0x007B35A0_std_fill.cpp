#include <string>
#include <algorithm>

struct Elem0x20 {
    std::wstring text;
    int unk1C;
};

// The game's std::wstring::operator= is an out-of-line call here (0x004C2AB0), not expanded.
#pragma inline_depth(2)

// FUNCTION: 0x007B35A0 std::fill<Elem0x20 *,Elem0x20>
template void std::fill(Elem0x20*, Elem0x20*, const Elem0x20&);
