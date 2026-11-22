#include "SelectHeroMessage.h"  // verified class header (tools/adopt.py)
// Isolate the registry's legacy sender class from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// The template header supplies receiver overloads; retain this receiver's layout.
#define SaveLoadProxy SaveLoadProxyReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef SaveLoadProxy

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

class SaveLoadProxy {
public:
    SaveLoadProxy(const SaveLoadProxy& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SaveLoadProxy();
    bool HandleMessage_SelectHeroMessage(const SelectHeroMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_SelectHeroMessage();
    char pad0[0x58 - 4];
};

// FUNCTION: 0x006D1BC0
void SaveLoadProxy::RegisterHandler_SelectHeroMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SelectHeroMessage, &SaveLoadProxy::HandleMessage_SelectHeroMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct MemberPointer { void* fn; int adj; } v;
        bool (SaveLoadProxy::*pm)(const SelectHeroMessage&) = &SaveLoadProxy::HandleMessage_SelectHeroMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *reinterpret_cast<MemberPointer*>(&h->handlerFn) = v;
    } else {
        h = 0;
    }
    if ((SelectHeroMessage::GetType::s_guard & 1) == 0) {
        SelectHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&SelectHeroMessage::s_classInfo, (unsigned int)h);
}
