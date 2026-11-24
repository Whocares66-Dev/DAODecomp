#include "MessageRegistry.h"
#include "ShowAbilityHeaderMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "CCCreature.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static void* StaticClassInfo();
    bool HandleMessage_ShowAbilityHeaderMessage(const ShowAbilityHeaderMessage& msg);
    void RegisterHandler_ShowAbilityHeaderMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<CCCreature,
    ShowAbilityHeaderMessage, &CCCreature::HandleMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const ShowAbilityHeaderMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_ShowAbilityHeaderMessage;
}

// FUNCTION: 0x006B0E90
void Registration::CCCreature::RegisterHandler_ShowAbilityHeaderMessage()
{
    Handler* h = (Handler*)::operator new(0x10);
    if (h != 0) {
        new (h) Handler();
    } else {
        h = 0;
    }
    if ((ShowAbilityHeaderMessage::GetType::s_guard & 1) == 0) {
        ShowAbilityHeaderMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowAbilityHeaderMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&ShowAbilityHeaderMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}

