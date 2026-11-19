namespace std {
template<class T> class list {
public:
    int unk0;
    void* head;
    int unk8;
    void clear();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int pad0[4];
    void Clear(char release);
};
}

struct ListIter {
    void* cont;
    void* node;
};

template<class L> __forceinline ListIter MakeEnd(L* l)
{
    ListIter r;
    r.node = l->head;
    r.cont = l;
    return r;
}

class PlotVec {
public:
    int pad[4];
    void FUN_005CACE0(int a, ListIter* b);
};

class PlotManager {
public:
    int pad0;
    std::list<int> plots;
    PlotVec vec;
    int unk20;
    int unk24;
    int pad28[(0x5C - 0x28) / 4];
    ECBase::ECDynArray<unsigned int> resources;
    void Clear();
};

// FUNCTION: 0x0075DB30
void PlotManager::Clear()
{
    std::list<int>* l = &this->plots;
    l->clear();
    ListIter it = MakeEnd(l);
    this->vec.FUN_005CACE0(9, &it);
    this->unk20 = 1;
    this->unk24 = 1;
    this->resources.Clear(0);
}
