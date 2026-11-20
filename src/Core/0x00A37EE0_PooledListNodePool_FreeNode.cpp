extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[8];
};

class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad[2];
};
}

namespace std {
template<class T> class vector {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    unsigned int VectorIndexOf(T* value);
    T& operator[](unsigned int index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return first[index];
    }
    T& Peek(unsigned int index) {
        if (index < size()) {
            return (*this)[index];
        }
        return s_default;
    }
    int pad0;
    T* first;
    T* last;
    T* end;
    static T s_default;
};
}

struct PooledListNode {
    void* unk0;
    void* unk4;
    void* owner;
};

class PooledListNodePool {
public:
    int pad0[4];
    std::vector<void*> freeList;
    unsigned int unk20;
    Multithreading::Mutex lock;
    void FreeNode(void** node);
};

// FUNCTION: 0x00A37EE0
void PooledListNodePool::FreeNode(void** node)
{
    Multithreading::ScopedLock sl(&lock, false);
    sl.Lock(-1);
    unsigned int idx = freeList.VectorIndexOf(node);
    if (idx == 0xffffffff)
        return;
    if (idx >= unk20)
        return;
    PooledListNode* n = (PooledListNode*)*node;
    n->owner = 0;
    --unk20;
    freeList.Peek(idx) = freeList.Peek(unk20);
    freeList.Peek(unk20) = *node;
    *node = 0;
}
