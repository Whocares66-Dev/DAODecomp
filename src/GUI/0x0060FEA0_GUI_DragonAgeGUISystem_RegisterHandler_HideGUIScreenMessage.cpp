// Candidate for 0x0060FEA0 GUI::DragonAgeGUISystem::RegisterHandler_HideGUIScreenMessage.
#include "HideGUIScreenMessage.h"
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
class DragonAgeGUISystem : public DragonAgeGUISystemCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_HideGUIScreenMessage(const HideGUIScreenMessage& message);
    void RegisterHandler_HideGUIScreenMessage();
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
    HideGUIScreenMessage, &GUI::DragonAgeGUISystem::HandleMessage_HideGUIScreenMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    bool (GUI::DragonAgeGUISystem::*callback)(const HideGUIScreenMessage&) =
        &GUI::DragonAgeGUISystem::HandleMessage_HideGUIScreenMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const HideGUIScreenMessage&)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060FEA0
void GUI::DragonAgeGUISystem::RegisterHandler_HideGUIScreenMessage()
{
    Handler* h = new Handler;
    if ((HideGUIScreenMessage::GetType::s_guard & 1) == 0) {
        HideGUIScreenMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideGUIScreenMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    DragonAgeGUISystem::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&HideGUIScreenMessage::s_classInfo, (unsigned int)h);
}


