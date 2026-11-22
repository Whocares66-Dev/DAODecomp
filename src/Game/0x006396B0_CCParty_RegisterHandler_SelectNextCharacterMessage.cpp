#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "SelectNextCharacterMessage.h"
// The callback catalog does not describe CCParty's multiple-inheritance layout.
#define CCParty CCPartyCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCParty

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}
extern unsigned int DAT_00C33200;
extern unsigned int DAT_00C1D264;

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
    void RegisterHandler_SelectNextCharacterMessage();
    static int* StaticClassInfo();
    bool HandleMessage_SelectNextCharacterMessage(const SelectNextCharacterMessage& message);
};
typedef Messages::Private::MemberFunctionMessageHandler<CCParty, SelectNextCharacterMessage,
    &CCParty::HandleMessage_SelectNextCharacterMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (CCParty::*Fn)(const SelectNextCharacterMessage&);
    Fn fn = &CCParty::HandleMessage_SelectNextCharacterMessage;
    *(Fn*)&handlerFn = fn;
}

// FUNCTION: 0x006396B0
void CCParty::RegisterHandler_SelectNextCharacterMessage()
{
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
    } else {
        h = 0;
    }
    if ((DAT_00C33200 & 1) == 0) {
        DAT_00C33200 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)CCParty::StaticClassInfo(),
        (unsigned int*)&SelectNextCharacterMessage::s_classInfo, (unsigned int)h);
}

