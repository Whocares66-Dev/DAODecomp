// Candidate for 0x004CAF60 Multithreading::SynchSafeDeleteQueue::SynchSafeDeleteQueue.

namespace std {
template <class T>
struct vector {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    vector() {
        unk4 = 0;
        unk8 = 0;
        unkC = 0;
    }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    char pad[0x20];
};

class SynchSafeDeleteQueue {
public:
    SynchSafeDeleteQueue();
    std::vector<void*> queue;
    Mutex drainMutex;
    Mutex addMutex;
    unsigned char flag;
};
}

// FUNCTION: 0x004CAF60
Multithreading::SynchSafeDeleteQueue::SynchSafeDeleteQueue()
    : drainMutex(true, 3), addMutex(true, 3)
{
    flag = 0;
}
