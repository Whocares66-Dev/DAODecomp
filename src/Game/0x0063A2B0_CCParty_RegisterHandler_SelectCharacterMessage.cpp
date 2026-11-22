#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "SelectCharacterMessage.h"
// The callback catalog does not describe CCParty's multiple-inheritance layout.
#define CCParty CCPartyCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCParty

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

class PartyBaseA {
public:
    virtual ~PartyBaseA();
    int padA[3];
};
class PartyBaseB {
public:
    virtual ~PartyBaseB();
    int padB[3];
};
class CCParty : public PartyBaseA, public PartyBaseB {
public:
    void RegisterHandler_SelectCharacterMessage();
    static int* StaticClassInfo();
    bool HandleMessage_SelectCharacterMessage(const SelectCharacterMessage& message);
};
typedef Messages::Private::MemberFunctionMessageHandler<CCParty, SelectCharacterMessage,
    &CCParty::HandleMessage_SelectCharacterMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (CCParty::*Fn)(const SelectCharacterMessage&);
    Fn fn = &CCParty::HandleMessage_SelectCharacterMessage;
    *(Fn*)&handlerFn = fn;
}

// FUNCTION: 0x0063A2B0
void CCParty::RegisterHandler_SelectCharacterMessage()
{
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
    } else {
        h = 0;
    }
    if ((SelectCharacterMessage::GetType::s_guard & 1) == 0) {
        SelectCharacterMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)CCParty::StaticClassInfo(),
        (unsigned int*)&SelectCharacterMessage::s_classInfo, (unsigned int)h);
}

