#include "RefreshHeroesForImportMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
// Preserve the proxy layout while using the shared callback declarations.
#include "SaveLoadProxy.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
extern int DAT_00c1d264;

// FUNCTION: 0x006D14B0
void SaveLoadProxy::RegisterHandler_RefreshHeroesForImportMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, RefreshHeroesForImportMessage, &SaveLoadProxy::HandleMessage_RefreshHeroesForImportMessage> Handler;
    Handler* h = (Handler*)::operator new(0x10);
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

