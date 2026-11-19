// Candidate for 0x006C3DD0 ChunkPool<160>::ChunkPool.

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[8];
};
}

namespace std {
template<class T>
class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    int pad[4];
    ~vector() { _Tidy(); }
};
}

template<int N>
class ChunkPool {
public:
    ChunkPool(unsigned int count);
    std::vector<void*> chunks;
    std::vector<void*> records;
    int usedCount;
    Multithreading::Mutex mutex;
    bool Grow(unsigned int count);
    ~ChunkPool();
};

// FUNCTION: 0x006C3DD0
template<int N>
ChunkPool<N>::ChunkPool(unsigned int count)
    : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0) {
        Grow(count);
    }
}

template ChunkPool<160>::ChunkPool(unsigned int count);
