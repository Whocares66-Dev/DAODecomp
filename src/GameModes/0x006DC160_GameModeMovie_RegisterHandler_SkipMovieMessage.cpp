// Candidate for 0x006DC160 GameModeMovie::RegisterHandler_SkipMovieMessage.

// The legacy registry header has a class named Messages, not the message namespace.
namespace RegistryABI {
#include "MessageRegistry.h"
}
#include "SkipMovieMessage.h"
#include "Messages/Private/MessageHandler.h"
// Retain the executable's specialization spelling in this translation unit.
#define HandleMessage HandleMessage_SkipMovieMessage
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage

void* operator_new(unsigned int size);

inline Messages::Private::MessageHandler::MessageHandler() {}

namespace Registration {
typedef Messages::ClassInfo ClassInfo;
// Access to the lazy type guard, absent from the public message declaration.
struct GameMessageType : Messages::GameMessage {
    struct GetType { static int s_guard; };
};
class GameMode {
public:
    static void* StaticClassInfo();
};
class GameModeMovie {
public:
    GameModeMovie(const GameModeMovie& other);
    void RegisterHandler_SkipMovieMessage();
    static ClassInfo s_classInfo;
    struct GetClassInfo { static int s_guard; };
    char pad0[0x84];
};

// FUNCTION: 0x006DC160
void GameModeMovie::RegisterHandler_SkipMovieMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<::GameModeMovie, SkipMovieMessage, &::GameModeMovie::HandleMessage_SkipMovieMessage> Handler;
    Handler* h;
    Handler* p = (Handler*)operator_new(0x10);
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        struct TargetValue { void* fn; int adj; } v;
        bool (::GameModeMovie::*pm)(const SkipMovieMessage&) = &::GameModeMovie::HandleMessage_SkipMovieMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *(TargetValue*)&p->handlerFn = v;
        h = p;
    } else {
        h = 0;
    }
    if ((SkipMovieMessage::GetType::s_guard & 1) == 0) {
        SkipMovieMessage::GetType::s_guard |= 1;
        if ((GameMessageType::GetType::s_guard & 1) == 0) {
            GameMessageType::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SkipMovieMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeMovie::GetClassInfo::s_guard & 1) == 0) {
        GameModeMovie::GetClassInfo::s_guard |= 1;
        GameModeMovie::s_classInfo.parent = (ClassInfo*)GameMode::StaticClassInfo();
    }
    ((RegistryABI::MessageRegistry*)this)->Register((unsigned int*)&GameModeMovie::s_classInfo, (unsigned int*)&SkipMovieMessage::s_classInfo, (unsigned int)h);
}
}
