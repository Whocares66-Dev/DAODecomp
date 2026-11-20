#include <algorithm>
#include <utility>
typedef std::pair<int, int> Pair;
typedef bool (*Predicate)(const Pair&, const Pair&);
// FUNCTION: 0x005DD8C0 std::_Push_heap
template void std::_Push_heap(Pair*, int, int, Pair, Predicate);
