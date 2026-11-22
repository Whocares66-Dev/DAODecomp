#include "SetAddInSeenMessage.h"
#include "Messages/MessageObserver.h"

// These standalone headers also describe the observer's base classes.
#define Observer StandaloneObserver
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Observer
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver

#define std RegistryContainers
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std
#include "Messages/Private/MessageHandler.h"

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

// Complete the receiver's inheritance and registration declarations locally.
#define PRCGUIShared PRCGUIShared : public SmartData::SmartObject
#define HandleMessage(arg) HandleMessage(arg); \
    __if_exists(SmartObject) { __if_not_exists(StaticClassInfo) { \
        static void* StaticClassInfo(); \
        bool HandleMessage_SetAddInSeenMessage(const ::SetAddInSeenMessage&); \
        void RegisterHandler_SetAddInSeenMessage(); } }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage
#undef PRCGUIShared

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    PRCGUIShared, SetAddInSeenMessage, &PRCGUIShared::HandleMessage> SetAddInSeenHandler;

template<> inline SetAddInSeenHandler::MemberFunctionMessageHandler()
{
    typedef bool (PRCGUIShared::*Callback)(const SetAddInSeenMessage&);
    Callback callback = &PRCGUIShared::HandleMessage_SetAddInSeenMessage;
    memcpy(&handlerFn, &callback, sizeof(callback));
}

// FUNCTION: 0x004B4420
void PRCGUIShared::RegisterHandler_SetAddInSeenMessage()
{
    SetAddInSeenHandler* handler = new SetAddInSeenHandler;
    if ((SetAddInSeenMessage::GetType::s_guard & 1) == 0) {
        SetAddInSeenMessage::GetType::s_guard |= 1;
        SetAddInSeenMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        static_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&SetAddInSeenMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
}
