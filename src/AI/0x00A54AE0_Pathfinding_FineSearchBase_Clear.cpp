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
    _Iter erase(_Iter a, _Iter b);
};
}

namespace Pathfinding {

class NodeWordTable {
public:
    int pad0[9];
    void Clear();
};

class FineSearchBase : public NodeWordTable {
public:
    std::vector<unsigned int> heap;
    int heapCount;
    int pops;
    void Clear();
};

}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00A54AE0
void Pathfinding::FineSearchBase::Clear()
{
    NodeWordTable::Clear();
    std::vector<unsigned int>* h = &this->heap;
    unsigned int* last = h->last;
    if (this->heap.first > last) {
        _invalid_parameter_noinfo();
    }
    unsigned int* first = h->first;
    if (first > h->last) {
        _invalid_parameter_noinfo();
    }
    h->erase(std::vector<unsigned int>::_Iter(h, first), std::vector<unsigned int>::_Iter(h, last));
    this->pops = 0;
    this->heapCount = 0;
}
