#include "DeleteSaveGameMessage.h"
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"
// Add this translation unit's declarations to the header's receiver catalog.
#pragma push_macro("HandleMessage")
#define HandleMessage(args) HandleMessage(args); \
    SaveLoadProxy(const SaveLoadProxy& other); \
    virtual void* GetClassInfo(); \
    virtual void* Clone(); \
    virtual void RegisterClass(); \
    virtual void RegisterMessageHandlers(); \
    virtual ~SaveLoadProxy(); \
    bool HandleMessage_DeleteSaveGameMessage(const DeleteSaveGameMessage& msg); \
    static void* StaticClassInfo(); \
    void RegisterHandler_DeleteSaveGameMessage(); \
    char pad0[0x58 - 4]; \
    __pragma(pop_macro("HandleMessage"))
#pragma push_macro("HandleMessage")
#undef HandleMessage
#pragma push_macro("SaveLoadProxy")
#define SaveLoadProxy SaveLoadProxy; __pragma(pop_macro("SaveLoadProxy")) __pragma(pop_macro("HandleMessage")) class SaveLoadProxy
#include "Messages/Private/MemberFunctionMessageHandler.h"

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

// FUNCTION: 0x006D1B40
void SaveLoadProxy::RegisterHandler_DeleteSaveGameMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteSaveGameMessage, &SaveLoadProxy::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        typedef bool (SaveLoadProxy::*Method)(const DeleteSaveGameMessage&);
        Method pm = &SaveLoadProxy::HandleMessage_DeleteSaveGameMessage;
        *reinterpret_cast<Method*>(&h->handlerFn) = pm;

    } else {
        h = 0;
    }
    if ((DeleteSaveGameMessage::GetType::s_guard & 1) == 0) {
        DeleteSaveGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeleteSaveGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&DeleteSaveGameMessage::s_classInfo, (unsigned int)h);
}


