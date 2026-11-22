// Isolate the legacy registry's class named Messages from the message namespace.
namespace RegistryDeclarations {
#include "MessageRegistry.h"
}
#include "BuyItemMessage.h"
#include "Messages/Private/MessageHandler.h"

void* operator_new(unsigned int size);

class StoreBaseA {
public:
    virtual ~StoreBaseA();
    int padA[3];
};
class StoreBaseB {
public:
    virtual ~StoreBaseB();
    int padB[3];
};
class Store : public StoreBaseA, public StoreBaseB {
public:
    void RegisterHandler_BuyItemMessage();
    static int* StaticClassInfo();
    bool HandleMessage_BuyItemMessage(const BuyItemMessage& message);
    bool HandleMessage(const BuyItemMessage& message);
};

// The template header's abbreviated receiver is not the full Store layout above.
#define Store StoreReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef Store
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<Store, BuyItemMessage, &Store::HandleMessage> BuyHandler;

// FUNCTION: 0x007ED770
void Store::RegisterHandler_BuyItemMessage()
{
    Messages::Private::MessageHandler* h = (Messages::Private::MessageHandler*)operator_new(0x10);
    if (h != 0) {
        ((BuyHandler*)h)->BuyHandler::MemberFunctionMessageHandler();
        // The executable stores the two-word Store member pointer at handlerFn,
        // spanning the generic target pointer and its adjustment word.
        *(bool (Store::**)(const BuyItemMessage&))&h->handlerFn = &Store::HandleMessage_BuyItemMessage;
    } else {
        h = 0;
    }
    if ((BuyItemMessage::GetType::s_guard & 1) == 0) {
        BuyItemMessage::GetType::s_guard |= 1;
        BuyItemMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((RegistryDeclarations::MessageRegistry*)this)->Register((unsigned int*)Store::StaticClassInfo(), (unsigned int*)&BuyItemMessage::s_classInfo, (unsigned int)h);
}
