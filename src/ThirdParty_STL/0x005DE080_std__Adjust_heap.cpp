#include <algorithm>
#include <utility>
typedef std::pair<int,int> Pair;
typedef bool (*Predicate)(const Pair&, const Pair&);
// FUNCTION: 0x005DE080 std::_Adjust_heap
template void std::_Adjust_heap(Pair*, int, int, Pair, Predicate);
