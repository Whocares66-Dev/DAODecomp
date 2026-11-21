#pragma once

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
}

namespace ECPrivate {
class StringPool {
public:
    StringPool();
    ~StringPool();
    int pad[0x130 / 4];
};
}

namespace ECPrivate {
class BlockPool {
public:
    BlockPool();
    ~BlockPool();
    int pad[0x128 / 4];
};
}

namespace ECPrivate {
class MemoryManager {
public:
    MemoryManager();
    Multithreading::Mutex mutex;  // +0x0 own, 1 files [width from tsv]
    ECPrivate::Pool pool;  // +0x20 own, 1 files [width from tsv]
    ECPrivate::StringPool stringPool;  // +0x140 own, 1 files [width from tsv]
    ECPrivate::BlockPool blockPoolA;  // +0x270 own, 1 files [width from tsv]
    ECPrivate::BlockPool blockPoolB;  // +0x398 own, 1 files [width from tsv]
    int poolSlots[4];  // +0x4C0 own, 1 files; also: ECPrivate::Pool*[4] poolSlots (structs.csv, 1 files)
    unsigned currentPoolIndex;  // +0x4D0 own, 1 files [width from tsv]; also: uint32_t currentPoolIndex (structs.csv, 1 files)
};
}
