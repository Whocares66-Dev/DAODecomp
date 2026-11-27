// Candidate for 0x007194D0 GameModeCharGen::Clone.

#include "GameMode.h"
#include "GameModeCharGen.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)

class MessageObserver : public Messages::Observer {
public:
    virtual void OnNotify(void* message);
};

class AttrBase {
public:
    virtual void* GetOwner();
};

class AttrBase2 {
public:
    virtual void* GetOwner2();
};



// FUNCTION: 0x007194D0
SmartData::SmartObject* GameModeCharGen::Clone()
{
    return (SmartData::SmartObject*)(new GameModeCharGen(*this));
}
