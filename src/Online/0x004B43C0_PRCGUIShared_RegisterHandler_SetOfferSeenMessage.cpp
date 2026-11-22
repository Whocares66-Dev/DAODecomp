#include "SetOfferSeenMessage.h"  // verified class header (tools/adopt.py)
// The registry's legacy sender declaration conflicts with the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// The catalog contains a minimal receiver interface, rather than its full layout.
#define PRCGUIShared PRCGUISharedHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef PRCGUIShared

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

class Base1 {
public:
    virtual void A();
    int unk4;
};
class Base2 {
public:
    virtual void B();
    int unk4;
};

class PRCGUIShared : public Base1, public Base2 {
public:
    void RegisterHandler_SetOfferSeenMessage();
    bool HandleMessage_SetOfferSeenMessage(const SetOfferSeenMessage& message);
    static void* StaticClassInfo();
};

// FUNCTION: 0x004B43C0
void PRCGUIShared::RegisterHandler_SetOfferSeenMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, SetOfferSeenMessage,
        &PRCGUIShared::HandleMessage_SetOfferSeenMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        *(bool (PRCGUIShared::**)(const SetOfferSeenMessage&))(&h->handlerFn) = &PRCGUIShared::HandleMessage_SetOfferSeenMessage;
    } else {
        h = 0;
    }
    if ((SetOfferSeenMessage::GetType::s_guard & 1) == 0) {
        SetOfferSeenMessage::GetType::s_guard = SetOfferSeenMessage::GetType::s_guard | 1;
        SetOfferSeenMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SetOfferSeenMessage::s_classInfo, (unsigned int)h);
}

