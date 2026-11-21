#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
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


class SynchSafeDeleteQueue {
public:
    SynchSafeDeleteQueue();
    std::vector<void*> queue;
    Mutex drainMutex;
    Mutex addMutex;
    unsigned char flag;

    static SynchSafeDeleteQueue* Get();
};
}

// FUNCTION: 0x004CAFD0
Multithreading::SynchSafeDeleteQueue* Multithreading::SynchSafeDeleteQueue::Get()
{
    static Multithreading::SynchSafeDeleteQueue s_instance;
    return &s_instance;
}
