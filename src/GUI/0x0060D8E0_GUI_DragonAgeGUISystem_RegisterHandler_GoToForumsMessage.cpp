#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GoToForumsMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToForumsMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToForumsMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToForumsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToForumsMessage;
}

// FUNCTION: 0x0060D8E0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToForumsMessage()
{
    Handler* h = new Handler;
    if ((GUI::GoToForumsMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToForumsMessage::GetType::s_guard |= 1;
        GUI::GoToForumsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::GoToForumsMessage::s_classInfo, (unsigned int)h);
}
