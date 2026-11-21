#include <algorithm>
#include <utility>
typedef std::pair<int, int> Pair;
typedef bool (*Pred)(const Pair&, const Pair&);
// FUNCTION: 0x005DFBE0 std::_Sort
template void std::_Sort(Pair*, Pair*, int, Pred);
