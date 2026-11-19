class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace GUI {

struct ClassNode {
    int unk0;
    void* parent;
};

class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };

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

}

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};
class Message {
public:
    static MessageClassNode s_classInfo;
};
}

namespace GUI {
class StopDraggingMessage {
public:
    static Messages::MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

class MessageRegistry {
public:
    void Register(GUI::ClassNode* guiClass, Messages::MessageClassNode* msgClass, void* handler);
};

namespace GUI {
class DragonAgeGUISystem : public MessageRegistry, public StubBaseA, public StubBaseB {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_StopDraggingMessage(const StopDraggingMessage& message);
    void RegisterHandler_StopDraggingMessage();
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
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(const GUI::StopDraggingMessage&)) : fn_(f) {}
    int unk4;
    bool (GUI::DragonAgeGUISystem::*fn_)(const GUI::StopDraggingMessage&);
};
}
}

namespace GUI {
    ClassNode GUISystem::s_classInfo;
    ClassNode DragonAgeGUISystem::s_classInfo;
    Messages::MessageClassNode StopDraggingMessage::s_classInfo;
}

// FUNCTION: 0x0060FA30
void GUI::DragonAgeGUISystem::RegisterHandler_StopDraggingMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&DragonAgeGUISystem::HandleMessage_StopDraggingMessage);
    StopDraggingMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&s_classInfo, &StopDraggingMessage::s_classInfo, h);
}
