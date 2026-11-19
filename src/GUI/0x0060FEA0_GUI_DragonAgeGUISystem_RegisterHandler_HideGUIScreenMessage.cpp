// Candidate for 0x0060CC70 GUI::DragonAgeGUISystem::RegisterHandler_HideGUIScreenMessage.

struct ClassNode {
    int unk0;
    void* parent;
};

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class MessageRegistry {
public:
    void Register(ClassNode* owner, ClassNode* msgClass, void* handler);
};

namespace GUI {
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

#pragma pointers_to_members(multiple_inheritance)
class DragonAgeGUISystem {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_HideGUIScreenMessage(void* message);
    void RegisterHandler_HideGUIScreenMessage();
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
class Message {
public:
    static ClassNode s_classInfo;
};
class GameMessage {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn_(f) {}
    int unk4;
    bool (GUI::DragonAgeGUISystem::*fn_)(void*);
};
}
}

class HideGUIScreenMessage {
public:
    static ClassNode s_classInfo;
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

// FUNCTION: 0x0060FEA0
void GUI::DragonAgeGUISystem::RegisterHandler_HideGUIScreenMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_HideGUIScreenMessage);
    HideGUIScreenMessage::GetType();
    DragonAgeGUISystem::GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &HideGUIScreenMessage::s_classInfo, h);
}
