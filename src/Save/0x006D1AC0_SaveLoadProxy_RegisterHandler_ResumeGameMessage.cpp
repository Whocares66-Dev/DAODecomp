// Candidate for 0x006D1AC0 SaveLoadProxy::RegisterHandler_ResumeGameMessage.

#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
// Declare the executable's nested initialization guard without adding object fields.
#define s_classInfo s_classInfo; struct GetType
#include "ResumeGameMessage.h"
#undef s_classInfo
struct Messages::GameMessage::GetType { static unsigned int s_guard; };
#include "Messages/Private/MessageHandler.h"
#define SaveLoadProxy SaveLoadProxyReceiver
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef SaveLoadProxy

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);


class SaveLoadProxy : public SaveLoadProxyReceiver {
public:
    SaveLoadProxy(const SaveLoadProxy& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SaveLoadProxy();
    bool HandleMessage_ResumeGameMessage(const ResumeGameMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_ResumeGameMessage();
    char pad0[0x58 - 4];
};


// FUNCTION: 0x006D1AC0
void SaveLoadProxy::RegisterHandler_ResumeGameMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, ResumeGameMessage, &SaveLoadProxy::HandleMessage_ResumeGameMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct Target { void* fn; int adj; } v;
        bool (SaveLoadProxy::*pm)(const ResumeGameMessage&) = &SaveLoadProxy::HandleMessage_ResumeGameMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *reinterpret_cast<Target*>(&h->handlerFn) = v;
    } else {
        h = 0;
    }
    if ((ResumeGameMessage::GetType::s_guard & 1) == 0) {
        ResumeGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ResumeGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&ResumeGameMessage::s_classInfo, (unsigned int)h);
}
