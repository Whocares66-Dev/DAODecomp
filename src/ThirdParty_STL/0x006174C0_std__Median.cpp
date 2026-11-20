#include <algorithm>
#include <utility>
struct LodLess {
    bool operator()(const std::pair<unsigned int, float>& a, const std::pair<unsigned int, float>& b) const { return a.second < b.second; }
};
// FUNCTION: 0x006174C0 std::_Median<std::pair<unsigned int,float>*,LodLess>
template void std::_Median(std::pair<unsigned int,float>*, std::pair<unsigned int,float>*, std::pair<unsigned int,float>*, LodLess);
