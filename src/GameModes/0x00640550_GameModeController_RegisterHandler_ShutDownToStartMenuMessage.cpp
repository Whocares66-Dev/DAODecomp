// Candidate for 0x00640550 GameModeController::RegisterHandler_ShutDownToStartMenuMessage.

// Isolate the registry header's legacy Messages facade from the Messages namespace.
#include "ShutDownToStartMenuMessage.h"  // verified class header (tools/adopt.py)
namespace RegistryDeclarations {
#include "MessageRegistry.h"
}
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"
inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

extern unsigned int DAT_00C1D264;

namespace Registration {
// This registration uses the shared ExitToStartMenu implementation.
class GameModeCharGen {
public:
    bool HandleMessage_ExitToStartMenuMessage(const ::ShutDownToStartMenuMessage& message);
};
class GameModeController {
public:
    GameModeController(const GameModeController& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeController();
    static void* StaticClassInfo();
    void RegisterHandler_ShutDownToStartMenuMessage();
    char pad0[0xd8 - 4];
};

// FUNCTION: 0x00640550
void GameModeController::RegisterHandler_ShutDownToStartMenuMessage() {
    typedef Messages::Private::MemberFunctionMessageHandler<::GameModeController, ::ShutDownToStartMenuMessage, &::GameModeController::HandleMessage> Handler;
    Handler* h = (Handler*)operator_new(0x10);
    if (h != 0) {
        h->Handler::MemberFunctionMessageHandler();
        bool (GameModeCharGen::*pm)(const ::ShutDownToStartMenuMessage&) = &GameModeCharGen::HandleMessage_ExitToStartMenuMessage;
        struct TargetValue { void* fn; int adj; } v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *(TargetValue*)&h->handlerFn = v;
    } else {
        h = 0;
    }
    if ((ShutDownToStartMenuMessage::GetType::s_guard & 1) == 0) {
        ShutDownToStartMenuMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShutDownToStartMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((RegistryDeclarations::MessageRegistry*)this)->Register((unsigned int*)GameModeController::StaticClassInfo(), (unsigned int*)&ShutDownToStartMenuMessage::s_classInfo, (unsigned int)h);
}
}
