#include <vector>
// Keep the legacy observer container and the consolidated observer distinct.
#define vector ObserverVector
#define Observer LegacyObserver
#include "Messages/Observer.h"
#undef Observer
#undef vector
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver
#include "Messages/MessageReceiver.h"
#define Messages RegistryMessageSender
#define vector RegistryVector
#define allocator RegistryAllocator
#include "MessageRegistry.h"
#undef allocator
#undef vector
#undef Messages
#include "UpdateGameMessage.h"
#include "Messages/Private/MessageHandler.h"
#define PRCGUIShared PRCGUISharedHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef PRCGUIShared

extern unsigned int DAT_00C2B418;
extern void* DAT_00BF3FB8;
extern char DAT_00BF3FB4[];
void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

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
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class PRCGUIShared : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PRCGUIShared();
    static void* StaticClassInfo();
    bool HandleMessage_UpdateGameMessage(const UpdateGameMessage& message);
    void RegisterHandler_UpdateGameMessage();
};

// FUNCTION: 0x004B3E30
void PRCGUIShared::RegisterHandler_UpdateGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, UpdateGameMessage,
        &PRCGUIShared::HandleMessage_UpdateGameMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        *(bool (PRCGUIShared::**)(const UpdateGameMessage&))(&h->handlerFn) = &PRCGUIShared::HandleMessage_UpdateGameMessage;
    } else {
        h = 0;
    }
    if ((DAT_00C2B418 & 1) == 0) {
        DAT_00C2B418 |= 1;
        DAT_00BF3FB8 = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)DAT_00BF3FB4, (unsigned int)h);
}
