#include "OpenStoreMessage.h"  // verified class header (tools/adopt.py)
// The registry's legacy Send facade shares a name with the message namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
void* operator_new(unsigned int size);

class Store {
public:
    static void HandleMessage_OpenStoreMessage(void* msg);
    static void* StaticClassInfo();
    void RegisterHandler_OpenStoreMessage();
};

namespace Messages {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler() {}
    virtual ~MemberFunctionMessageHandler() {}
    int unk4;
    void* fn;
    int adj;
};
}

struct MemberPtrPair { void* fn; int adj; };

// FUNCTION: 0x007EBAE0
void Store::RegisterHandler_OpenStoreMessage()
{
    Messages::MemberFunctionMessageHandler* h = (Messages::MemberFunctionMessageHandler*)operator_new(0x10);
    if (h != 0) {
        MemberPtrPair pmf;
        pmf.fn = (void*)&Store::HandleMessage_OpenStoreMessage;
        pmf.adj = 0;
        h->MemberFunctionMessageHandler::MemberFunctionMessageHandler();
        *(MemberPtrPair*)&h->fn = pmf;
    } else {
        h = 0;
    }
    if (!(OpenStoreMessage::GetType::s_guard & 1)) {
        OpenStoreMessage::GetType::s_guard |= 1;
        OpenStoreMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)Store::StaticClassInfo(), (unsigned int*)&OpenStoreMessage::s_classInfo, (unsigned int)h);
}
