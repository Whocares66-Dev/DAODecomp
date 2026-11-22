#pragma once
namespace Pathfinding { void FUN_Xlen(); }
#ifndef DAO_PATHFINDING_VECTOR_DEFINED
#define DAO_PATHFINDING_VECTOR_DEFINED
namespace std {
template<class T> class vector {
public:
    struct _Iter {
        vector* c;
        T* p;
        _Iter(vector* c_, T* p_) : c(c_), p(p_) {}
    };
    int unk0;
    T* first;
    T* last;
    T* end;
    vector() { _Buy(0); }
    bool _Buy(unsigned int n) {
        first = 0; last = 0; end = 0;
        if (n == 0) return false;
        if (n > 0x3fffffff) Pathfinding::FUN_Xlen();
        return true;
    }
    _Iter erase(_Iter a, _Iter b);
};
}
#endif
namespace Pathfinding {
class NodeWordTable {
public:
    int pad0[9];
    NodeWordTable();
    ~NodeWordTable();
    void Clear();
};
class FineSearchBase : public NodeWordTable {
public:
    std::vector<unsigned int> heap;
    int heapCount;
    int pops;
    FineSearchBase();
    ~FineSearchBase();
    void Clear();
};
}
