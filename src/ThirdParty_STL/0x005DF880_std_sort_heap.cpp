#include <algorithm>
#include <utility>
typedef std::pair<int,int> Pair;
typedef bool (*Predicate)(const Pair&, const Pair&);
// FUNCTION: 0x005DF880 std::_Sort_heap
template void std::_Sort_heap(Pair*, Pair*, Predicate);
