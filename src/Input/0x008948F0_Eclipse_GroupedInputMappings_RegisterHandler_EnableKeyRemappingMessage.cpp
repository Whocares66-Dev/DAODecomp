// Candidate for 0x008948F0 Eclipse::GroupedInputMappings::RegisterHandler_EnableKeyRemappingMessage.

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

struct MemberPtrPair {
    void* fn;
    int adj;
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
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual void Handle(void* msg) {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(MemberPtrPair p) throw() : pair(p) {}
    int unk4;
    MemberPtrPair pair;
};
}
class MessageRegistry {
public:
    void Register(void* info, ClassInfo* cls, void* handler);
};
}

class EnableKeyRemappingMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

namespace Eclipse {
namespace GroupedInputMappings {
void* StaticClassInfo();
bool HandleMessage_EnableKeyRemappingMessage(void* msg);
class GroupedInputMappings {
public:
    void RegisterHandler_EnableKeyRemappingMessage();
};
}
}

__forceinline MemberPtrPair MakePair(void* f)
{
    MemberPtrPair p;
    p.fn = f;
    p.adj = 0;
    return p;
}

// FUNCTION: 0x008948F0
void Eclipse::GroupedInputMappings::GroupedInputMappings::RegisterHandler_EnableKeyRemappingMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(MakePair((void*)HandleMessage_EnableKeyRemappingMessage));
    if ((EnableKeyRemappingMessage::GetType::s_guard & 1) == 0) {
        EnableKeyRemappingMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        EnableKeyRemappingMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(Eclipse::GroupedInputMappings::StaticClassInfo(), &EnableKeyRemappingMessage::s_classInfo, h);
}
