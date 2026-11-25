#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "IGUISystem.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::DialogBoxClosedMessage, &GUI::DragonAgeGUISystem::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    bool (GUI::DragonAgeGUISystem::*callback)(const GUI::DialogBoxClosedMessage&) =
        &GUI::DragonAgeGUISystem::HandleMessage_DialogBoxClosedMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const GUI::DialogBoxClosedMessage&)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060FF50
void GUI::DragonAgeGUISystem::RegisterHandler_DialogBoxClosedMessage()
{
    Handler* h = new Handler;
    if ((DialogBoxClosedMessage::GetType::s_guard & 1) == 0) {
        DialogBoxClosedMessage::GetType::s_guard |= 1;
        DialogBoxClosedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&DialogBoxClosedMessage::s_classInfo, (unsigned int)h);
}
