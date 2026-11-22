#include "Messages/MessageReceiver.h"
#include "LoadSeededCharactersMessage.h"
// The registry's legacy sender is distinct from the Messages namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
// Keep the catalog's minimal receiver distinct from the consolidated class.
#define GUIPaperdoll GUIPaperdollHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUIPaperdoll
#define DAOH_STATIC_s_classInfo Messages::ClassInfo
#include <GUI/GUIPaperdoll.h>

inline Messages::Private::MessageHandler::MessageHandler() {}

void* operator_new(unsigned int size);

struct MemFnPtr {
    void* f;
    int adj;
};

typedef Messages::Private::MemberFunctionMessageHandler<
    GUI::GUIPaperdollHandlerInterface, LoadSeededCharactersMessage,
    &GUI::GUIPaperdollHandlerInterface::HandleMessage> SeededCharactersHandler;

extern int DAT_00c38b90;
extern int DAT_00c38b98;

// FUNCTION: 0x007BBE00
void GUI::GUIPaperdoll::RegisterHandler_LoadSeededCharactersMessage() {
    typedef bool (GUI::GUIPaperdoll::*HandlerFn)(void*);
    HandlerFn fp = &GUI::GUIPaperdoll::HandleMessage_LoadSeededCharactersMessage;
    SeededCharactersHandler* h =
        (SeededCharactersHandler*)operator_new(0x10);
    if (h) {
        MemFnPtr mp;
        mp.f = *(void**)&fp;
        mp.adj = 0;
        h->SeededCharactersHandler::MemberFunctionMessageHandler();
        *(MemFnPtr*)&h->handlerFn = mp;
    } else {
        h = 0;
    }
    if ((DAT_00c38b90 & 1) == 0) {
        DAT_00c38b90 |= 1;
        LoadSeededCharactersMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DAT_00c38b98 & 1) == 0) {
        DAT_00c38b98 |= 1;
        GUI::GUIPaperdoll::s_classInfo.parent = (Messages::ClassInfo*)&Messages::MessageReceiver::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::GUIPaperdoll::s_classInfo, (unsigned int*)&LoadSeededCharactersMessage::s_classInfo, (unsigned int)h);
}
