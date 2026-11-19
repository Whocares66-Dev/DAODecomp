#include <windows.h>

namespace std {
template <class T>
struct vector {
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
struct Mutex {
    int pad[8];
    Mutex(bool recursive, int unused);
    ~Mutex();
};
}

struct CommandPool {
    std::vector<void*> blocks;
    std::vector<void*> records;
    unsigned int usedCount;
    Multithreading::Mutex mutex;
    CommandPool(unsigned int initialBlocks);
    bool AddBlock(unsigned int count);
};

// FUNCTION: 0x00746490
CommandPool::CommandPool(unsigned int initialBlocks)
    : blocks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (initialBlocks > 0) {
        AddBlock(initialBlocks);
    }
}
