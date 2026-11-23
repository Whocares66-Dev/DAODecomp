// Candidate for 0x004B4E30 PRCGUIShared::RegisterClass.

// The recovered headers contain incompatible embedded base declarations.
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"

#include "Messages/Observer.h"

namespace SmartData {
class AttrA {
public:
    virtual void* GetOwner();
    virtual ~AttrA();
};

class AttrB {
public:
    virtual ~AttrB();
};

class Attribute : public AttrA, public AttrB {
public:
    virtual ~Attribute();
    int unk8;
};

class SmartObject : public Messages::MessageObserver, public Attribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

class PRCGUIShared : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PRCGUIShared();
    static void* StaticClassInfo();
};

// The recovered return type is unused; retain the original no-result body.
#pragma warning(disable: 4716)
// FUNCTION: 0x004B4E30
int PRCGUIShared::RegisterClass()
{
    int* info = (int*)StaticClassInfo();
    if (*info == -1) {
        SmartData::SmartObject::RegisterClass();
        PRCGUIShared::RegisterMessageHandlers();
    }
}
