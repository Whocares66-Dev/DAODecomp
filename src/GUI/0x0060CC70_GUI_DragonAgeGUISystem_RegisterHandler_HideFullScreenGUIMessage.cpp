// Candidate for 0x0060CC70 GUI::DragonAgeGUISystem::RegisterHandler_HideFullScreenGUIMessage.
#include "HideFullScreenGUIMessage.h"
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
    bool HandleMessage_HideFullScreenGUIMessage(const HideFullScreenGUIMessage& message);
    void RegisterHandler_HideFullScreenGUIMessage();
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
    HideFullScreenGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_HideFullScreenGUIMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    bool (GUI::DragonAgeGUISystem::*callback)(const HideFullScreenGUIMessage&) =
        &GUI::DragonAgeGUISystem::HandleMessage_HideFullScreenGUIMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const HideFullScreenGUIMessage&)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060CC70
void GUI::DragonAgeGUISystem::RegisterHandler_HideFullScreenGUIMessage()
{
    Handler* h = new Handler;
    if ((HideFullScreenGUIMessage::GetType::s_guard & 1) == 0) {
        HideFullScreenGUIMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    DragonAgeGUISystem::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&HideFullScreenGUIMessage::s_classInfo, (unsigned int)h);
}


