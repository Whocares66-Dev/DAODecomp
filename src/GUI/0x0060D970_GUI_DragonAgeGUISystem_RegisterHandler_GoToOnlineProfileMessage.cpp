#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GoToOnlineProfileMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToOnlineProfileMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToOnlineProfileMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage;
}

// FUNCTION: 0x0060D970
void GUI::DragonAgeGUISystem::RegisterHandler_GoToOnlineProfileMessage()
{
    Handler* h = new Handler;
    if ((GUI::GoToOnlineProfileMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToOnlineProfileMessage::GetType::s_guard |= 1;
        GUI::GoToOnlineProfileMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::GoToOnlineProfileMessage::s_classInfo, (unsigned int)h);
}
