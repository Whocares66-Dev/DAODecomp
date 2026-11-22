// Candidate for 0x006404F0 GameModeController::RegisterHandler_GameMessage.

// The registry header's legacy Messages facade is not the message namespace.
namespace RegistryDeclarations {
#include "MessageRegistry.h"
}
#include "Messages/Private/MessageHandler.h"
// Keep the header's overload-only receiver description distinct from the
// controller declaration needed by this registration implementation.
#define GameModeController GameModeControllerReceiverDeclaration
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeController

void* operator_new(unsigned int size);

struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

namespace Messages {
struct Message {
    static ClassInfo s_classInfo;
};
struct GameMessage {
    static ClassInfo s_classInfo;
    struct GetType {
        static int s_guard;
    };
};
namespace Private {
inline MessageHandler::MessageHandler() {}
}
}

class GameModeController {
public:
    GameModeController(const GameModeController& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    bool HandleMessage_GameMessage(const Messages::GameMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_GameMessage();
    char pad0[0xd8 - 4];
};

// FUNCTION: 0x006404F0
void GameModeController::RegisterHandler_GameMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, Messages::GameMessage, &GameModeController::HandleMessage_GameMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct HandlerTarget {
            void* fn;
            int adj;
        } v;
        bool (GameModeController::*pm)(const Messages::GameMessage&) = &GameModeController::HandleMessage_GameMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *(HandlerTarget*)&h->handlerFn = v;
    } else {
        h = 0;
    }
    if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard |= 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((RegistryDeclarations::MessageRegistry*)this)->Register((unsigned int*)GameModeController::StaticClassInfo(), (unsigned int*)&Messages::GameMessage::s_classInfo, (unsigned int)h);
}
