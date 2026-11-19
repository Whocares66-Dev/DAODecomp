// Candidate for 0x004EA220 ECResMan::TaskPool::TaskPool.

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[2];
};
}

namespace std {
template<class T>
class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace ECResMan {
class TaskPool {
public:
    TaskPool(unsigned int count);
    void* NewReadRequestTask();
    bool Grow(unsigned int count);
    std::vector<int> unk00;
    std::vector<int> unk10;
    int unk20;
    Multithreading::Mutex mutex24;
};
}

// FUNCTION: 0x004EA220
ECResMan::TaskPool::TaskPool(unsigned int count)
    : unk00(0), unk10(0), unk20(0), mutex24(false, 0)
{
    if (count > 0) {
        Grow(count);
    }
}
