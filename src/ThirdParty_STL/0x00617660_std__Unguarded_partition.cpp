#include <utility>
#include <algorithm>
namespace std {
template<> inline void iter_swap(pair<unsigned int,float>* a, pair<unsigned int,float>* b) { std::swap<pair<unsigned int,float> >(*a, *b); }
}
struct LodLess {
    bool operator()(const std::pair<unsigned int, float>& a, const std::pair<unsigned int, float>& b) const { return a.second < b.second; }
};
// FUNCTION: 0x00617660 std::_Unguarded_partition<std::pair<unsigned int,float>*,LodLess>
template std::pair<std::pair<unsigned int,float>*, std::pair<unsigned int,float>*> std::_Unguarded_partition(std::pair<unsigned int,float>*, std::pair<unsigned int,float>*, LodLess);

