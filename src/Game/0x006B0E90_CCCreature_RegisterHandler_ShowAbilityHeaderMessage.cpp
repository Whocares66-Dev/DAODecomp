#include "ItemPossessor.h"  // verified class header (tools/adopt.py)
#include "ShowAbilityHeaderMessage.h"
#define CCCreature CCCreatureCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCCreature
// The registry header independently declares the Messages::Send facade.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

void* operator_new(unsigned int size);

class CCObject {
public:
    int pad0;
};

class CCCreature : public CCObject, public ItemPossessor {
public:
    static Messages::ClassInfo s_classInfo;
    static void* StaticClassInfo();
    bool HandleMessage_ShowAbilityHeaderMessage(const ShowAbilityHeaderMessage& msg);
    void RegisterHandler_ShowAbilityHeaderMessage();
};

typedef Messages::Private::MemberFunctionMessageHandler<CCCreatureCallbacks,
    ShowAbilityHeaderMessage, &CCCreatureCallbacks::HandleMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (CCCreature::*Callback)(const ShowAbilityHeaderMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &CCCreature::HandleMessage_ShowAbilityHeaderMessage;
}
}}

// FUNCTION: 0x006B0E90
void CCCreature::RegisterHandler_ShowAbilityHeaderMessage()
{
    Handler* h = (Handler*)operator_new(0x10);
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

