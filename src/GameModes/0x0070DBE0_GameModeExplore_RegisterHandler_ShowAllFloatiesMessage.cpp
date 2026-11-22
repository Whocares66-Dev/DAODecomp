// The registry's legacy send facade is not the Messages namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
// This TU retains the receiver's registration declarations.
#define GameModeExplore HeaderGameModeExplore
#define GameMode HeaderGameMode
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameMode
#undef GameModeExplore
#include "Messages/Private/MessageHandler.h"
// Declare the legacy type-initialization guards alongside their metadata.
// These nested declarations add no instance storage or virtual slots.
#define s_classInfo s_classInfo; struct GetType { static int s_guard; }
#include "ShowAllFloatiesMessage.h"
#undef s_classInfo
inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);
typedef Messages::ClassInfo ClassInfo;
#define ShowAllFloatiesMessage_type_guard ShowAllFloatiesMessage::GetType::s_guard
#define GameMessage_type_guard Messages::GameMessage::GetType::s_guard
class GameModeExplore {
public:
    bool HandleMessage(const ShowAllFloatiesMessage& msg);
    bool HandleMessage_ShowAllFloatiesMessage(void* message);
    void RegisterHandler_ShowAllFloatiesMessage();
    static ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};
class GameMode { public: static void* StaticClassInfo(); };

// FUNCTION: 0x0070DBE0
void GameModeExplore::RegisterHandler_ShowAllFloatiesMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeExplore, ShowAllFloatiesMessage, &GameModeExplore::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    Handler* p;
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct Target { void* fn; int adj; } v;
        bool (GameModeExplore::*pm)(void*) = &GameModeExplore::HandleMessage_ShowAllFloatiesMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *(Target*)&h->handlerFn = v;
        p = h;
    } else {
        p = 0;
    }
    h = p;
    if ((ShowAllFloatiesMessage_type_guard & 1) == 0) {
        ShowAllFloatiesMessage_type_guard |= 1;
        if ((GameMessage_type_guard & 1) == 0) {
            GameMessage_type_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowAllFloatiesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeExplore::GetClassInfo::s_guard & 1) == 0) {
        GameModeExplore::GetClassInfo::s_guard |= 1;
        s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned*)&s_classInfo, (unsigned*)&ShowAllFloatiesMessage::s_classInfo, (unsigned)h);
}
