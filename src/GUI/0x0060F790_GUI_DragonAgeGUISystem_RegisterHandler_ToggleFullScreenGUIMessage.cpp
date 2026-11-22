// Candidate for 0x0060F790 GUI::DragonAgeGUISystem::RegisterHandler_ToggleFullScreenGUIMessage.
#include "ToggleFullScreenGUIMessage.h"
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
    bool HandleMessage_ToggleFullScreenGUIMessage(const ToggleFullScreenGUIMessage& message);
    void RegisterHandler_ToggleFullScreenGUIMessage();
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
    ToggleFullScreenGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage_ToggleFullScreenGUIMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    bool (GUI::DragonAgeGUISystem::*callback)(const ToggleFullScreenGUIMessage&) =
        &GUI::DragonAgeGUISystem::HandleMessage_ToggleFullScreenGUIMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const ToggleFullScreenGUIMessage&)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060F790
void GUI::DragonAgeGUISystem::RegisterHandler_ToggleFullScreenGUIMessage()
{
    Handler* h = new Handler;
    if ((ToggleFullScreenGUIMessage::GetType::s_guard & 1) == 0) {
        ToggleFullScreenGUIMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    DragonAgeGUISystem::GetClassInfo();
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo,
        (unsigned int*)&ToggleFullScreenGUIMessage::s_classInfo, (unsigned int)h);
}


