#include <algorithm>
#include <utility>
struct LodLess { bool operator()(const std::pair<unsigned int,float>& a, const std::pair<unsigned int,float>& b) const { return a.second < b.second; } };
// FUNCTION: 0x00617040 std::_Push_heap<std::pair<unsigned int,float>*,int,std::pair<unsigned int,float>,LodLess>
template void std::_Push_heap(std::pair<unsigned int,float>*, int, int, std::pair<unsigned int,float>, LodLess);
