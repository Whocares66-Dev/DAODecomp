#include "TutorialControl.h"
#include "MessageRegistry.h"
#include "ConsumeTutorialMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

extern unsigned int DAT_00C35034;
extern unsigned int DAT_00C1D264;

typedef Messages::Private::MemberFunctionMessageHandler<TutorialControl, ConsumeTutorialMessage,
    &TutorialControl::HandleMessage> TutorialHandler;

template<> inline TutorialHandler::MemberFunctionMessageHandler()
{
    typedef bool (TutorialControl::*Callback)(const ConsumeTutorialMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &TutorialControl::HandleMessage_ConsumeTutorialMessage;
}

// FUNCTION: 0x006938D0
void TutorialControl::RegisterHandler_ConsumeTutorialMessage()
{
    TutorialHandler* handler = new TutorialHandler();
    if ((DAT_00C35034 & 1) == 0) {
        DAT_00C35034 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ConsumeTutorialMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&ConsumeTutorialMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
}
