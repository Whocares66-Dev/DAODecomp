struct ClassInfo {
    int id;
    ClassInfo* parent;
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
        static int s_guard;
    };
};
class MessageRegistry {
public:
    void Register(void* owner, void* msgClass, void* handler);
};
}

class SetActiveQuestMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

struct JournalBaseA { int baseA_; };
struct JournalBaseB { int baseB_; };

class __multiple_inheritance Journal : public JournalBaseA, public JournalBaseB {
public:
    char pad0[0x1ec];
    bool HandleMessage_SetActiveQuestMessage(void* message);
    static void* StaticClassInfo();
    void RegisterHandler_SetActiveQuestMessage();
};

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (Journal::*fn)(void*));
    bool (Journal::*fn_)(void*);
};
inline MemberFunctionMessageHandler::MemberFunctionMessageHandler(bool (Journal::*fn)(void*)) : fn_(fn) {}
}
}

// FUNCTION: 0x006F5D20
void Journal::RegisterHandler_SetActiveQuestMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&Journal::HandleMessage_SetActiveQuestMessage);
    if ((SetActiveQuestMessage::GetType::s_guard & 1) == 0) {
        SetActiveQuestMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetActiveQuestMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(StaticClassInfo(), &SetActiveQuestMessage::s_classInfo, h);
}
