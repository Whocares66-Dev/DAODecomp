#include "EC/ITimer.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
class Task {
public:
    Task(int kind);
    virtual ~Task() {}
    virtual int RunInline();
    virtual int Execute(float unused) = 0;
    virtual void RemoveFromQueue();
    virtual int GetStageCount();
};
}

namespace EC {

}

void* operator_new(unsigned int size);

class ReceiveUDPTask : public Multithreading::Task {
public:
    ReceiveUDPTask(unsigned int socket, void* owner);
    virtual ~ReceiveUDPTask();
    virtual int Execute(float timeBudget);
    int pad0[5];
    Multithreading::Task* unk18;
    void* unk1C;
    unsigned int unk20;
};

// FUNCTION: 0x00A411F0
ReceiveUDPTask::ReceiveUDPTask(unsigned int socket, void* owner)
    : Multithreading::Task(4)
{
    unk18 = (Multithreading::Task*)new EC::ITimer();
    unk20 = socket;
    unk1C = owner;
}
