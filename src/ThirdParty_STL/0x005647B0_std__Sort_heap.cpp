#include <algorithm>
#include <utility>

struct PairLess {
    bool operator()(const std::pair<unsigned int, unsigned int>& a, const std::pair<unsigned int, unsigned int>& b) const { return a.first < b.first; }
};

// FUNCTION: 0x005647B0 std::_Sort_heap<std::pair<unsigned int,unsigned int>*>
template void std::_Sort_heap(std::pair<unsigned int, unsigned int>*, std::pair<unsigned int, unsigned int>*, PairLess);
