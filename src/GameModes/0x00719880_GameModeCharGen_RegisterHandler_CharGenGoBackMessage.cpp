#include "MessageRegistry.h"
#include "CharGenGoBackMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeCharGen.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeCharGen, CharGenGoBackMessage, &GameModeCharGen::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeCharGen::*Callback)(const CharGenGoBackMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeCharGen::HandleMessage_CharGenGoBackMessage);
}

// FUNCTION: 0x00719880
void GameModeCharGen::RegisterHandler_CharGenGoBackMessage()
{
    Handler* h = new Handler();
    if ((CharGenGoBackMessage::GetType::s_guard & 1) == 0) {
        CharGenGoBackMessage::GetType::s_guard = CharGenGoBackMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        CharGenGoBackMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&CharGenGoBackMessage::s_classInfo, (unsigned int)h);
}
