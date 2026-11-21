#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace GUI { class DragonAgeGUISystem; }
extern int DAT_00C3139C;

class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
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
    int unk4;
};
template<class C, class M, bool (C::*F)(void*)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() : fn_(F) {}
    virtual void Handle(void* message);
    bool (C::*fn_)(void*);
};
}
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
    struct GetClassInfo {
        static unsigned s_guard;
    };
    __forceinline static void* GetClassInfoInline() {
        if ((GetClassInfo::s_guard & 1) == 0) {
            GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
ClassNode GUISystem::s_classInfo;
unsigned GUISystem::GetClassInfo::s_guard;

class DragonAgeGUISystem : public GUISystem, public ::Messages::Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~DragonAgeGUISystem();
    void RegisterHandler_GoToOnlineProfileMessage();
    bool HandleMessage_GoToOnlineProfileMessage(void* message);
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static unsigned s_guard;
    };
    __forceinline static void* GetClassInfoInline() {
        if ((GetClassInfo::s_guard & 1) == 0) {
            GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
            GUISystem::GetClassInfoInline();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
};
ClassNode DragonAgeGUISystem::s_classInfo;
unsigned DragonAgeGUISystem::GetClassInfo::s_guard;
}

class GoToOnlineProfileMessage {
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
Messages::MessageClassNode GoToOnlineProfileMessage::s_classInfo;

// FUNCTION: 0x0060D970
void GUI::DragonAgeGUISystem::RegisterHandler_GoToOnlineProfileMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GoToOnlineProfileMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage>* h = new Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GoToOnlineProfileMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage>();
    GoToOnlineProfileMessage::GetType();
    void* c = GetClassInfoInline();
    ((MessageRegistry*)this)->Register(c, &GoToOnlineProfileMessage::s_classInfo, h);
}
