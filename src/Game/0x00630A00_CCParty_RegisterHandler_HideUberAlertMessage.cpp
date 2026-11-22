#include "HideUberAlertMessage.h"
// The registry header also declares a legacy sender class named Messages.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

namespace Registration {
class CCParty : public ::CCParty {
public:
    static int* StaticClassInfo();
    void RegisterHandler_HideUberAlertMessage();
};
}

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    CCParty, HideUberAlertMessage, &CCParty::HandleMessage> HideUberAlertHandler;

template<> inline HideUberAlertHandler::MemberFunctionMessageHandler()
{
    typedef bool (CCParty::*Callback)(const HideUberAlertMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &CCParty::HandleMessage;
}

// FUNCTION: 0x00630A00
void Registration::CCParty::RegisterHandler_HideUberAlertMessage()
{
    HideUberAlertHandler* h;
    void* mem = operator_new(sizeof(HideUberAlertHandler));
    if (mem != 0) {
        h = new (mem) HideUberAlertHandler();
    } else {
        h = 0;
    }
    if (!(HideUberAlertMessage::GetType::s_guard & 1)) {
        HideUberAlertMessage::GetType::s_guard |= 1;
        HideUberAlertMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&HideUberAlertMessage::s_classInfo, (unsigned int)h);
}
