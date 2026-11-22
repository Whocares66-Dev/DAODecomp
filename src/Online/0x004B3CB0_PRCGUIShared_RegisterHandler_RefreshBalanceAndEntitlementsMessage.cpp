// Candidate for 0x004B3CB0 PRCGUIShared::RegisterHandler_RefreshBalanceAndEntitlementsMessage.

#include "RefreshBalanceAndEntitlementsMessage.h"  // verified class header (tools/adopt.py)

// The legacy registry header also declares an unrelated Messages facade.
#define Messages RegistryMessagesFacade
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages

// Supplement the shared receiver declarations with this registration entry point.
#define HandleMessage(arg) HandleMessage(arg); __if_exists(PRCGUIShared) { __if_not_exists(PRCGUIShared::StaticClassInfo) { static void* StaticClassInfo(); void RegisterHandler_RefreshBalanceAndEntitlementsMessage(); bool HandleMessage_RefreshBalanceAndEntitlementsMessage(const ::RefreshBalanceAndEntitlementsMessage&); } }
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef HandleMessage

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared,
    RefreshBalanceAndEntitlementsMessage, &PRCGUIShared::HandleMessage> RefreshBalanceHandler;

struct HandlerTail {
    void* fn;
    int z;
};

__forceinline RefreshBalanceHandler* ConstructHandler(void* mem)
{
    RefreshBalanceHandler* p = (RefreshBalanceHandler*)mem;
    p->RefreshBalanceHandler::MemberFunctionMessageHandler();
    return p;
}

// FUNCTION: 0x004B3CB0
void PRCGUIShared::RegisterHandler_RefreshBalanceAndEntitlementsMessage()
{
    MessageRegistry* reg = (MessageRegistry*)this;
    void* mem = operator_new(0x10);
    RefreshBalanceHandler* h;
    if (mem != 0) {
        union {
            bool (PRCGUIShared::*method)(const RefreshBalanceAndEntitlementsMessage&);
            HandlerTail tail;
        } t;
        t.method = &PRCGUIShared::HandleMessage_RefreshBalanceAndEntitlementsMessage;
        h = ConstructHandler(mem);
        *(HandlerTail*)&h->handlerFn = t.tail;
    } else {
        h = 0;
    }
    if ((RefreshBalanceAndEntitlementsMessage::GetType::s_guard & 1) == 0) {
        RefreshBalanceAndEntitlementsMessage::GetType::s_guard = RefreshBalanceAndEntitlementsMessage::GetType::s_guard | 1;
        RefreshBalanceAndEntitlementsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    reg->Register((unsigned int*)PRCGUIShared::StaticClassInfo(), (unsigned int*)&RefreshBalanceAndEntitlementsMessage::s_classInfo, (unsigned int)h);
}
