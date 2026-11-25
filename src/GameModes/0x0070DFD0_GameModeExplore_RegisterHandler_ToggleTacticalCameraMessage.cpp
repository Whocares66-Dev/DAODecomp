#include "MessageRegistry.h"
#include "ToggleTacticalCameraMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ToggleTacticalCameraMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const ToggleTacticalCameraMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_ToggleTacticalCameraMessage);
}

// FUNCTION: 0x0070DFD0
void GameModeExplore::RegisterHandler_ToggleTacticalCameraMessage()
{
    Handler* h = new Handler();
    if ((ToggleTacticalCameraMessage::GetType::s_guard & 1) == 0) {
        ToggleTacticalCameraMessage::GetType::s_guard = ToggleTacticalCameraMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        ToggleTacticalCameraMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ToggleTacticalCameraMessage::s_classInfo, (unsigned int)h);
}
