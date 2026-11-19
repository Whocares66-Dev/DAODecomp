namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};
class Message {
public:
    static MessageClassNode s_classInfo;
};
class GameMessage {
public:
    static MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
MessageClassNode GameMessage::s_classInfo;
MessageClassNode Message::s_classInfo;

namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
    int pad4;
};
template<class C, class M> class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (C::*f)(void*)) : fn_(f) {}
    bool (C::*fn_)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

class IBase1 {
public:
    virtual void vfA();
};
class IBase2 {
public:
    virtual void vfB();
};

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class GUISystem {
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
ClassNode GUISystem::s_classInfo;

class DragonAgeGUISystem : public IBase1, public IBase2 {
public:
    bool HandleMessage_HideContextMenuMessage(void* message);
    void RegisterHandler_HideContextMenuMessage();
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUISystem::GetClassInfo();
        }
        return &s_classInfo;
    }
};
ClassNode DragonAgeGUISystem::s_classInfo;
}

class HideContextMenuMessage {
public:
    static Messages::MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            Messages::GameMessage::GetType();
            s_classInfo.parent = &Messages::GameMessage::s_classInfo;
        }
        return &s_classInfo;
    }
};
Messages::MessageClassNode HideContextMenuMessage::s_classInfo;

// FUNCTION: 0x0060CDD0
void GUI::DragonAgeGUISystem::RegisterHandler_HideContextMenuMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideContextMenuMessage>* h =
        new Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideContextMenuMessage>(&GUI::DragonAgeGUISystem::HandleMessage_HideContextMenuMessage);
    HideContextMenuMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &HideContextMenuMessage::s_classInfo, h);
}
