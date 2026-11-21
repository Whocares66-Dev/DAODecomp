#include <algorithm>
#include <utility>
typedef std::pair<int,int> Pair;
typedef bool (*Pred)(const Pair&, const Pair&);
// FUNCTION: 0x005DF4B0 std::_Insertion_sort
template void std::_Insertion_sort<Pair*, Pred>(Pair*, Pair*, Pred);
