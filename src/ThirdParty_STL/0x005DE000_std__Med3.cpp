#include <algorithm>
#include <utility>
typedef std::pair<int, int> Pair;
typedef bool (*Predicate)(const Pair&, const Pair&);
// FUNCTION: 0x005DE000 std::_Med3
template<> void std::_Med3<Pair*, Predicate>(Pair* first, Pair* mid, Pair* last, Predicate pred) {
    if (pred(*mid, *first)) { Pair temp = *mid; *mid = *first; *first = temp; }
    if (pred(*last, *mid)) { Pair temp = *last; *last = *mid; *mid = temp; }
    if (pred(*mid, *first)) { Pair temp = *mid; *mid = *first; *first = temp; }
}
