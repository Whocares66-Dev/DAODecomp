// Candidate for 0x006CBD70 SaveLoadProxy::RegisterHandler_LoadExternalSaveMessage.

#include "LoadExternalSaveMessage.h"  // verified class header (tools/adopt.py)
// Isolate the legacy send facade from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
// Retain this receiver's layout and registration declarations.
#define SaveLoadProxy SaveLoadProxyReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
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
    bool HandleMessage_LoadExternalSaveMessage(const LoadExternalSaveMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_LoadExternalSaveMessage();
    char pad0[0x58 - 4];
};

// FUNCTION: 0x006CBD70
void SaveLoadProxy::RegisterHandler_LoadExternalSaveMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, LoadExternalSaveMessage, &SaveLoadProxy::HandleMessage_LoadExternalSaveMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct MemberPointer { void* fn; int adj; } v;
        bool (SaveLoadProxy::*pm)(const LoadExternalSaveMessage&) = &SaveLoadProxy::HandleMessage_LoadExternalSaveMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *reinterpret_cast<MemberPointer*>(&h->handlerFn) = v;
    } else {
        h = 0;
    }
    if ((LoadExternalSaveMessage::GetType::s_guard & 1) == 0) {
        LoadExternalSaveMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadExternalSaveMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&LoadExternalSaveMessage::s_classInfo, (unsigned int)h);
}
