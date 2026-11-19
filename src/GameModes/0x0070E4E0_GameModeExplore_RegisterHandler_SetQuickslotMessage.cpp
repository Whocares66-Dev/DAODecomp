// Candidate for 0x0070E4E0 GameModeExplore::RegisterHandler_SetQuickslotMessage.

void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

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

class MessageRegistry {
public:
    void Register(ClassInfo* classInfoBase, ClassInfo* classInfo, void* handler);
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
};
}
}

class SetQuickslotMessage {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

class GameMode {
public:
    static void* StaticClassInfo();
};

class ObserverBase {
};

// keeps its own GameModeExplore: C3083 'GetClassInfo': the symbol to the left of a '::' must be a type
class GameModeExplore : public GameMode, public ObserverBase {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
    bool HandleMessage(const SetQuickslotMessage& msg);
    bool HandleMessage_SetQuickslotMessage(void* msg);
    void RegisterHandler_SetQuickslotMessage();
};

namespace Messages {
namespace Private {
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    virtual ~MemberFunctionMessageHandler();
    bool (C::*handler)(void*);
    MemberFunctionMessageHandler()
        : handler(&C::HandleMessage_SetQuickslotMessage)
    {
    }
};
}
}

// FUNCTION: 0x0070E4E0
void GameModeExplore::RegisterHandler_SetQuickslotMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SetQuickslotMessage, &GameModeExplore::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    Handler* r;
    if (h != 0)
    {
        h->Handler::MemberFunctionMessageHandler();
        r = h;
    }
    else
    {
        r = 0;
    }
    h = r;
    if ((SetQuickslotMessage::GetType::s_guard & 1) == 0)
    {
        SetQuickslotMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetQuickslotMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0)
    {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        GameModeExplore::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    Messages::MessageRegistry* reg = (Messages::MessageRegistry*)this;
    reg->Register(&GameModeExplore::s_classInfo, &SetQuickslotMessage::s_classInfo, h);
}
