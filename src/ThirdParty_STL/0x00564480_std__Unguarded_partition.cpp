#include <algorithm>
#include <utility>
typedef std::pair<unsigned int, unsigned int> Pair;
namespace std {
template<> __forceinline void iter_swap<Pair*, Pair*>(Pair* a, Pair* b) { std::swap<Pair>(*a, *b); }
}
struct PairFirstLess {
    bool operator()(const Pair& a, const Pair& b) const { return a.first < b.first; }
};
// FUNCTION: 0x00564480 std::_Unguarded_partition<std::pair<unsigned int,unsigned int>*>
template std::pair<Pair*, Pair*> std::_Unguarded_partition<Pair*, PairFirstLess>(Pair*, Pair*, PairFirstLess);
