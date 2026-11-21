extern int DAT_00C4BF28;
extern "C" void _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    void push_back(void* const& v);
    void resize(unsigned int n);
    __forceinline int size() const { return unk4 == 0 ? 0 : (unk8 - unk4) >> 2; }
    __forceinline T* GetAt(unsigned int index) {
        if (index < (unsigned int)size()) {
            if (!(index < (unsigned int)size())) _invalid_parameter_noinfo();
            return (T*)(unk4 + index * 4);
        }
        return (T*)&DAT_00C4BF28;
    }
    int unk0;
    int unk4;
    int unk8;
    int unkC;
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[4];
};
}

void* operator_new(unsigned int size);

struct PooledListNode {
    void* unk0;
    void* unk4;
    void* owner;
};

class PooledListNodePool {
public:
    void * AllocateSlot();
    void * AllocateNode();
    bool Grow(unsigned int nodeCount);
    PooledListNodePool(unsigned int initialNodes);
    std::vector<int> nodes;
    std::vector<int> freeList;
    int unk20;
    Multithreading::Mutex lock;
};

// FUNCTION: 0x00A381E0
bool PooledListNodePool::Grow(unsigned int nodeCount)
{
    unsigned int count = nodeCount;
    if (count <= 1) {
        count = 1;
    }
    PooledListNode* block = (PooledListNode*)operator_new(count * sizeof(PooledListNode));
    if (block == 0) {
        return false;
    }
    nodes.push_back((void*)block);
    std::vector<int>* fl = &freeList;
    int used = fl->size();
    fl->resize(used + count);
    for (unsigned int i = 0; i < count; ++i) {
        *fl->GetAt(used + i) = (int)(block + i);
    }
    return true;
}
