// Candidate for 0x0060FEA0 GUI::DragonAgeGUISystem::RegisterHandler_HideGUIScreenMessage.
#include "HideGUIScreenMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
// The receiver declarations in this header contain only callback overloads.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "IGUISystem.h"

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
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&HideGUIScreenMessage::s_classInfo, (unsigned int)h);
}


