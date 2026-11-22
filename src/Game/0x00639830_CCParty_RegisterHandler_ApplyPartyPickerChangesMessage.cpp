#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "ApplyPartyPickerChangesMessage.h"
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
    void RegisterHandler_ApplyPartyPickerChangesMessage();
    static int* StaticClassInfo();
    bool HandleMessage_ApplyPartyPickerChangesMessage(const ApplyPartyPickerChangesMessage& message);
};
typedef Messages::Private::MemberFunctionMessageHandler<CCParty, ApplyPartyPickerChangesMessage,
    &CCParty::HandleMessage_ApplyPartyPickerChangesMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (CCParty::*Fn)(const ApplyPartyPickerChangesMessage&);
    Fn fn = &CCParty::HandleMessage_ApplyPartyPickerChangesMessage;
    *(Fn*)&handlerFn = fn;
}

// FUNCTION: 0x00639830
void CCParty::RegisterHandler_ApplyPartyPickerChangesMessage()
{
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
    } else {
        h = 0;
    }
    if ((ApplyPartyPickerChangesMessage::GetType::s_guard & 1) == 0) {
        ApplyPartyPickerChangesMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ApplyPartyPickerChangesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)CCParty::StaticClassInfo(),
        (unsigned int*)&ApplyPartyPickerChangesMessage::s_classInfo, (unsigned int)h);
}

