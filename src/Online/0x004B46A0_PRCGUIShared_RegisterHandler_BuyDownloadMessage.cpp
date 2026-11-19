void* __cdecl operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
    int unk8;
    int unkC;
};

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
}

namespace BuyDownloadMessage {
namespace GetType {
extern unsigned s_guard;
}
extern ClassInfo s_classInfo;
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler;
}
}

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

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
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

class PRCGUIShared : public SmartData::SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PRCGUIShared();
    void HandleMessage_BuyDownloadMessage(void* message);
    void RegisterHandler_BuyDownloadMessage();
    static void* StaticClassInfo();
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    virtual void Dispatch(void* msg);
    void (PRCGUIShared::*fn)(void*);
    MemberFunctionMessageHandler(void (PRCGUIShared::*f)(void*)) : fn(f) {}
};
}
}

// FUNCTION: 0x004B46A0
void PRCGUIShared::RegisterHandler_BuyDownloadMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&PRCGUIShared::HandleMessage_BuyDownloadMessage);
    } else {
        h = 0;
    }
    if ((BuyDownloadMessage::GetType::s_guard & 1) == 0) {
        BuyDownloadMessage::GetType::s_guard |= 1;
        BuyDownloadMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register(StaticClassInfo(), &BuyDownloadMessage::s_classInfo, h);
}
