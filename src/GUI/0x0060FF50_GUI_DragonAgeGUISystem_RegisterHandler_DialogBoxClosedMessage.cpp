#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
struct ClassNode {
    int id;
    ClassNode* parent;
};

namespace Messages {
class Message {
public:
    static ClassNode s_classInfo;
};

class MessageRegistry {
public:
    void Register(ClassNode* owner, ClassNode* msg, void* handler);
};


}

namespace GUI {
class IGUISystem {
public:
    static void* StaticClassIdPtr();
};

class GUISystem {
public:
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};

class DragonAgeGUISystem;
typedef bool (DragonAgeGUISystem::*HandlerFn)(void* message);

class DragonAgeGUISystem : public GUISystem, public Messages::Observer {
public:
    bool HandleMessage_DialogBoxClosedMessage(void* message);
    void RegisterHandler_DialogBoxClosedMessage();
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
};

class DialogBoxClosedMessage {
public:
    static ClassNode s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler();
    HandlerFn fn;
    MemberFunctionMessageHandler(HandlerFn f) : fn(f) {}
};
}

// FUNCTION: 0x0060FF50
void GUI::DragonAgeGUISystem::RegisterHandler_DialogBoxClosedMessage()
{
    GUI::MemberFunctionMessageHandler* h = new GUI::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_DialogBoxClosedMessage);
    if ((GUI::DialogBoxClosedMessage::GetType::s_guard & 1) == 0) {
        GUI::DialogBoxClosedMessage::GetType::s_guard |= 1;
        GUI::DialogBoxClosedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GUI::DragonAgeGUISystem::GetClassInfo::s_guard & 1) == 0) {
        GUI::DragonAgeGUISystem::GetClassInfo::s_guard |= 1;
        if ((GUI::GUISystem::GetClassInfo::s_guard & 1) == 0) {
            GUI::GUISystem::GetClassInfo::s_guard |= 1;
            GUI::GUISystem::s_classInfo.parent = (ClassNode*)GUI::IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &GUI::DialogBoxClosedMessage::s_classInfo, h);
}
