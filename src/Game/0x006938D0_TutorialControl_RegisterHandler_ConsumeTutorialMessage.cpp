// The registry header uses Messages as the name of its legacy sender class.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "ConsumeTutorialMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Registration {
class TutorialControl : public ::TutorialControl {
public:
    bool HandleMessage_ConsumeTutorialMessage(const ConsumeTutorialMessage& message);
    void RegisterHandler_ConsumeTutorialMessage();
    static Messages::ClassInfo* StaticClassInfo();
};
}

extern unsigned int DAT_00C35034;
extern unsigned int DAT_00C1D264;

typedef Messages::Private::MemberFunctionMessageHandler<TutorialControl, ConsumeTutorialMessage,
    &TutorialControl::HandleMessage> TutorialHandler;

template<> inline TutorialHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::TutorialControl::*Callback)(const ConsumeTutorialMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::TutorialControl::HandleMessage_ConsumeTutorialMessage;
}

// FUNCTION: 0x006938D0
void Registration::TutorialControl::RegisterHandler_ConsumeTutorialMessage()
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
