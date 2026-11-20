// Candidate for 0x005B4EC0. The bytes are the VC8 fill loop: for (; first != last; ++first) *first = *val;
// (xutility _Fill: `*_First = _Val` with _Val a const reference, passed as a pointer).
// The address library names it _Copy_opt; the code is _Fill (see notes).
// The original calls std::wstring::operator= out of line (0x004C2AB0) for each member; the header's
// in-class operator= is an inline candidate, so heuristic inlining is turned off for this file.
#pragma auto_inline(off)
#pragma inline_depth(1)
#include <string>
#include <utility>
#include <algorithm>

typedef std::pair<std::wstring, std::wstring> Pair;

// FUNCTION: 0x005B4EC0 std::_Fill
template void std::_Fill(Pair*, Pair*, const Pair&);
