#include <string.h>
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "LoadGameMessage.h"
#include "Messages/Private/MessageHandler.h"

// Isolate the registry header's legacy container and dispatch names.
#define std RegistryContainers
#define Messages RegistryDispatch
#include "MessageRegistry.h"
#undef Messages
#undef std

// Complete the receiver declaration with its bases and registration members.
#define SaveLoadProxy SaveLoadProxy : public Messages::MessageReceiver, public Messages::Observer
#define HandleMessage(arg) HandleMessage(arg); \
    __if_exists(OnNotifierDestroyed) { __if_not_exists(StaticClassInfo) { \
        bool HandleMessage_LoadGameMessage(const ::LoadGameMessage&); \
        static void* StaticClassInfo(); \
        void RegisterHandler_LoadGameMessage(); } }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage
#undef SaveLoadProxy

inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

// FUNCTION: 0x006D2100
void SaveLoadProxy::RegisterHandler_LoadGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<
        SaveLoadProxy, LoadGameMessage, &SaveLoadProxy::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(sizeof(Handler));
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        bool (SaveLoadProxy::*callback)(const LoadGameMessage&) = &SaveLoadProxy::HandleMessage_LoadGameMessage;
        memcpy(&h->handlerFn, &callback, sizeof(callback));
    } else {
        h = 0;
    }
    if ((LoadGameMessage::GetType::s_guard & 1) == 0) {
        LoadGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&LoadGameMessage::s_classInfo, (unsigned int)h);
}

