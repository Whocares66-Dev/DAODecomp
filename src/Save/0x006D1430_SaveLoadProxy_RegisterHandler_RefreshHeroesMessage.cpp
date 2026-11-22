#include "RefreshHeroesMessage.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// The callback catalog supplies only the receiver overloads.
#define SaveLoadProxy SaveLoadProxyCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef SaveLoadProxy

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

class SaveLoadProxy : public SaveLoadProxyCallbacks {
public:
    SaveLoadProxy(const SaveLoadProxy& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SaveLoadProxy();
    static void* StaticClassInfo();
    void RegisterHandler_RefreshHeroesMessage();
    char pad0[0x58 - 4];
};

// FUNCTION: 0x006D1430
void SaveLoadProxy::RegisterHandler_RefreshHeroesMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxyCallbacks, RefreshHeroesMessage, &SaveLoadProxyCallbacks::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        typedef bool (SaveLoadProxyCallbacks::*Method)(const RefreshHeroesMessage&);
        Method pm = &SaveLoadProxyCallbacks::HandleMessage;
        *reinterpret_cast<Method*>(&h->handlerFn) = pm;

    } else {
        h = 0;
    }
    if ((RefreshHeroesMessage::GetType::s_guard & 1) == 0) {
        RefreshHeroesMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshHeroesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&RefreshHeroesMessage::s_classInfo, (unsigned int)h);
}
