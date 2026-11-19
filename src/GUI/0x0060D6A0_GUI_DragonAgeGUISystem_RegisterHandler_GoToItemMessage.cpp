namespace GUI {
struct ClassNode {
    int id;
    void* parent;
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

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class StubBaseB {
public:
    int unkB;
};

namespace GUI {

class GUISystem : public IGUISystem, public StubBaseB {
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

class StubBaseC {
public:
    int unkC;
};

class DragonAgeGUISystem : public GUISystem, public StubBaseC {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_GoToItemMessage(void* message);
    void RegisterHandler_GoToItemMessage();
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

class GoToItemMessage {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

ClassNode GUISystem::s_classInfo;
ClassNode DragonAgeGUISystem::s_classInfo;
ClassNode GoToItemMessage::s_classInfo;
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler();
    virtual void Handle(void* message);
    bool (GUI::DragonAgeGUISystem::*fn_)(void*);
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn_(f) {}
};
}
}

class MessageRegistry {
public:
    void Register(GUI::ClassNode* guiClass, GUI::ClassNode* msgClass, void* handler);
};

// FUNCTION: 0x0060D6A0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToItemMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&DragonAgeGUISystem::HandleMessage_GoToItemMessage);
    GoToItemMessage::GetType();
    DragonAgeGUISystem::GetClassInfo();
    ((MessageRegistry*)this)->Register(&s_classInfo, &GoToItemMessage::s_classInfo, h);
}
