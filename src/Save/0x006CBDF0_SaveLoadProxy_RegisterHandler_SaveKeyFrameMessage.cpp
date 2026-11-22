#include "SaveKeyFrameMessage.h"  // verified class header (tools/adopt.py)
// The shared receiver declaration supplies the overloads. Add this file's
// registration declarations at the start of SaveLoadProxy's public section.
#define HandleMessage(signature) HandleMessage(signature); __if_exists(::SaveLoadProxy) { \
    __if_not_exists(::SaveLoadProxy::StaticClassInfo) { \
        static void* StaticClassInfo(); void RegisterHandler_SaveKeyFrameMessage(); \
    } \
}
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef HandleMessage
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
// The legacy registry header also declares a separate static Send facade.
#define Messages RegistryMessages
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
#include <string.h>

inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

// FUNCTION: 0x006CBDF0
void SaveLoadProxy::RegisterHandler_SaveKeyFrameMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SaveKeyFrameMessage, &SaveLoadProxy::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        bool (SaveLoadProxy::*pm)(const SaveKeyFrameMessage&) = &SaveLoadProxy::HandleMessage;
        memcpy(&h->handlerFn, &pm, sizeof(pm));
    } else {
        h = 0;
    }
    if ((SaveKeyFrameMessage::GetType::s_guard & 1) == 0) {
        SaveKeyFrameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SaveKeyFrameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)SaveLoadProxy::StaticClassInfo(), (unsigned int*)&SaveKeyFrameMessage::s_classInfo, (unsigned int)h);
}
