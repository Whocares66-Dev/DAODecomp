// Candidate for 0x006B9CB0 CCCreature::LockedQueue::LockedQueue.

namespace std {
template <class T>
struct vector {
    int pad[4];
    vector(unsigned int count);
    ~vector();
};
}

namespace Multithreading {
class Mutex {
public:
    int pad[8];
    Mutex(bool recursive, int unused);
    ~Mutex();
};
}

template <int N>
class ChunkPool {
public:
    bool Grow(unsigned int count);
};

namespace CCCreature {
class LockedQueue : public ChunkPool<8> {
public:
    LockedQueue(unsigned int capacity);
    std::vector<void*> blocks;
    std::vector<void*> records;
    unsigned int usedCount;
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x006B9CB0
CCCreature::LockedQueue::LockedQueue(unsigned int capacity)
    : blocks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (capacity > 0) {
        ChunkPool<8>::Grow(capacity);
    }
}
