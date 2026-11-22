#include "RawInputMessage.h"  // verified class header (tools/adopt.py)
// The registry's legacy Messages facade is distinct from the message namespace.
namespace RegistryABI {
#include "MessageRegistry.h"
}
// The template header's receiver catalog is only an overload declaration,
// not the controller's complete ABI layout used by this translation unit.
#define GameModeController GameModeControllerHandlerCatalog
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeController
void* operator_new(unsigned int size);

class GameModeController {
public:
    GameModeController(const GameModeController& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    bool HandleMessage_RawInputMessage(const RawInputMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_RawInputMessage();
    char pad0[0xd8 - 4];
};

inline Messages::Private::MessageHandler::MessageHandler() {}

// FUNCTION: 0x00640A30
void GameModeController::RegisterHandler_RawInputMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, RawInputMessage, &GameModeController::HandleMessage_RawInputMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        struct TargetWords { void* fn; int adj; } v;
        bool (GameModeController::*pm)(const RawInputMessage&) = &GameModeController::HandleMessage_RawInputMessage;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *(TargetWords*)&h->handlerFn = v;
    } else {
        h = 0;
    }
    if ((RawInputMessage::GetType::s_guard & 1) == 0) {
        RawInputMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RawInputMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((RegistryABI::MessageRegistry*)this)->Register((unsigned int*)GameModeController::StaticClassInfo(), (unsigned int*)&RawInputMessage::s_classInfo, (unsigned int)h);
}
