class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

struct ClassNode {
    int unk0;
    void* parent;
};

namespace Messages {
class Message {
public:
    static ClassNode s_classInfo;
};

class GameMessage {
public:
    static ClassNode s_classInfo;
    __forceinline static ClassNode* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

class ToggleFullScreenGUIMessage {
public:
    static ClassNode s_classInfo;
    __forceinline static ClassNode* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            Messages::GameMessage::GetType();
            s_classInfo.parent = &Messages::GameMessage::s_classInfo;
        }
        return &s_classInfo;
    }
};

class MessageRegistry {
public:
    void Register(ClassNode* guiClass, ClassNode* msgClass, void* handler);
};

class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };

namespace GUI {
class GUISystem : public StubBaseA, public StubBaseB {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};

class DragonAgeGUISystem : public GUISystem {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_ToggleFullScreenGUIMessage(void* message);
    void RegisterHandler_ToggleFullScreenGUIMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};

class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn_(f) {}
    int pad4;
    bool (GUI::DragonAgeGUISystem::*fn_)(void*);
};
}
}

// FUNCTION: 0x0060F790
void GUI::DragonAgeGUISystem::RegisterHandler_ToggleFullScreenGUIMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&DragonAgeGUISystem::HandleMessage_ToggleFullScreenGUIMessage);
    ToggleFullScreenGUIMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&s_classInfo, &ToggleFullScreenGUIMessage::s_classInfo, h);
}
