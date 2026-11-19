namespace Pathfinding {

class NodeWordTable {
public:
    int pad0[9];
    NodeWordTable();
    ~NodeWordTable();
};

void FUN_Xlen();

struct FineSearchHeap {
    int unk0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    FineSearchHeap() { _Buy(0); }
    bool _Buy(unsigned int n)
    {
        first = 0;
        last = 0;
        end = 0;
        if (n == 0)
            return false;
        if (n > 0x3fffffff)
            FUN_Xlen();
        return true;
    }
    ~FineSearchHeap();
};

class FineSearchBase : public NodeWordTable {
public:
    FineSearchHeap heap;
    int heapCount;
    int pops;
    FineSearchBase();
    ~FineSearchBase();
};

}

// FUNCTION: 0x00A54A60
Pathfinding::FineSearchBase::FineSearchBase()
{
    pops = 0;
    heapCount = 0;
}
