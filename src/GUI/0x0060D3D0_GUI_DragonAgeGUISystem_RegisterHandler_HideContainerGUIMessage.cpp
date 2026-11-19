class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

struct ClassNode {
    int unk0;
    void* parent;
};

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};
class Message {
public:
    static MessageClassNode s_classInfo;
};

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
}
}

namespace GUI {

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

class DragonAgeGUISystem : public GUISystem {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_HideContainerGUIMessage(void* message);
    void RegisterHandler_HideContainerGUIMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUISystem::GetClassInfo();
        }
        return &s_classInfo;
    }
};

class HideContainerGUIMessage {
public:
    static ClassNode s_classInfo;
    __forceinline static ClassNode* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn_(f) {}
    bool (GUI::DragonAgeGUISystem::*fn_)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(ClassNode* guiClass, Messages::MessageClassNode* msgClass, void* handler);
};

namespace GUI {
    ClassNode GUISystem::s_classInfo;
    ClassNode DragonAgeGUISystem::s_classInfo;
    ClassNode HideContainerGUIMessage::s_classInfo;
}

// FUNCTION: 0x0060D3D0
void GUI::DragonAgeGUISystem::RegisterHandler_HideContainerGUIMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&DragonAgeGUISystem::HandleMessage_HideContainerGUIMessage);
    HideContainerGUIMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&s_classInfo, (Messages::MessageClassNode*)&HideContainerGUIMessage::s_classInfo, h);
}
