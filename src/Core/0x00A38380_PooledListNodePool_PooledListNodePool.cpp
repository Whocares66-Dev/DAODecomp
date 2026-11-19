namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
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

// FUNCTION: 0x00A38380
PooledListNodePool::PooledListNodePool(unsigned int initialNodes)
    : nodes(0), freeList(0), unk20(0), lock(false, 0)
{
    if (initialNodes > 0) {
        Grow(initialNodes);
    }
}
