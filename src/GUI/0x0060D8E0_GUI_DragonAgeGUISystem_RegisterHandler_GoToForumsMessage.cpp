// Candidate for 0x0060DA00 GUI::DragonAgeGUISystem::RegisterHandler_GoToForumsMessage.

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

#pragma pointers_to_members(multiple_inheritance)

namespace GUI {
struct ClassNode {
    int id;
    void* parent;
};

class StubBaseB { public: int unkB; };

class GUISystem {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};

class DragonAgeGUISystem : public GUISystem, public StubBaseB {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    bool HandleMessage_GoToForumsMessage(void* message);
    void RegisterHandler_GoToForumsMessage();
};

class GoToForumsMessage {
public:
    static Messages::MessageClassNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};
}

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn_(f) {}
    int unk4;
    bool (GUI::DragonAgeGUISystem::*fn_)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(GUI::ClassNode* guiClass, Messages::MessageClassNode* msgClass, void* handler);
};

// FUNCTION: 0x0060D8E0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToForumsMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&DragonAgeGUISystem::HandleMessage_GoToForumsMessage);
    if ((GoToForumsMessage::GetType::s_guard & 1) == 0) {
        GoToForumsMessage::GetType::s_guard = GoToForumsMessage::GetType::s_guard | 1;
        GoToForumsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DragonAgeGUISystem::GetClassInfo::s_guard & 1) == 0) {
        DragonAgeGUISystem::GetClassInfo::s_guard = DragonAgeGUISystem::GetClassInfo::s_guard | 1;
        if ((GUISystem::GetClassInfo::s_guard & 1) == 0) {
            GUISystem::GetClassInfo::s_guard = GUISystem::GetClassInfo::s_guard | 1;
            GUISystem::s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        DragonAgeGUISystem::s_classInfo.parent = &GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&DragonAgeGUISystem::s_classInfo, &GoToForumsMessage::s_classInfo, h);
}
