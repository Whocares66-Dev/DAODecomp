struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace Eclipse {
namespace GroupedInputMappings {
struct ObserverBase { int pad0; };
struct ReceiverBase { int pad0; };
class __multiple_inheritance GroupedInputMappings : public ObserverBase, public ReceiverBase {
public:
    static void* StaticClassInfo();
    void RegisterHandler_DisableKeyRemappingMessage();
    bool HandleMessage_DisableKeyRemappingMessage(void* msg);
};
}
}

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};
namespace Private {
template<class C, class M, bool (C::*F)(void*)>
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (C::*fn)(void*);
};
}
}

class DisableKeyRemappingMessage : public Messages::GameMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

// FUNCTION: 0x00894970
void Eclipse::GroupedInputMappings::GroupedInputMappings::RegisterHandler_DisableKeyRemappingMessage()
{
    Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings::GroupedInputMappings, DisableKeyRemappingMessage, &Eclipse::GroupedInputMappings::GroupedInputMappings::HandleMessage_DisableKeyRemappingMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<Eclipse::GroupedInputMappings::GroupedInputMappings, DisableKeyRemappingMessage, &Eclipse::GroupedInputMappings::GroupedInputMappings::HandleMessage_DisableKeyRemappingMessage>();
    if ((DisableKeyRemappingMessage::GetType::s_guard & 1) == 0) {
        DisableKeyRemappingMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisableKeyRemappingMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(Eclipse::GroupedInputMappings::GroupedInputMappings::StaticClassInfo(), &DisableKeyRemappingMessage::s_classInfo, h);
}
