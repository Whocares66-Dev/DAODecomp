#include "MessageRegistry.h"
#include "SkipCutsceneMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "GameModeCutscene.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeCutscene, SkipCutsceneMessage, &GameModeCutscene::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeCutscene::*Callback)(const SkipCutsceneMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeCutscene::HandleMessage_SkipCutsceneMessage);
}

// FUNCTION: 0x00692720
void GameModeCutscene::RegisterHandler_SkipCutsceneMessage()
{
    Handler* h = new Handler();
    if ((SkipCutsceneMessage::GetType::s_guard & 1) == 0) {
        SkipCutsceneMessage::GetType::s_guard = SkipCutsceneMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
        SkipCutsceneMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SkipCutsceneMessage::s_classInfo, (unsigned int)h);
}
