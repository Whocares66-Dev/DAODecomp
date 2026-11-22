#include <new>
// The legacy registry also declares a class named Messages.
namespace RegistryDeclarations {
#include "MessageRegistry.h"
}
// Keep the header's receiver overload set as a base: this translation unit
// also needs the executable's specialization-specific registration names.
#define Store StoreMessageReceiver
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef Store
#include "CloseStoreMessage.h"

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

class Store : public StoreMessageReceiver {
public:
    static int* StaticClassInfo();
    bool HandleMessage_CloseStoreMessage(const CloseStoreMessage&);
    void RegisterHandler_CloseStoreMessage();
};
typedef Messages::Private::MemberFunctionMessageHandler<Store, CloseStoreMessage,
    &Store::HandleMessage_CloseStoreMessage> CloseStoreHandler;
struct MemberPtr { void* fn; int adj; };

// FUNCTION: 0x007ED270
void Store::RegisterHandler_CloseStoreMessage()
{
    CloseStoreHandler* h = (CloseStoreHandler*)operator_new(0x10);
    if (h) {
        union {
            bool (Store::*method)(const CloseStoreMessage&);
            MemberPtr words;
        } mp;
        mp.method = &Store::HandleMessage_CloseStoreMessage;
        h->CloseStoreHandler::MemberFunctionMessageHandler();
        *(MemberPtr*)&h->handlerFn = mp.words;
    } else {
        h = 0;
    }
    if ((CloseStoreMessage::GetType::s_guard & 1) == 0) {
        CloseStoreMessage::GetType::s_guard |= 1;
        CloseStoreMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    RegistryDeclarations::MessageRegistry* reg = (RegistryDeclarations::MessageRegistry*)this;
    reg->Register((unsigned int*)Store::StaticClassInfo(), (unsigned int*)&CloseStoreMessage::s_classInfo, (unsigned int)h);
}
