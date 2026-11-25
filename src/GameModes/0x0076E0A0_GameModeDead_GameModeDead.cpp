#include "GameMode.h"
#include "GameModeDead.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

class Attr1 {
public:
    virtual void FindMember();
};

class Attr2 {
public:
    virtual void* GetOwner();
};

class Attribute : public Attr1, public Attr2 {
public:
    virtual void FindMember();
    virtual void* GetOwner();
};





// FUNCTION: 0x0076E0A0
GameModeDead::GameModeDead(int a, int b) : GameMode(a, (void*)b)
{
    modeNumber = 2;
    disablesSaving = true;
    enablesSaving = false;
}
