// Candidate for 0x00798DB0 CCTrigger::Update.

#include "ObjectTimer.h"  // verified class header (tools/adopt.py)
class Clock {
public:
    static __int64 Microseconds();
};



class CCObject {
public:
    char pad0[0x2B8];
    ObjectTimer* objectTimer;
    void StepCommands(__int64 t);
};

class CCTrigger : public CCObject {
public:
    void Update();
};

// FUNCTION: 0x00798DB0
void CCTrigger::Update()
{
    __int64 t = Clock::Microseconds();
    this->objectTimer->Update();
    this->StepCommands(t);
}
