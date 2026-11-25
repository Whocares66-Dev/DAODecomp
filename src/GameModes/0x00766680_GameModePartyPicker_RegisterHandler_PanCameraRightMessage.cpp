#include "MessageRegistry.h"
#include "PanCameraRightMessage.h"
#include "Messages/Message.h"
#include "GameModePartyPicker.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, PanCameraRightMessage, &GameModePartyPicker::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModePartyPicker::*Callback)(const PanCameraRightMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_PanCameraRightMessage);
}

// FUNCTION: 0x00766680
void GameModePartyPicker::RegisterHandler_PanCameraRightMessage()
{
    Handler* h = new Handler();
    if ((PanCameraRightMessage::GetType::s_guard & 1) == 0) {
        PanCameraRightMessage::GetType::s_guard = PanCameraRightMessage::GetType::s_guard | 1;
        PanCameraRightMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&PanCameraRightMessage::s_classInfo, (unsigned int)h);
}
