#include <algorithm>
#include <utility>
typedef std::pair<int, int> Pair;
typedef bool (*Pred)(const Pair&, const Pair&);
// FUNCTION: 0x005DE960 std::_Median
template void std::_Median(Pair*, Pair*, Pair*, Pred);
