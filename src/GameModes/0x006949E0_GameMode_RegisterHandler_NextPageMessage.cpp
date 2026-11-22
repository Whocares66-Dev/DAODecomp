// GetType's initialization guards are not yet declared by the message header.
#define s_classInfo s_classInfo; struct GetType { static int s_guard; }
#include "NextPageMessage.h"
#undef s_classInfo

// The registry's legacy Send facade conflicts with the Messages namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"

// Add only the missing nonvirtual GameMode declarations. Activate the extra
// declarations at GameMode's public section and restore the normal keyword
// immediately afterwards; all receiver overloads come from the header.
#pragma push_macro("public")
#define public public: void RegisterHandler_NextPageMessage(); static void* StaticClassInfo(); __pragma(pop_macro("public")) public
#pragma push_macro("public")
#undef public
#define GameMode GameMode; __pragma(pop_macro("public")) class GameMode
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameMode

int Stub_ReturnTrue_4();
void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

// FUNCTION: 0x006949E0
void GameMode::RegisterHandler_NextPageMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameMode, NextPageMessage, &GameMode::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(sizeof(Handler));
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct HandlerTarget { void* fn; int adj; } v;
        v.fn = (void*)Stub_ReturnTrue_4;
        v.adj = 0;
        *(HandlerTarget*)&h->handlerFn = v;
    } else {
        h = 0;
    }
    if ((NextPageMessage::GetType::s_guard & 1) == 0) {
        NextPageMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        NextPageMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)GameMode::StaticClassInfo(), (unsigned int*)&NextPageMessage::s_classInfo, (unsigned int)h);
}
