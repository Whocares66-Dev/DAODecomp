#include "MessageRegistry.h"
#include "SubmitPartyChangesMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModePartyPicker.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModePartyPicker, SubmitPartyChangesMessage, &GameModePartyPicker::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModePartyPicker::*Callback)(const SubmitPartyChangesMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModePartyPicker::HandleMessage_SubmitPartyChangesMessage);
}

// FUNCTION: 0x00767AD0
void GameModePartyPicker::RegisterHandler_SubmitPartyChangesMessage()
{
    Handler* h = new Handler();
    if ((SubmitPartyChangesMessage::GetType::s_guard & 1) == 0) {
        SubmitPartyChangesMessage::GetType::s_guard = SubmitPartyChangesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SubmitPartyChangesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SubmitPartyChangesMessage::s_classInfo, (unsigned int)h);
}
