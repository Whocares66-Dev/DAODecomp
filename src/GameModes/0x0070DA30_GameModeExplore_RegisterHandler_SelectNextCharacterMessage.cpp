#include "MessageRegistry.h"
#include "SelectNextCharacterMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SelectNextCharacterMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const SelectNextCharacterMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::ForwardMessageToParty);
}

// FUNCTION: 0x0070DA30
void GameModeExplore::RegisterHandler_SelectNextCharacterMessage()
{
    Handler* h = new Handler();
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0) {
        SelectNextCharacterMessage::GetType::s_guard = SelectNextCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SelectNextCharacterMessage::s_classInfo, (unsigned int)h);
}
