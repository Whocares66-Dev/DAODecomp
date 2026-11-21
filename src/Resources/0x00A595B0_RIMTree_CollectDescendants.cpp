extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class RIMTree;

namespace ECBase {
template<class T> struct ECDynArray {
    static T s_default;
};
}

namespace std {
template<class T> struct vector {
    int pad0;
    T* myFirst;
    T* myLast;
    void push_back(void* value);
    unsigned int size();
};
}

class RIMTree {
public:
    char pad0[0x58];
    RIMTree* parent;
    void AppendChildren(void* outVector);
    void CollectDescendants(void* outVector);
};

// FUNCTION: 0x00A595B0
void RIMTree::CollectDescendants(void* outVector) {
    std::vector<RIMTree*>* v = (std::vector<RIMTree*>*)outVector;
    RIMTree* local = this;
    v->push_back(&local);
    AppendChildren(outVector);
    unsigned int i = 0;
    if (v->size() > 0) {
        do {
            RIMTree** first = v->myFirst;
            unsigned int n = first ? (unsigned int)(v->myLast - first) : 0;
            RIMTree** p;
            if (i < n) { _ReadWriteBarrier(); p = first + i; }
            else p = &ECBase::ECDynArray<RIMTree*>::s_default;
            (*p)->AppendChildren(outVector);
            i = i + 1;
        } while (i < v->size());
    }
}


