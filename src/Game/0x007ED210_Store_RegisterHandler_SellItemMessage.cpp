// Candidate for 0x007ED210 Store::RegisterHandler_SellItemMessage.
#include "SellItemMessage.h"
// Isolate the old Send facade from the Messages namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MemberFunctionMessageHandler.h"

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }
inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Registration {
class Store : public ::Store {
public:
    static int* StaticClassInfo();
    void RegisterHandler_SellItemMessage();
    bool HandleMessage_SellItemMessage(const SellItemMessage* message);
};
}
typedef bool (Registration::Store::*SellItemCallback)(const SellItemMessage*);
typedef Messages::Private::MemberFunctionMessageHandler<Store, SellItemMessage, &Store::HandleMessage> Handler;

static __forceinline Handler* MakeHandler(void* mem, SellItemCallback callback) {
    Handler* h = new (mem) Handler;
    *reinterpret_cast<SellItemCallback*>(&h->handlerFn) = callback;
    return h;
}

namespace Registration {

// FUNCTION: 0x007ED210
void Store::RegisterHandler_SellItemMessage()
{
    Handler* h;
    void* mem = operator_new(sizeof(Handler));
    if (mem != 0) {
        h = MakeHandler(mem, &Store::HandleMessage_SellItemMessage);
    } else {
        h = 0;
    }
    if ((SellItemMessage::GetType::s_guard & 1) == 0) {
        SellItemMessage::GetType::s_guard |= 1;
        SellItemMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&SellItemMessage::s_classInfo, (unsigned int)h);
}
}
