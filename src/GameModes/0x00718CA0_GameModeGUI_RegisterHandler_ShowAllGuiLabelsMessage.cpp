#include "MessageRegistry.h"
#include "ShowAllGuiLabelsMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeGUI.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, ShowAllGuiLabelsMessage, &GameModeGUI::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeGUI::*Callback)(const ShowAllGuiLabelsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeGUI::HandleMessage_ShowAllGuiLabelsMessage);
}

// FUNCTION: 0x00718CA0
void GameModeGUI::RegisterHandler_ShowAllGuiLabelsMessage()
{
    Handler* h = new Handler();
    if ((ShowAllGuiLabelsMessage::GetType::s_guard & 1) == 0) {
        ShowAllGuiLabelsMessage::GetType::s_guard = ShowAllGuiLabelsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        ShowAllGuiLabelsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&ShowAllGuiLabelsMessage::s_classInfo, (unsigned int)h);
}
