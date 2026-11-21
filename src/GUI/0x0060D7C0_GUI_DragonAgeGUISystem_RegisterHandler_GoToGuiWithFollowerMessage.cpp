#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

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

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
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

class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer {
public:
    bool HandleMessage_GoToGuiWithFollowerMessage(void* message);
    void RegisterHandler_GoToGuiWithFollowerMessage();
    static ClassNode s_classInfo;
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
ClassNode DragonAgeGUISystem::s_classInfo;

class GoToGuiWithFollowerMessage {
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
Messages::MessageClassNode GoToGuiWithFollowerMessage::s_classInfo;
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    virtual void Handle(void* message);
    bool (GUI::DragonAgeGUISystem::*fn)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

// FUNCTION: 0x0060D7C0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToGuiWithFollowerMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_GoToGuiWithFollowerMessage);
    GUI::GoToGuiWithFollowerMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &GUI::GoToGuiWithFollowerMessage::s_classInfo, h);
}
