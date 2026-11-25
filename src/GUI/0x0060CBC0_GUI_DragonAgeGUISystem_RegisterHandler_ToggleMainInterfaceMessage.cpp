// Candidate for 0x0060CBC0 GUI::DragonAgeGUISystem::RegisterHandler_ToggleMainInterfaceMessage.
#include "ToggleMainInterfaceMessage.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "IGUISystem.h"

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
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ToggleMainInterfaceMessage::s_classInfo, (unsigned int)h);
}


