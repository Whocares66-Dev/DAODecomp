// Candidate for 0x005E7BF0 CClientOptions::RegisterHandler_CommitOptionsMessage.

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class CommitOptionsMessage;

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
    bool HandleMessage_CommitOptionsMessage(const CommitOptionsMessage& msg);
    void RegisterHandler_CommitOptionsMessage();
};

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

class CommitOptionsMessage {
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

// FUNCTION: 0x005E7BF0
void CClientOptions::RegisterHandler_CommitOptionsMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CClientOptions, CommitOptionsMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<CClientOptions, CommitOptionsMessage>(
            &CClientOptions::HandleMessage_CommitOptionsMessage);
    if ((CommitOptionsMessage::GetType::s_guard & 1) == 0) {
        CommitOptionsMessage::GetType::s_guard = CommitOptionsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CommitOptionsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(CClientOptions::StaticClassInfo(), &CommitOptionsMessage::s_classInfo, h);
}
