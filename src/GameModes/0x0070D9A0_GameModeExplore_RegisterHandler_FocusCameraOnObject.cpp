#include "MessageRegistry.h"
#include "FocusCameraOnObject.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeExplore.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, FocusCameraOnObject, &GameModeExplore::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeExplore::*Callback)(const FocusCameraOnObject&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeExplore::HandleMessage_FocusCameraOnObject);
}

// FUNCTION: 0x0070D9A0
void GameModeExplore::RegisterHandler_FocusCameraOnObject()
{
    Handler* h = new Handler();
    if ((FocusCameraOnObject::GetType::s_guard & 1) == 0) {
        FocusCameraOnObject::GetType::s_guard = FocusCameraOnObject::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        FocusCameraOnObject::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&FocusCameraOnObject::s_classInfo, (unsigned int)h);
}
