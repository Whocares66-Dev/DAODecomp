#include <string.h>
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "SaveGameMessage.h"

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
        bool HandleMessage_SaveGameMessage(const ::SaveGameMessage&); \
        static void* StaticClassInfo(); \
        void RegisterHandler_SaveGameMessage(); } }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage
#undef SaveLoadProxy

inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

// FUNCTION: 0x006D2080
void SaveLoadProxy::RegisterHandler_SaveGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<
        SaveLoadProxy, SaveGameMessage, &SaveLoadProxy::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(sizeof(Handler));
    if (h) {
        h->Handler::MemberFunctionMessageHandler();
        bool (SaveLoadProxy::*callback)(const SaveGameMessage&) = &SaveLoadProxy::HandleMessage_SaveGameMessage;
        memcpy(&h->handlerFn, &callback, sizeof(callback));
    } else {
        h = 0;
    }
    if ((SaveGameMessage::GetType::s_guard & 1) == 0) {
        SaveGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SaveGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SaveGameMessage::s_classInfo, (unsigned int)h);
}
