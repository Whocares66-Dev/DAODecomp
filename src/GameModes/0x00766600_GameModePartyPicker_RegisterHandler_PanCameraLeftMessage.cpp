#include "MessageRegistry.h"
#include "PanCameraLeftMessage.h"
#include "Messages/Message.h"
#include "GameModePartyPicker.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, PanCameraLeftMessage, &GameModePartyPicker::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModePartyPicker::*Callback)(const PanCameraLeftMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_PanCameraLeftMessage);
}

// FUNCTION: 0x00766600
void GameModePartyPicker::RegisterHandler_PanCameraLeftMessage()
{
    Handler* h = new Handler();
    if ((PanCameraLeftMessage::GetType::s_guard & 1) == 0) {
        PanCameraLeftMessage::GetType::s_guard = PanCameraLeftMessage::GetType::s_guard | 1;
        PanCameraLeftMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&PanCameraLeftMessage::s_classInfo, (unsigned int)h);
}
