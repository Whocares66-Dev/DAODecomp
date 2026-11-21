#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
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

void* operator_new(unsigned int size);

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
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

class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer {
public:
    bool HandleMessage_StartDraggingMessage(void* message);
    void RegisterHandler_StartDraggingMessage();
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

class StartDraggingMessage {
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
Messages::MessageClassNode StartDraggingMessage::s_classInfo;
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() : fn_(&GUI::DragonAgeGUISystem::HandleMessage_StartDraggingMessage) {}
    virtual ~MemberFunctionMessageHandler();
    bool (GUI::DragonAgeGUISystem::*fn_)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

// FUNCTION: 0x0060F9A0
void GUI::DragonAgeGUISystem::RegisterHandler_StartDraggingMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler();
    GUI::StartDraggingMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &GUI::StartDraggingMessage::s_classInfo, h);
}
