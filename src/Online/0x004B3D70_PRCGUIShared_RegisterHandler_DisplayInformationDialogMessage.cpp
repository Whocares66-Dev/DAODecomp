class MessageRegistry {
public:
    static void* Get();
    void Register(void* classInfo, void* other, void* handler);
};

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

struct ClassInfo {
    void* unk0;
    ClassInfo* parent;
};

class Message {
public:
    static ClassInfo s_classInfo;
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

class DisplayInformationDialogMessage {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual bool Handle(void* message) = 0;
    int unk4;
};

template <class T, class M, bool (T::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    virtual bool Handle(void* message);
    bool (T::*fn)(const M&);
};
}
}

class PRCGUIShared : public SmartData::SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PRCGUIShared();
    static void* StaticClassInfo();
    bool HandleMessage_DisplayInformationDialogMessage(const DisplayInformationDialogMessage& message);
    void RegisterHandler_DisplayInformationDialogMessage();
};

// FUNCTION: 0x004B3D70
void PRCGUIShared::RegisterHandler_DisplayInformationDialogMessage()
{
    Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, DisplayInformationDialogMessage,
        &PRCGUIShared::HandleMessage_DisplayInformationDialogMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, DisplayInformationDialogMessage,
            &PRCGUIShared::HandleMessage_DisplayInformationDialogMessage>();
    if ((DisplayInformationDialogMessage::GetType::s_guard & 1) == 0) {
        DisplayInformationDialogMessage::GetType::s_guard = DisplayInformationDialogMessage::GetType::s_guard | 1;
        DisplayInformationDialogMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &DisplayInformationDialogMessage::s_classInfo, h);
}
