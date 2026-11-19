namespace ECMemory {
void operator_delete(void* p) throw();
}

namespace Pathfinding {

class NodeWordTable {
public:
    int pad0[9];
    ~NodeWordTable();
};

struct FineSearchHeap {
    int unk0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
};

class FineSearchBase : public NodeWordTable {
public:
    FineSearchHeap heap;
    int heapCount;
    int pops;
    ~FineSearchBase();
};

}

// FUNCTION: 0x00A54AB0
Pathfinding::FineSearchBase::~FineSearchBase() {
    if (heap.first != 0) {
        ECMemory::operator_delete(heap.first);
    }
    heap.first = 0;
    heap.last = 0;
    heap.end = 0;
}
