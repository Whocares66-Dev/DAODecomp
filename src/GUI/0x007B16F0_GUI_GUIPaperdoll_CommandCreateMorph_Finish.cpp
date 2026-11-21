// Candidate for 0x007B16F0 GUI::GUIPaperdoll::CommandCreateMorph::Finish.

#include "GUI/GUIPaperdoll/Command.h"  // verified class header (tools/adopt.py)
namespace Multithreading {
class Event {
public:
    void Wait(unsigned int timeoutMs);
};
}

namespace GUI {
namespace GUIPaperdoll {


struct CreateMorphOwner {
    char pad0[0x8c];
    Multithreading::Event doneEvent;
};

class CommandCreateMorph : public Command {
public:
    virtual ~CommandCreateMorph();
    virtual void Execute();
    virtual void Finish();
    unsigned char busy;      // +0x4
    unsigned char pad5[7];
    CreateMorphOwner* owner; // +0xc
};
}
}

// FUNCTION: 0x007B16F0
void GUI::GUIPaperdoll::CommandCreateMorph::Finish()
{
    if (busy != 0) {
        owner->doneEvent.Wait(0xffffffff);
        Execute();
        busy = 0;
    }
}
