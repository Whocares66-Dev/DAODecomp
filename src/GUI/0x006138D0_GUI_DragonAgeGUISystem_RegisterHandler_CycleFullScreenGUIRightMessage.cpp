#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace Messages {
class MessageObserver {
};

}

class IGUISystem : public Messages::MessageObserver, public Messages::Observer {
public:
    static void* StaticClassIdPtr();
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
class GameMessage {
public:
    static MessageClassNode s_classInfo;
    __forceinline static MessageClassNode* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

class CycleFullScreenGUIRightMessage {
public:
    static Messages::MessageClassNode s_classInfo;
    __forceinline static Messages::MessageClassNode* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            Messages::GameMessage::GetType();
            s_classInfo.parent = &Messages::GameMessage::s_classInfo;
        }
        return &s_classInfo;
    }
};

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

class GUISystem : public IGUISystem {
public:
    static ClassNode s_classInfo;
    __forceinline static ClassNode* GetClassInfo() {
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
    __forceinline static ClassNode* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
    bool HandleMessage_CycleFullScreenGUIRightMessage(void* message);
    void RegisterHandler_CycleFullScreenGUIRightMessage();
};
}


namespace Messages {
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    virtual void Handle(void* message);
    int unk4;
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::DragonAgeGUISystem::*f)(void*)) : fn_(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (GUI::DragonAgeGUISystem::*fn_)(void*);
};
}
}

// FUNCTION: 0x006138D0
void GUI::DragonAgeGUISystem::RegisterHandler_CycleFullScreenGUIRightMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUIRightMessage);
    CycleFullScreenGUIRightMessage::GetType();
    GetClassInfo();
    ((MessageRegistry*)this)->Register(&GUI::DragonAgeGUISystem::s_classInfo, &CycleFullScreenGUIRightMessage::s_classInfo, h);
}
