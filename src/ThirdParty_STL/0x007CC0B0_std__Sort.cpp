#include <algorithm>
#include <utility>
struct LodLess {
    bool operator()(const std::pair<unsigned int, float>& a, const std::pair<unsigned int, float>& b) const { return a.second < b.second; }
};
// FUNCTION: 0x007CC0B0 std::_Sort
template void std::_Sort(std::pair<unsigned int, float>*, std::pair<unsigned int, float>*, int, LodLess);
