#include <algorithm>
#include <utility>
typedef std::pair<unsigned int, unsigned int> Pair;
struct Pred { bool operator()(const Pair& a, const Pair& b) const { return a.first < b.first; } };
// FUNCTION: 0x00564640 std::_Insertion_sort
void (*force_it)(Pair*, Pair*, Pred) = &std::_Insertion_sort<Pair*, Pred>;
