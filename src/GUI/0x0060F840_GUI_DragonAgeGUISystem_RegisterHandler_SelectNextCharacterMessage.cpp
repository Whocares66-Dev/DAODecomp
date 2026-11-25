#include "GUI/DragonAgeGUISystem.h"
#include "SelectNextCharacterMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SelectNextCharacterMessage, &GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const SelectNextCharacterMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage;
}

// FUNCTION: 0x0060F840
void GUI::DragonAgeGUISystem::RegisterHandler_SelectNextCharacterMessage()
{
    Handler* h = new Handler;
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0) {
        SelectNextCharacterMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SelectNextCharacterMessage::s_classInfo, (unsigned int)h);
}
