#include <vector>
#include "Pathfinding/NodeWordTable.h"  // verified class header (tools/adopt.py)

void __cdecl _invalid_parameter_noinfo();

namespace Pathfinding {
class FineSearch {
public:
    void HeapSiftDown(unsigned int index);
    void HeapPop();
    char pad0[0x24];
    std::vector<unsigned> heap;   // +0x24: first @+0x28, last @+0x2c
    int unk34;
    int unk38;
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A55160
void Pathfinding::FineSearch::HeapPop()
{
    unk34 = unk34 - 1;
    unk38 = unk38 + 1;
    unsigned* w = &((NodeWordTable*)this)->NodeWordRef(heap[0]);
    *w = *w & 0xbfffffff;
    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) {
        HeapSiftDown(0);
    }
}
