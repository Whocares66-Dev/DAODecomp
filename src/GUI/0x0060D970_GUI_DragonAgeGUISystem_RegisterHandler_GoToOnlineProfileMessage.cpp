#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
// The shared receiver declarations supply callbacks only.
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef GUISystem
#undef DragonAgeGUISystem
// Isolate the registry's legacy sender and incompatible vector declaration.
#define Messages RegistryMessageSender
#define vector RegistryVector
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef vector
#undef Messages

inline Messages::Private::MessageHandler::MessageHandler() {}
namespace GUI { class DragonAgeGUISystem; }
extern int DAT_00C3139C;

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
    bool HandleMessage_GoToOnlineProfileMessage(const GoToOnlineProfileMessage& message);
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

namespace GUI {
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
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::GoToOnlineProfileMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    *(bool (GUI::DragonAgeGUISystem::**)(const GUI::GoToOnlineProfileMessage&))&handlerFn =
        &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage;
}

// FUNCTION: 0x0060D970
void GUI::DragonAgeGUISystem::RegisterHandler_GoToOnlineProfileMessage()
{
    Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GoToOnlineProfileMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage>* h = new Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GoToOnlineProfileMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage>();
    GoToOnlineProfileMessage::GetType();
    void* c = GetClassInfoInline();
    ((MessageRegistry*)this)->Register((unsigned int*)c, (unsigned int*)&GoToOnlineProfileMessage::s_classInfo, (unsigned int)h);
}
