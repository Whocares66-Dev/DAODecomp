// Candidate for 0x004B8D00 ECPrivate::MemoryManager::MemoryManager.

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[8];
};
}

namespace ECPrivate {
class Pool {
public:
    Pool();
    ~Pool();
    int pad[0x120 / 4];
};

class StringPool {
public:
    StringPool();
    ~StringPool();
    int pad[0x130 / 4];
};

class BlockPool {
public:
    BlockPool();
    ~BlockPool();
    int pad[0x128 / 4];
};

class MemoryManager {
public:
    MemoryManager();
    Multithreading::Mutex mutex;
    ECPrivate::Pool pool;
    ECPrivate::StringPool stringPool;
    ECPrivate::BlockPool blockPoolA;
    ECPrivate::BlockPool blockPoolB;
    int poolSlots[4];
    unsigned currentPoolIndex;
};
}

extern int DAT_00BF4624;

// FUNCTION: 0x004B8D00
ECPrivate::MemoryManager::MemoryManager() : mutex(true, 0)
{
    currentPoolIndex = 0;
    DAT_00BF4624 = -1;
}
