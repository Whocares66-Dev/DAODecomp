#include "Messages/MessageReceiver.h"
// Observer's historical vector facade is independent of the registry vector.
#define std ObserverStd
#include "Messages/Observer.h"
#undef std
#include "SelectPreviousCharacterMessage.h"
// Registry exposes a legacy global Messages facade.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages
#define GameModeController GameModeControllerHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GameModeController

void* operator_new(unsigned int size);
namespace SmartData {
class SmartObject : public Messages::MessageReceiver, public Messages::Observer {};
}
class GameModeController : public SmartData::SmartObject {
public:
    char pad0[0xd8 - 0x10];
    bool HandleMessage_SelectNextCharacterMessage(const SelectNextCharacterMessage& msg);
    void RegisterHandler_GameMessage();
    void RegisterHandler_ShutDownToStartMenuMessage();
    void RegisterHandler_GUIMessage();
    void RegisterHandler_SetGameModeMessage();
    void RegisterHandler_TakeScreenshotMessage();
    void RegisterHandler_OpenConsoleMessage();
    void RegisterHandler_PauseMessage();
    void RegisterHandler_UnpauseMessage();
    void RegisterHandler_UserTogglePauseMessage();
    void RegisterHandler_SaveGameMessage();
    void RegisterHandler_LoadGameMessage();
    void RegisterHandler_SelectNextCharacterMessage();
    void RegisterHandler_SelectPreviousCharacterMessage();
    void RegisterHandler_RawInputMessage();
    void RegisterMessageHandlers();
    static void* StaticClassInfo();
};

inline Messages::Private::MessageHandler::MessageHandler() {}

template<> inline Messages::Private::MemberFunctionMessageHandler<GameModeController, SelectNextCharacterMessage, &GameModeController::HandleMessage_SelectNextCharacterMessage>::MemberFunctionMessageHandler()
{
    bool (GameModeController::*pm)(const SelectNextCharacterMessage&) = &GameModeController::HandleMessage_SelectNextCharacterMessage;
    *(bool (GameModeController::**)(const SelectNextCharacterMessage&))&handlerFn = pm;
}

// FUNCTION: 0x006409B0
void GameModeController::RegisterHandler_SelectPreviousCharacterMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, SelectNextCharacterMessage, &GameModeController::HandleMessage_SelectNextCharacterMessage> Handler;
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Handler;
    } else {
        h = 0;
    }
    if ((SelectPreviousCharacterMessage::GetType::s_guard & 1) == 0) {
        SelectPreviousCharacterMessage::GetType::s_guard = SelectPreviousCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)GameModeController::StaticClassInfo(), (unsigned int*)&SelectPreviousCharacterMessage::s_classInfo, (unsigned int)h);
}
