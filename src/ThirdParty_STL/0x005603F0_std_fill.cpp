#include <algorithm>
#include <string>
#pragma inline_depth(0)
struct Elem36 { int first; char second; char third; std::wstring text; __forceinline Elem36& operator=(const Elem36& o) { first = o.first; second = o.second; third = o.third; text = o.text; return *this; } };
#pragma inline_depth(8)
// FUNCTION: 0x005603F0 std::_Fill<Elem36*,Elem36>
template void std::_Fill(Elem36*, Elem36*, const Elem36&);
