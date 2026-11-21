#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {


class ScopedLock {
public:
    char unk0;
    Mutex* mutex;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace std {
template<class T>
struct vector {
    void push_back(const T& value);
};
}

namespace Physics {
class PhysicsScene {
public:
    void QueueControllerRelease(unsigned int controller);
    int unk0;
    int unk4;
    char pad8[0x12C];
    std::vector<unsigned int> controllerReleaseQueue;  // +0x134
};
}

// FUNCTION: 0x00829E10
namespace Physics {
void PhysicsScene::QueueControllerRelease(unsigned int controller)
{
    Multithreading::ScopedLock lock(&this->unk4, false);
    lock.Lock(-1);
    this->controllerReleaseQueue.push_back(controller);
}
}
