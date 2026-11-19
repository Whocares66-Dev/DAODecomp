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
    void RegisterHandler_MarkCodexAsReadMessage();
    static void* StaticClassInfo();
    bool HandleMessage_MarkCodexAsReadMessage(void* message);
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() {}
    virtual ~MemberFunctionMessageHandler();
    bool (Journal::*fn)(void*);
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

class MarkCodexAsReadMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

// FUNCTION: 0x006EF340
void Journal::RegisterHandler_MarkCodexAsReadMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        (Messages::Private::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        h->Messages::Private::MemberFunctionMessageHandler::MemberFunctionMessageHandler();
        h->fn = &Journal::HandleMessage_MarkCodexAsReadMessage;
    } else {
        h = 0;
    }
    if ((MarkCodexAsReadMessage::GetType::s_guard & 1) == 0) {
        MarkCodexAsReadMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MarkCodexAsReadMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(Journal::StaticClassInfo(), &MarkCodexAsReadMessage::s_classInfo, h);
}
