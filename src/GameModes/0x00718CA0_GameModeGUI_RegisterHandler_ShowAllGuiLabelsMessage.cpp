void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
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

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* msg);
};

template <class T, class M, bool (T::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() {
    }
    int pad4;
    struct Target {
        void* fn;
        int adj;
    } target;
};
}
}

class ShowAllGuiLabelsMessage {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};

class MessageRegistry {
public:
    void Register(ClassInfo* a, ClassInfo* b, void* c);
};

class GameMode {
public:
    static void* StaticClassInfo();
};

class GameModeGUI {
public:
    bool HandleMessage(const ShowAllGuiLabelsMessage& msg);
    bool HandleMessage_ShowAllGuiLabelsMessage(void* message);
    void RegisterHandler_ShowAllGuiLabelsMessage();
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};

// FUNCTION: 0x00718CA0
void GameModeGUI::RegisterHandler_ShowAllGuiLabelsMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ShowAllGuiLabelsMessage, &GameModeGUI::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameModeGUI::*pm)(void*) = &GameModeGUI::HandleMessage_ShowAllGuiLabelsMessage;
        Handler::Target v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        p->target = v;
        h = p;
    } else {
        h = 0;
    }
    if ((ShowAllGuiLabelsMessage::GetType::s_guard & 1) == 0) {
        ShowAllGuiLabelsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowAllGuiLabelsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeGUI::GetClassInfo::s_guard & 1) == 0) {
        GameModeGUI::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register(&s_classInfo, &ShowAllGuiLabelsMessage::s_classInfo, h);
}
