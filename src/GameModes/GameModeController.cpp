#include "GameModeController.h"
#include "GameMode.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"
#include "SaveLoadProxy.h"
#include "ClientAIMaster.h"
#include "AIMaster.h"
#include "Math/SineFade.h"
#include "Stub.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#include "InputModes.h"
#include "EclipseGame.h"
#include "Messages/GameMessage.h"
#include "Messages/Message.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

extern CClientExoApp* g_clientExoApp;

namespace Messages {
__declspec(noinline) bool Send(void* param_1, void* param_2);
}

// ABI declaration for the literal constructor overload not exposed by InputModes.h.
class WStringLiteral {
public:
    void FUN_004C2480(const wchar_t*);
    __forceinline WStringLiteral(const wchar_t* s) { FUN_004C2480(s); }
    __forceinline ~WStringLiteral() { reinterpret_cast<ECBase::ECString*>(this)->~ECString(); }
    unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
};



// 0x00401F30: a 6-byte thunk to EclipseGame::Get at 0x00402CA0 (the library gives the same name to both
// addresses, so the call site that goes through the thunk is declared as the unnamed function it is).
EclipseGame* FUN_00401F30();


namespace Console {
class Console {
public:
    static void* Get();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC(unsigned short key);
};
}

extern unsigned short DAT_00AF02C0;

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, Messages::GameMessage, &GameModeController::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GameModeController::*Callback)(const Messages::GameMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = reinterpret_cast<Callback>(&GameModeController::HandleMessage_GameMessage);
}

struct GameModeMessage {
    int unk0;
    int mode;  // +0x4
};

// From src/GameModes/0x00640060_GameModeController_GetGameMode.cpp
// FUNCTION: 0x00640060
int GameModeController::GetGameMode()
{
    if (currentModeObject != 0) {
        return currentModeObject->modeNumber;
    }
    return -1;
}

// From src/GameModes/0x00640070_GameModeController_IsLoading.cpp
// FUNCTION: 0x00640070
bool GameModeController::IsLoading()
{
    return currentMode == 9;
}

// From src/GameModes/0x006400E0_GameModeController_HandleMessage_GUIMessage.cpp
// FUNCTION: 0x006400E0
bool GameModeController::HandleMessage_GUIMessage(const ::GUI::GUIMessage& message)
{
    IGUISystem* gui = g_clientExoApp->guiSystem;
    return Messages::Send((Messages::Message*)&message, (Messages::MessageReceiver*)gui);
}

// From src/GameModes/0x00640100_GameModeController_HandleMessage_PauseMessage.cpp
// FUNCTION: 0x00640100
bool GameModeController::HandleMessage_PauseMessage(const ::PauseMessage& message)
{
    g_clientExoApp->SetPaused(true, false);
    return true;
}

// From src/GameModes/0x00640120_GameModeController_HandleMessage_UnpauseMessage.cpp
// FUNCTION: 0x00640120
bool GameModeController::HandleMessage_UnpauseMessage(const ::UnpauseMessage& message)
{
    g_clientExoApp->SetPaused(0, 0);
    return true;
}

// From src/GameModes/0x00640140_GameModeController_HandleMessage_LoadGameMessage.cpp
// FUNCTION: 0x00640140
bool GameModeController::HandleMessage_LoadGameMessage(const ::LoadGameMessage& message)
{
    SaveLoadProxy* proxy = g_clientExoApp->saveLoadProxy;
    return Messages::Send((Messages::Message*)&message, (Messages::MessageReceiver*)proxy);
}

// From src/GameModes/0x00640160_GameModeController_HandleMessage_SelectNextCharacterMessage.cpp
// FUNCTION: 0x00640160
bool GameModeController::HandleMessage_SelectNextCharacterMessage(const ::SelectNextCharacterMessage& message)
{
    bool handled = Messages::Send((Messages::Message*)&message, (Messages::MessageReceiver*)currentModeObject);
    if (handled || currentModeObject == 0) {
        return handled;
    }
    return Messages::Send((Messages::Message*)&message, (Messages::MessageReceiver*)g_clientExoApp->GetGUISystem());
}

