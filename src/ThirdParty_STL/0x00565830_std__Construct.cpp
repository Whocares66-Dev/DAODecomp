#include <memory>
#include <utility>
namespace std { struct wstring { wstring(const wstring&); ~wstring(); int pad0[7]; }; }
struct PairValue { int a,b,c; PairValue(const PairValue& s) : a(s.a), b(s.b), c(s.c) {} };
typedef std::pair<const std::wstring, PairValue> Pair;
// FUNCTION: 0x00565830 std::_Construct
 template void std::_Construct<Pair, Pair>(Pair*, const Pair&);
