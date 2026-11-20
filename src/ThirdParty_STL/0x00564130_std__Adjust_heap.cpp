#include <algorithm>
struct HeapPairU {
    unsigned int first, second;
    bool operator<(const HeapPairU& o) const { return first < o.first; }
};
struct PairPred {
    bool operator()(const HeapPairU& a, const HeapPairU& b) const { return a.first < b.first; }
};
// FUNCTION: 0x00564130 std::_Adjust_heap
template void std::_Adjust_heap(HeapPairU*, int, int, HeapPairU, PairPred);
