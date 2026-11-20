#include <algorithm>
#include <utility>

struct LodLess {
    bool operator()(const std::pair<unsigned int, float>& a, const std::pair<unsigned int, float>& b) const;
};

// FUNCTION: 0x00617570 std::_Make_heap<std::pair<unsigned int,float>*,int,std::pair<unsigned int,float>,LodLess>
template void std::_Make_heap(std::pair<unsigned int, float>*, std::pair<unsigned int, float>*, LodLess, int*, std::pair<unsigned int, float>*);
