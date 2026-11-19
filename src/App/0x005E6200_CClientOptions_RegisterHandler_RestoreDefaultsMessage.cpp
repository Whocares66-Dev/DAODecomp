// Candidate for 0x005E6200 CClientOptions::RegisterHandler_RestoreDefaultsMessage.

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class RestoreDefaultsMessage;
class CClientOptions;

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};
namespace Private {
template<class C, class M>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (C::*f)(const M&)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (C::*fn)(const M&);
};
}
}

class RestoreDefaultsMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, ClassInfo* b, void* c);
};

class MiBase1 {
public:
    int unk0;
};
class MiBase2 {
public:
    int unk0;
};

class CClientOptions : public MiBase1, public MiBase2 {
public:
    static void* StaticClassInfo();
    bool HandleMessage_RestoreDefaultsMessage(const RestoreDefaultsMessage& msg);
    void RegisterHandler_RestoreDefaultsMessage();
};

// FUNCTION: 0x005E6200
void CClientOptions::RegisterHandler_RestoreDefaultsMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CClientOptions, RestoreDefaultsMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<CClientOptions, RestoreDefaultsMessage>(
            &CClientOptions::HandleMessage_RestoreDefaultsMessage);
    if ((RestoreDefaultsMessage::GetType::s_guard & 1) == 0) {
        RestoreDefaultsMessage::GetType::s_guard = RestoreDefaultsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RestoreDefaultsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(CClientOptions::StaticClassInfo(), &RestoreDefaultsMessage::s_classInfo, h);
}
