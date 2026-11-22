// Candidate for 0x006408B0 GameModeController::RegisterHandler_LoadGameMessage.

#include "LoadGameMessage.h"  // verified class header (tools/adopt.py)
// The legacy registry header also declares a global class named Messages.
namespace RegistryDeclarations {
#include "MessageRegistry.h"
}
#include "Messages/Private/MessageHandler.h"
// The specialization catalogue contains a receiver-only declaration; this
// translation unit retains the complete receiver declaration below.
#define GameModeController GameModeControllerHandlerCatalogue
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
    bool HandleMessage_LoadGameMessage(const LoadGameMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_LoadGameMessage();
    char pad0[0xd8 - 4];
};

inline Messages::Private::MessageHandler::MessageHandler() {}

// FUNCTION: 0x006408B0
void GameModeController::RegisterHandler_LoadGameMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, LoadGameMessage, &GameModeController::HandleMessage_LoadGameMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        bool (GameModeController::*pm)(const LoadGameMessage&) = &GameModeController::HandleMessage_LoadGameMessage;
        struct TargetValue { void* fn; int adj; } v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *(TargetValue*)&h->handlerFn = v;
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
    ((RegistryDeclarations::MessageRegistry*)this)->Register((unsigned int*)GameModeController::StaticClassInfo(), (unsigned int*)&LoadGameMessage::s_classInfo, (unsigned int)h);
}
