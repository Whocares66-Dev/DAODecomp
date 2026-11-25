// Candidate for 0x0060CC70 GUI::DragonAgeGUISystem::RegisterHandler_HideFullScreenGUIMessage.
#include "HideFullScreenGUIMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
// The receiver declarations in this header contain only callback overloads.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "IGUISystem.h"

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
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&HideFullScreenGUIMessage::s_classInfo, (unsigned int)h);
}


