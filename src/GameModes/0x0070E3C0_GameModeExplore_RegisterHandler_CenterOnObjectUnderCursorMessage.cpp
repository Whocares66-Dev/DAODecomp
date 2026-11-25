#include "MessageRegistry.h"
#include "CenterOnObjectUnderCursorMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnObjectUnderCursorMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const CenterOnObjectUnderCursorMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CenterOnObjectUnderCursorMessage);
}

// FUNCTION: 0x0070E3C0
void GameModeExplore::RegisterHandler_CenterOnObjectUnderCursorMessage()
{
    Handler* h = new Handler();
    if ((CenterOnObjectUnderCursorMessage::GetType::s_guard & 1) == 0) {
        CenterOnObjectUnderCursorMessage::GetType::s_guard = CenterOnObjectUnderCursorMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        CenterOnObjectUnderCursorMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&CenterOnObjectUnderCursorMessage::s_classInfo, (unsigned int)h);
}
