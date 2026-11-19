// Candidate for 0x00A54EA0 Pathfinding::FineSearch::FineSearch.

namespace std {
template <class T>
struct vector {
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    vector() {}
    ~vector() {}
};
}

namespace Pathfinding {

class NodeWordTable {
public:
    int pad0[9];
    NodeWordTable();
    ~NodeWordTable();
};

struct FineSearchHeap {
    int unk0;
    unsigned int* first;
    unsigned int* last;
    unsigned int* end;
    FineSearchHeap() { first = 0; last = 0; end = 0; }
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

class FineSearch : public FineSearchBase {
public:
    FineSearch();
    int expansions;
    unsigned keptNode;
    float keptH;
    int unk48;
    std::vector<unsigned> successors;
};

}

// FUNCTION: 0x00A54EA0
Pathfinding::FineSearch::FineSearch()
    : Pathfinding::FineSearchBase()
{ try { successors._Myfirst = 0; successors._Mylast = 0; successors._Myend = 0; } catch (...) { throw; } }


