#include "MessageRegistry.h"
#include "CenterOnObjectMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CenterOnObjectMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const CenterOnObjectMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CenterOnObjectMessage);
}

// FUNCTION: 0x0070E450
void GameModeExplore::RegisterHandler_CenterOnObjectMessage()
{
    Handler* h = new Handler();
    if ((CenterOnObjectMessage::GetType::s_guard & 1) == 0) {
        CenterOnObjectMessage::GetType::s_guard = CenterOnObjectMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        CenterOnObjectMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&CenterOnObjectMessage::s_classInfo, (unsigned int)h);
}