// From src/GameModes/0x006402F0_GameModeController_OnPausedChanged.cpp
// FUNCTION: 0x006402F0
void GameModeController::OnPausedChanged(bool paused)
{
    GameMode* mode = currentModeObject;
    if (mode != 0) {
        mode->OnPausedChanged(paused);
    }
}

// From src/GameModes/0x00640C20_GameModeController_GetClassInfo.cpp
// FUNCTION: 0x00640C20
Messages::ClassInfo* GameModeController::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x00641780_GameModeController_Clone.cpp
// FUNCTION: 0x00641780
SmartData::SmartObject* GameModeController::Clone()
{
    return new GameModeController(*this);
}

// From src/GameModes/0x00641F90_GameModeController_Update.cpp
// FUNCTION: 0x00641F90
void GameModeController::Update(float dt)
{
    ((Stub*)this)->NoOp();
    SwitchMode();
    GameMode* mode = currentModeObject;
    if (mode != 0) {
        if (mode->RunsWorld()) {
            ClientAIMaster* ai = g_clientExoApp->clientAIMaster;
            if (ai != 0) {
                ai->Update();
                g_clientExoApp->aiMaster->UpdateObjects();
            }
        }
    }
    mode = currentModeObject;
    if (mode != 0) {
        mode->Update(dt);
    }
    roofFade.Advance(dt);
    roofFadeValueCopy = roofFade.current;
}

// From src/GameModes/0x00642010_GameModeController_Shutdown.cpp
// FUNCTION: 0x00642010
void GameModeController::Shutdown()
{
    GameMode* m = currentModeObject;
    if (m != 0) {
        previousMode = m->modeNumber;
        m->Leave(-1);
    }
    ClearRequests();
    SetGameMode(-1, 0, 0);
    SwitchMode();
}

// From src/GameModes/0x00642AD0_GameModeController_RegisterMessageHandlers.cpp
// FUNCTION: 0x00642AD0
void GameModeController::RegisterMessageHandlers()
{
    GameModeController* self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_GameMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_ShutDownToStartMenuMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_GUIMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_SetGameModeMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_TakeScreenshotMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_OpenConsoleMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_PauseMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_UnpauseMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_UserTogglePauseMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_SaveGameMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_LoadGameMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (GameModeController*)MessageRegistry::Get();
    self->RegisterHandler_RawInputMessage();
}

// From src/GameModes/0x00640080_GameModeController_HandleMessage_GameMessage.cpp
// FUNCTION: 0x00640080
bool GameModeController::HandleMessage_GameMessage(const ::Messages::GameMessage& messageRef)
{
    void* msg = (void*)&messageRef;
    void* gui = g_clientExoApp->guiSystem;
    bool handled = Messages::Send(msg, gui);
    if (!handled) {
        GameMode* mode = currentModeObject;
        if (mode != 0) {
            handled = Messages::Send(msg, mode);
        }
    }
    return handled;
}

// From src/GameModes/0x006401A0_GameModeController_HandleMessage_OpenConsoleMessage.cpp
// FUNCTION: 0x006401A0
bool GameModeController::HandleMessage_OpenConsoleMessage(void* message_)
{
    const ::OpenConsoleMessage& message = *(const ::OpenConsoleMessage*)message_;
    if (EclipseGame::Get() != 0) {
        if (reinterpret_cast<Stub*>(EclipseGame::Get())->GetByte_0x270() == false) {
            return true;
        }
    }
    {
        WStringLiteral name(L"Console");
        static_cast<InputModes*>(InputModes::Get())->Push(reinterpret_cast<ECBase::ECString*>(&name));
    }
    FUN_00401F30()->unk1EE = true;
    static_cast<Console::Console*>(Console::Console::Get())->vfC(DAT_00AF02C0);
    return true;
}

// From src/GameModes/0x006404F0_GameModeController_RegisterHandler_GameMessage.cpp
// FUNCTION: 0x006404F0
void GameModeController::RegisterHandler_GameMessage()
{
    Handler* h = new Handler();
    if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;}
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&Messages::GameMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x006416E0_GameModeController_HandleMessage_SetGameModeMessage.cpp
// FUNCTION: 0x006416E0
bool GameModeController::HandleMessage_SetGameModeMessage(const ::SetGameModeMessage& messageRef)
{
    int* msg = (int*)&messageRef;
    SetGameMode(msg[1], 0, 0);
    return true;
}
