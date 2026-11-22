// Candidate for 0x006D2000 SaveLoadProxy::RegisterHandler_SetSaveLoadModeMessage.

#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "SetSaveLoadModeMessage.h"  // verified class header (tools/adopt.py)
#include "Messages/Private/MessageHandler.h"
// The callback catalog supplies overloads, not this receiver's layout.
#define SaveLoadProxy SaveLoadProxyReceiverDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef SaveLoadProxy

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

class SaveLoadProxy {
public:
    SaveLoadProxy(const SaveLoadProxy& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SaveLoadProxy();
    bool HandleMessage_SetSaveLoadModeMessage(const SetSaveLoadModeMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_SetSaveLoadModeMessage();
    char pad0[0x58 - 4];
};

// FUNCTION: 0x006D2000
void SaveLoadProxy::RegisterHandler_SetSaveLoadModeMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SetSaveLoadModeMessage, &SaveLoadProxy::HandleMessage_SetSaveLoadModeMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();

        struct TargetValue { void* fn; int adj; } v;
        bool (SaveLoadProxy::*pm)(const SetSaveLoadModeMessage&) = &SaveLoadProxy::HandleMessage_SetSaveLoadModeMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *(TargetValue*)&h->handlerFn = v;
    } else {
        h = 0;
    }
    if ((SetSaveLoadModeMessage::GetType::s_guard & 1) == 0) {
        SetSaveLoadModeMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetSaveLoadModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&SetSaveLoadModeMessage::s_classInfo, (unsigned int)h);
}
