namespace Messages {
struct ClassInfo {
    void* unk0;
    ClassInfo* parent;
};

class Message {
public:
    static ClassInfo s_classInfo;
};
}

class LoadModuleSkipUnauthorizedMessage {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};

#pragma pack(4)
class B1 { public: virtual void a(); };
class B2 { public: virtual void b(); };

class CClientExoApp : public B1, public B2 {
public:
    bool HandleMessage_LoadModuleSkipUnauthorizedMessage(const LoadModuleSkipUnauthorizedMessage& m);
    static void* StaticClassInfo();
    void RegisterHandler_LoadModuleSkipUnauthorizedMessage();
};

typedef bool (CClientExoApp::*HandlerPtr)(const LoadModuleSkipUnauthorizedMessage&);

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    void* unk4;
    HandlerPtr handler;
    MemberFunctionMessageHandler(HandlerPtr h) : handler(h) {}
};
}

class MessageRegistry {
public:
    void Register(void* a, Messages::ClassInfo* b, Private::MemberFunctionMessageHandler* c);
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x005DB5A0
void CClientExoApp::RegisterHandler_LoadModuleSkipUnauthorizedMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&CClientExoApp::HandleMessage_LoadModuleSkipUnauthorizedMessage);
    if ((LoadModuleSkipUnauthorizedMessage::GetType::s_guard & 1) == 0) {
        LoadModuleSkipUnauthorizedMessage::GetType::s_guard |= 1;
        LoadModuleSkipUnauthorizedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(StaticClassInfo(), &LoadModuleSkipUnauthorizedMessage::s_classInfo, h);
}
