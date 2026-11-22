#include "HideAlertMessage.h"
// The specialization header exposes only the receiver overloads. Keep that
// view as a base of the registration-side declaration below.
#define CCParty CCPartyHandlers
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef CCParty
namespace RegistryDeclarations {
#include "MessageRegistry.h"
}

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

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
class CCParty : public PartyBaseA, public PartyBaseB, public CCPartyHandlers {
public:
    static int* StaticClassInfo();
    void RegisterHandler_HideAlertMessage();
    bool HandleMessage(const HideAlertMessage& message);
    bool HandleMessage_HideAlertMessage(void* message);
};

inline Messages::Private::MessageHandler::MessageHandler() {}

struct HandlerBinding {
    void* vtable;
    bool (CCParty::*fn)(void*);
    int unk0C;
};

typedef Messages::Private::MemberFunctionMessageHandler<CCParty, HideAlertMessage,
    &CCParty::HandleMessage> HideAlertHandler;

// FUNCTION: 0x006309A0
void CCParty::RegisterHandler_HideAlertMessage()
{
    HideAlertHandler* h = (HideAlertHandler*)operator_new(0x10);
    if (h != 0) {
        h->HideAlertHandler::MemberFunctionMessageHandler();
        ((HandlerBinding*)h)->fn = &CCParty::HandleMessage_HideAlertMessage;
    } else {
        h = 0;
    }
    if ((HideAlertMessage::GetType::s_guard & 1) == 0) {
        HideAlertMessage::GetType::s_guard |= 1;
        HideAlertMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((RegistryDeclarations::MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&HideAlertMessage::s_classInfo, (unsigned int)h);
}
