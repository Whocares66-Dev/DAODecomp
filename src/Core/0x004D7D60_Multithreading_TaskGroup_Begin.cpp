#include "Multithreading/ThreadManager.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

class AtomicInt {
public:
    void Exchange(long v);
    long value;
};

class TaskGroup {
public:
    virtual ~TaskGroup();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual unsigned int GetTaskCount();
    void Begin();
    int pad4[6];
    AtomicInt atomicA;
    AtomicInt atomicB;
    int pad24;
    void** firstTask;
    void** lastTask;
};

}

// FUNCTION: 0x004D7D60
void Multithreading::TaskGroup::Begin()
{
    ThreadManager* tm = reinterpret_cast<ThreadManager*>(ThreadManager::Get());
    if (!tm->IsShuttingDown()) {
        int count;
        if (this->firstTask == 0) {
            count = 0;
        } else {
            count = ((int)this->lastTask - (int)this->firstTask) >> 2;
        }
        this->atomicA.Exchange(count - 1);
        this->atomicB.Exchange(this->firstTask == 0 ? 0 : ((int)this->lastTask - (int)this->firstTask) >> 2);
    }
}
