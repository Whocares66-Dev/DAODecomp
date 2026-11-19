void* __cdecl operator_new(unsigned int size);

namespace Messages {
class Message {
public:
    struct ClassInfo { int unk00; void* parent; int unk08[2]; };
    static ClassInfo s_classInfo;
};

class GameMessage {
public:
    struct ClassInfo { int unk00; void* parent; };
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};

class MessageRegistry {
public:
    void Register(void* ci, void* classInfo, void* handler);
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
    virtual void Handle_WorldMapPreTransitionMessage(void* message);
};

template<class T, class M>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (T::*f)(const void*)) : fn(f) {}
    int unk4;
    bool (T::*fn)(const void*);
};
}
}

class WorldMapPreTransitionMessage {
public:
    struct ClassInfo { int unk00; void* parent; };
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};

class MessageReceiverBase {
public:
    virtual ~MessageReceiverBase() {}
};

class ObserverBase {
public:
    virtual ~ObserverBase() {}
};

class WorldMap : public MessageReceiverBase, public ObserverBase {
public:
    static void* StaticClassInfo();
    bool HandleMessage_WorldMapPreTransitionMessage(const void* msg);
    void RegisterHandler_WorldMapPreTransitionMessage();
};

// FUNCTION: 0x007011C0
void WorldMap::RegisterHandler_WorldMapPreTransitionMessage()
{
    Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapPreTransitionMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<WorldMap, WorldMapPreTransitionMessage>(&WorldMap::HandleMessage_WorldMapPreTransitionMessage);
    if ((WorldMapPreTransitionMessage::GetType::s_guard & 1) == 0) {
        WorldMapPreTransitionMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        WorldMapPreTransitionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<Messages::MessageRegistry*>(this)->Register(StaticClassInfo(), &WorldMapPreTransitionMessage::s_classInfo, h);
}
