#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
class Event {
public:
    void Wait(unsigned int timeoutMs);
};

}

namespace ECMemory {
void operator_delete(void* p);
}

namespace GUI {
namespace GUIPaperdoll {
class Command {
public:
    virtual ~Command() {}
    virtual void Execute() = 0;
    virtual void Finish();
};

struct CreateMorphOwner {
    virtual ~CreateMorphOwner();
    char pad0[0x88];
    Multithreading::Event doneEvent;
};

struct CreateMorphWorker {
    int pad0;
    int state;               // +0x4
    Multithreading::Mutex mutex; // +0x8
};

class CommandCreateMorph : public Command {
public:
    virtual ~CommandCreateMorph();
    virtual void Execute();
    virtual void Finish();
    unsigned char busy;      // +0x4
    unsigned char pad5[7];
    CreateMorphOwner* owner; // +0xc
    CreateMorphWorker* worker; // +0x10
};
}
}

// FUNCTION: 0x007B2A30
GUI::GUIPaperdoll::CommandCreateMorph::~CommandCreateMorph()
{
    if (owner != 0 && worker != 0) {
        if (worker->state != 3) {
            owner->doneEvent.Wait(0xffffffff);
        }
        if (owner != 0) {
            delete owner;
        }
        CreateMorphWorker* w = worker;
        if (w != 0) {
            w->mutex.~Mutex();
            ECMemory::operator_delete(w);
        }
    }
}
