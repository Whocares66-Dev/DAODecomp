void* operator_new(unsigned int size);

class OpenTechnicalHelpMessage;

class BaseA { public: virtual void a(); int x; };
class BaseB { public: virtual void b(); int y; };

class PRCGUIShared : public BaseA, public BaseB {
public:
    static void* StaticClassInfo();
    bool HandleMessage_OpenTechnicalHelpMessage(const OpenTechnicalHelpMessage&);
    void RegisterHandler_OpenTechnicalHelpMessage();
};

namespace Messages {
class ClassInfo {
public:
    int unk0;
    const ClassInfo* parent;
    int unk8;
    int unkC;
};

class Message {
public:
    static ClassInfo s_classInfo;
};

namespace Private {
#pragma pack(push, 4)
typedef bool (PRCGUIShared::*Pmf)(const OpenTechnicalHelpMessage&);
class MessageHandler {
public:
    virtual ~MessageHandler();
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(Pmf f) : handler(f) { }
    int unk4;
    Pmf handler;
};
#pragma pack(pop)
}
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
    static void* Get();
};

class OpenTechnicalHelpMessage {
public:
    struct GetType {
        static unsigned s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x004B3DD0
void PRCGUIShared::RegisterHandler_OpenTechnicalHelpMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler(&PRCGUIShared::HandleMessage_OpenTechnicalHelpMessage);
    } else {
        h = 0;
    }
    if ((OpenTechnicalHelpMessage::GetType::s_guard & 1) == 0) {
        OpenTechnicalHelpMessage::GetType::s_guard |= 1;
        OpenTechnicalHelpMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &OpenTechnicalHelpMessage::s_classInfo, h);
}
