struct ClassInfo {
    int id;
    ClassInfo* parent;
};

class MessageRegistry {
public:
    void Register(void* classInfo, ClassInfo* messageClassInfo, void* handler);
};

void* operator_new(unsigned int size);

class JournalBaseA {
public:
    virtual ~JournalBaseA();
    int padA[3];
};

class JournalBaseB {
public:
    virtual ~JournalBaseB();
    int padB[3];
};

class Journal : public JournalBaseA, public JournalBaseB {
public:
    void RegisterHandler_MarkAllCodexAsReadMessage();
    static void* StaticClassInfo();
    bool HandleMessage_MarkAllCodexAsReadMessage(void* message);
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() {}
    virtual ~MemberFunctionMessageHandler();
    bool (Journal::*fn)(void*);
    int unk0C;
};
}
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};
}

class MarkAllCodexAsReadMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

// FUNCTION: 0x006EE550
void Journal::RegisterHandler_MarkAllCodexAsReadMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler();
        h->fn = &Journal::HandleMessage_MarkAllCodexAsReadMessage;
    } else {
        h = 0;
    }
    if ((MarkAllCodexAsReadMessage::GetType::s_guard & 1) == 0) {
        MarkAllCodexAsReadMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MarkAllCodexAsReadMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(Journal::StaticClassInfo(), &MarkAllCodexAsReadMessage::s_classInfo, h);
}
