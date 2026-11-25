// Candidate for 0x0060F790 GUI::DragonAgeGUISystem::RegisterHandler_ToggleFullScreenGUIMessage.
#include "ToggleFullScreenGUIMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
// The receiver declarations in this header contain only callback overloads.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "IGUISystem.h"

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
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ToggleFullScreenGUIMessage::s_classInfo, (unsigned int)h);
}


