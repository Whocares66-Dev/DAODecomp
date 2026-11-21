#pragma once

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
    std::vector<void*> blocks;  // +0x0 own, 1 files
    std::vector<void*> records;  // +0x10 own, 1 files
    unsigned int usedCount;  // +0x20 own, 1 files
    Multithreading::Mutex mutex;  // +0x24 own, 1 files [width from tsv]
};
}

