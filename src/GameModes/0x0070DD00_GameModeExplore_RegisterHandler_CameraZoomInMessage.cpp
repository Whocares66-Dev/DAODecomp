#include "MessageRegistry.h"
#include "CameraZoomInMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, CameraZoomInMessage, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const CameraZoomInMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_CameraZoomInMessage);
}

// FUNCTION: 0x0070DD00
void GameModeExplore::RegisterHandler_CameraZoomInMessage()
{
    Handler* h = new Handler();
    if ((CameraZoomInMessage::GetType::s_guard & 1) == 0) {
        CameraZoomInMessage::GetType::s_guard = CameraZoomInMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        CameraZoomInMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&CameraZoomInMessage::s_classInfo, (unsigned int)h);
}
