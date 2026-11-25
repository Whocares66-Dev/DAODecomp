#include "MessageRegistry.h"
#include "SetQuickslotMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, SetQuickslotMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const SetQuickslotMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_SetQuickslotMessage);
}

// FUNCTION: 0x0070E4E0
void GameModeExplore::RegisterHandler_SetQuickslotMessage()
{
    Handler* h = new Handler();
    if ((SetQuickslotMessage::GetType::s_guard & 1) == 0) {
        SetQuickslotMessage::GetType::s_guard = SetQuickslotMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SetQuickslotMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SetQuickslotMessage::s_classInfo, (unsigned int)h);
}
