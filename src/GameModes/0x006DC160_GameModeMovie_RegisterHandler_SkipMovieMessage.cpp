#include "MessageRegistry.h"
#include "SkipMovieMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeMovie.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeMovie, SkipMovieMessage, &GameModeMovie::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeMovie::*Callback)(const SkipMovieMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GameModeMovie::HandleMessage_SkipMovieMessage;
}

// FUNCTION: 0x006DC160
void GameModeMovie::RegisterHandler_SkipMovieMessage()
{
    Handler* h = new Handler();
    if ((SkipMovieMessage::GetType::s_guard & 1) == 0) {
        SkipMovieMessage::GetType::s_guard = SkipMovieMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SkipMovieMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SkipMovieMessage::s_classInfo, (unsigned int)h);
}
