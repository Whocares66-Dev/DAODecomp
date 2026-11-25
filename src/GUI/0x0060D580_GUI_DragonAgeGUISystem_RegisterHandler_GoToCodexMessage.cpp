#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GoToCodexMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToCodexMessage, &GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToCodexMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage;
}

// FUNCTION: 0x0060D580
void GUI::DragonAgeGUISystem::RegisterHandler_GoToCodexMessage()
{
    Handler* h = new Handler;
    if ((GUI::GoToCodexMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToCodexMessage::GetType::s_guard |= 1;
        GUI::GoToCodexMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::GoToCodexMessage::s_classInfo, (unsigned int)h);
}
