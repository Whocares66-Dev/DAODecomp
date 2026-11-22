#include <utility>
typedef std::pair<int,int> Pair;
namespace std {
template<> inline void swap<int,int>(Pair& a, Pair& b) { Pair t = a; a = b; b = t; }
}
#include <algorithm>
typedef bool (*Pred)(const Pair&, const Pair&);
// FUNCTION: 0x005DF2B0 std::_Unguarded_partition
template std::pair<Pair*, Pair*> std::_Unguarded_partition(Pair*, Pair*, Pred);
