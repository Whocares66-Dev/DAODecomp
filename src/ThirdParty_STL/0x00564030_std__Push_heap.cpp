// Candidate for 0x00564030 std::_Push_heap<std::pair<unsigned int,unsigned int>*>. Check: python tools/daocheck.py <this file>
#include <algorithm>

// Element: two unsigned words, compared by the first word only (the original loop does cmp [esi+eax*8], ebx).
struct HeapPairU {
    unsigned int first;
    unsigned int second;
    bool operator<(const HeapPairU& o) const { return first < o.first; }
};

// FUNCTION: 0x00564030 std::_Push_heap<HeapPairU*,int,HeapPairU>
template void std::_Push_heap<HeapPairU*, int, HeapPairU>(HeapPairU*, int, int, HeapPairU);
