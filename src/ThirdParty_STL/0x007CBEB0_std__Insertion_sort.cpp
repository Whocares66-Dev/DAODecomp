#include <algorithm>
#include <utility>
struct LodLess {
    bool operator()(const std::pair<unsigned int, float>& a, const std::pair<unsigned int, float>& b) const { return a.second < b.second; }
};
// FUNCTION: 0x007CBEB0 std::_Insertion_sort
void (*force_it)(std::pair<unsigned int,float>*, std::pair<unsigned int,float>*, LodLess) = &std::_Insertion_sort<std::pair<unsigned int,float>*, LodLess>;
