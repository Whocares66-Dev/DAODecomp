#include "RefreshHeroesForImportMessage.h"
// The registry sender facade predates the message namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// Preserve the proxy layout while using the shared callback declarations.
#define SaveLoadProxy SaveLoadProxyCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef SaveLoadProxy

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}
extern int DAT_00c1d264;

class SaveLoadProxy : public SaveLoadProxyCallbacks {
public:
    SaveLoadProxy(const SaveLoadProxy& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SaveLoadProxy();
    bool HandleMessage_RefreshHeroesForImportMessage(const RefreshHeroesForImportMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_RefreshHeroesForImportMessage();
    char pad0[0x58 - 4];
};

// FUNCTION: 0x006D14B0
void SaveLoadProxy::RegisterHandler_RefreshHeroesForImportMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, RefreshHeroesForImportMessage, &SaveLoadProxy::HandleMessage_RefreshHeroesForImportMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        typedef bool (SaveLoadProxy::*Method)(const RefreshHeroesForImportMessage&);
        Method pm = &SaveLoadProxy::HandleMessage_RefreshHeroesForImportMessage;
        *reinterpret_cast<Method*>(&h->handlerFn) = pm;
    } else {
        h = 0;
    }
    if ((RefreshHeroesForImportMessage::GetType::s_guard & 1) == 0) {
        RefreshHeroesForImportMessage::GetType::s_guard |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshHeroesForImportMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&RefreshHeroesForImportMessage::s_classInfo, (unsigned int)h);
}

