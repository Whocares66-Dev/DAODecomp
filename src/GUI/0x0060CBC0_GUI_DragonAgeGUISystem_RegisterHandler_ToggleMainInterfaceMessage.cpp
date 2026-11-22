// Candidate for 0x0060CBC0 GUI::DragonAgeGUISystem::RegisterHandler_ToggleMainInterfaceMessage.
#include "ToggleMainInterfaceMessage.h"
#include "Messages/MessageReceiver.h"
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// The receiver declarations in this header contain only callback overloads.
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#define GUISystem GUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

class IGUISystem {
public:
    static void* StaticClassIdPtr();
};
namespace GUI {
class GUISystem : public GUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
class DragonAgeGUISystem : public Messages::MessageReceiver, public Messages::Observer, public DragonAgeGUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    char pad0[0x1f4];
    bool HandleMessage_ToggleMainInterfaceMessage(const ToggleMainInterfaceMessage& message);
    void RegisterHandler_ToggleMainInterfaceMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard |= 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
};
}
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    ToggleMainInterfaceMessage, &GUI::DragonAgeGUISystem::HandleMessage_ToggleMainInterfaceMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    bool (GUI::DragonAgeGUISystem::*callback)(const ToggleMainInterfaceMessage&) =
        &GUI::DragonAgeGUISystem::HandleMessage_ToggleMainInterfaceMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const ToggleMainInterfaceMessage&)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060CBC0
void GUI::DragonAgeGUISystem::RegisterHandler_ToggleMainInterfaceMessage()
{
    Handler* h = new Handler;
    if ((ToggleMainInterfaceMessage::GetType::s_guard & 1) == 0) {
        ToggleMainInterfaceMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleMainInterfaceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    DragonAgeGUISystem::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&ToggleMainInterfaceMessage::s_classInfo, (unsigned int)h);
}


