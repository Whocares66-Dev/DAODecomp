#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "SetAddInSeenMessage.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);



namespace Messages {


class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};



class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class MessageRegistry {
public:
    void Register(void* classInfo, void* sci, void* handler);
};

class PRCGUIShared : public SmartData::SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PRCGUIShared();
    static void* StaticClassInfo();
    void HandleMessage_SetAddInSeenMessage(void* message);
    void RegisterHandler_SetAddInSeenMessage();
};



namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
};

class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(void (PRCGUIShared::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler();
    int unk4;
    void (PRCGUIShared::*fn)(void*);
};
}
}

// FUNCTION: 0x004B4420
void PRCGUIShared::RegisterHandler_SetAddInSeenMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&PRCGUIShared::HandleMessage_SetAddInSeenMessage);
    if ((SetAddInSeenMessage::GetType::s_guard & 1) == 0) {
        SetAddInSeenMessage::GetType::s_guard = SetAddInSeenMessage::GetType::s_guard | 1;
        SetAddInSeenMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(PRCGUIShared::StaticClassInfo(), &SetAddInSeenMessage::s_classInfo, h);
}
