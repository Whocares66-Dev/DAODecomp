#include <windows.h>
#undef CreateDirectory
#include <time.h>
#include <new>

#include "GameModeController.h"
#include "GameMode.h"
#include "ECMemory/ECMemory.h"
#include "Console/Console.h"
#include "Input.h"
#include "InputMapper.h"
#include "SmartData/TokenManager.h"
#include "SpellRimSlots.h"
#include "GameModeExplore.h"
#include "GameModeCombat.h"
#include "GameModeDead.h"
#include "GameModeDialog.h"
#include "GameModeCutscene.h"
#include "GameModeFlyCam.h"
#include "GameModeFixed.h"
#include "GameModeGUI.h"
#include "GameModePregame.h"
#include "GameModeLoading.h"
#include "GameModeMovie.h"
#include "GameModePartyPicker.h"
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
#include "InputModes.h"
#include "EclipseGame.h"
#include "Messages/GameMessage.h"
#include "Messages/Message.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ShutDownToStartMenuMessage.h"
#include "GameModeCharGen.h"
#include "GUI/GUIMessage.h"
#include "OpenConsoleMessage.h"
#include "PauseMessage.h"
#include "UnpauseMessage.h"
#include "UserTogglePauseMessage.h"
#include "SaveGameMessage.h"
#include "LoadGameMessage.h"
#include "SelectNextCharacterMessage.h"
#include "SelectPreviousCharacterMessage.h"
#include "RawInputMessage.h"
#include "SetGameModeMessage.h"
#include "TakeScreenshotMessage.h"
#include "CameraControllerExplore.h"
#include "CameraRig.h"
#include "CCArea.h"
#include "CCPlaceable.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "ECBase/ECDynArray.h"
#include "Eclipse/GroupedInputMappings.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "LocString.h"
#include "SaveGame.h"
#include "CCCreature.h"
#include "CCParty.h"
#include "CCCreatureStats.h"
#include "DateTimeLocalization.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Renderer/ShaderParameter.h"

// The request queue as the engine array it is used as (the header declares the
// std::vector it derives from).
typedef ECBase::ECDynArray<GameModeRequest> RequestArray;

// Out of line in the exe: the queue's sized constructor (the constructor) and
// its release (the destructor).
template <> std::vector<GameModeRequest>::vector(size_type count);
template <> void std::vector<GameModeRequest>::_Tidy() throw();

extern CClientExoApp *g_clientExoApp; // 0x00C327EC

namespace Messages
{
__declspec(noinline) bool Send(void *param_1, void *param_2);
}

static __forceinline void PushInputMode(const ECBase::ECString &name)
{
    InputModes::Get()->Push(&name);
}

// 0x00401F30: a 6-byte thunk to EclipseGame::Get at 0x00402CA0 (the library
// gives the same name to both addresses, so the call site that goes through the
// thunk is declared as the unnamed function it is).
EclipseGame *FUN_00401F30();

extern unsigned short DAT_00AF02C0;

inline Messages::Private::MessageHandler::MessageHandler()
{
}
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, Messages::GameMessage,
                                                        &GameModeController::HandleMessage>
    Handler;
template <> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const Messages::GameMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_GameMessage);
}

// From
// src/GameModes/0x0063FE70_GameModeController_HandleMessage_RawInputMessage.cpp
// FUNCTION: 0x0063FE70
void GameModeController::HandleMessage_RawInputMessage(void *msg)
{
    Messages::Send(msg, Eclipse::GroupedInputMappings::Get());
}

static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    SmartData::IAttribute *tokens = &manager->tokens;
    manager->ClearObject(tokens->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

// Keep the COMDAT out of line so callers use the executable's register
// convention.
// FUNCTION: 0x0063FF40
inline __declspec(noinline) DAO_IMPLEMENT_CLASS_INFO(GameModeController, SmartData::SmartObject::StaticClassInfo())

    // From src/GameModes/0x0063FFA0_GameModeController_DestroyModes.cpp
    // FUNCTION: 0x0063FFA0
    void GameModeController::DestroyModes()
{
    ClearToken(L"GameModeController");
    int i = 0;
    do
    {
        if (modes[i] != 0)
            delete modes[i];
        ++i;
    } while (i < 13);
    ECMemory::Free(modes);
    modes = 0;
}

// From src/GameModes/0x00640060_GameModeController_GetGameMode.cpp

// FUNCTION: 0x00640060
int GameModeController::GetGameMode()
{
    if (currentModeObject != 0)
    {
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

// From
// src/GameModes/0x00640080_GameModeController_HandleMessage_GameMessage.cpp
// FUNCTION: 0x00640080
bool GameModeController::HandleMessage_GameMessage(const ::Messages::GameMessage &messageRef)
{
    void *msg = (void *)&messageRef;
    void *gui = g_clientExoApp->guiSystem;
    bool handled = Messages::Send(msg, gui);
    if (!handled)
    {
        GameMode *mode = currentModeObject;
        if (mode != 0)
        {
            handled = Messages::Send(msg, mode);
        }
    }
    return handled;
}

// From src/GameModes/0x006400E0_GameModeController_HandleMessage_GUIMessage.cpp
// FUNCTION: 0x006400E0
bool GameModeController::HandleMessage_GUIMessage(const ::GUI::GUIMessage &message)
{
    IGUISystem *gui = g_clientExoApp->guiSystem;
    return Messages::Send((Messages::Message *)&message, (Messages::MessageReceiver *)gui);
}

// From
// src/GameModes/0x00640100_GameModeController_HandleMessage_PauseMessage.cpp
// FUNCTION: 0x00640100
bool GameModeController::HandleMessage_PauseMessage(const ::PauseMessage &message)
{
    g_clientExoApp->SetPaused(true, false);
    return true;
}

// From
// src/GameModes/0x00640120_GameModeController_HandleMessage_UnpauseMessage.cpp
// FUNCTION: 0x00640120
bool GameModeController::HandleMessage_UnpauseMessage(const ::UnpauseMessage &message)
{
    g_clientExoApp->SetPaused(0, 0);
    return true;
}

// From
// src/GameModes/0x00640140_GameModeController_HandleMessage_LoadGameMessage.cpp
// FUNCTION: 0x00640140
bool GameModeController::HandleMessage_LoadGameMessage(const ::LoadGameMessage &message)
{
    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    return Messages::Send((Messages::Message *)&message, (Messages::MessageReceiver *)proxy);
}

// From
// src/GameModes/0x00640160_GameModeController_HandleMessage_SelectNextCharacterMessage.cpp
// FUNCTION: 0x00640160
bool GameModeController::HandleMessage_SelectNextCharacterMessage(const ::SelectNextCharacterMessage &message)
{
    bool handled = Messages::Send((Messages::Message *)&message, (Messages::MessageReceiver *)currentModeObject);
    if (handled || currentModeObject == 0)
    {
        return handled;
    }
    return Messages::Send((Messages::Message *)&message, (Messages::MessageReceiver *)g_clientExoApp->GetGUISystem());
}

// From
// src/GameModes/0x006401A0_GameModeController_HandleMessage_OpenConsoleMessage.cpp
// FUNCTION: 0x006401A0
bool GameModeController::HandleMessage_OpenConsoleMessage(void *message_)
{
    const ::OpenConsoleMessage &message = *(const ::OpenConsoleMessage *)message_;
    if (EclipseGame::Get() != 0)
    {
        if (reinterpret_cast<Stub *>(EclipseGame::Get())->GetByte_0x270() == false)
        {
            return true;
        }
    }
    {
        PushInputMode(L"Console");
    }
    FUN_00401F30()->unk1EE = true;
    static_cast<Console::Console *>(Console::Console::Get())->OnCharacter(DAT_00AF02C0);
    return true;
}

// From src/GameModes/0x00640250_GameModeController_SetRoofFade.cpp
// Starts the roof fade from a value towards target (inlined start of the eased
// value).
static __forceinline void StartRoofFade(Math::SineFade &fade, const float &from, float target, float length)
{
    fade.from = from;
    fade.to = target;
    fade.duration = length;
    fade.elapsed = 0.0f;
    if (length > 0.0f)
    {
        fade.current = from;
        fade.active = true;
    }
    else
    {
        fade.active = false;
        fade.current = fade.to;
    }
}

// FUNCTION: 0x00640250
void GameModeController::SetRoofFade(bool on, float length, bool flag)
{
    if (on)
        StartRoofFade(roofFade, roofFade.current, 0.0f, length);
    else
        StartRoofFade(roofFade, roofFade.current, 1.0f, length);
    roofFadeFlag = flag;
}

// From src/GameModes/0x006402F0_GameModeController_OnPausedChanged.cpp
// FUNCTION: 0x006402F0
void GameModeController::OnPausedChanged(bool paused)
{
    GameMode *mode = currentModeObject;
    if (mode != 0)
    {
        mode->OnPausedChanged(paused);
    }
}

// From src/GameModes/0x00640360_GameModeController_HasLoadingRequest.cpp
// FUNCTION: 0x00640360
bool GameModeController::HasLoadingRequest()
{
    bool result = false;
    for (unsigned i = 0; i < static_cast<RequestArray &>(requestQueue).size(); ++i)
    {
        if (*reinterpret_cast<int *>(static_cast<RequestArray &>(requestQueue)[i].unk0) == 9)
            result = true;
    }
    return result;
}

// From
// src/GameModes/0x006403C0_GameModeController_HandleMessage_UserTogglePauseMessage.cpp
// FUNCTION: 0x006403C0
bool GameModeController::HandleMessage_UserTogglePauseMessage(void *msg)
{
    CClientExoApp *app = g_clientExoApp;
    app->SetPaused(!reinterpret_cast<Stub *>(&app->pausedFlag)->GetByte_0xC(), true);
    return true;
}

// From src/GameModes/0x006403F0_GameModeController_ShowRoofsForScene.cpp
// Sets the roof fade to a value at once (a zero-length start).
static __forceinline void SetRoofFadeNow(Math::SineFade &fade, float value)
{
    float initial = fade.current;
    fade.from = initial;
    fade.to = value;
    fade.duration = 0.0f;
    fade.elapsed = 0.0f;
    if (fade.duration > 0.0f)
    {
        fade.current = initial;
        fade.active = true;
    }
    else
    {
        fade.current = value;
        fade.active = false;
    }
}

// FUNCTION: 0x006403F0
void GameModeController::ShowRoofsForScene(bool restore)
{
    bool keep = restore;
    if (keep)
    {
        SetRoofFadeNow(roofFade, roofFade.saved);
    }
    else
    {
        roofFade.saved = roofFade.current;
        SetRoofFadeNow(roofFade, 1.0f);
    }

    bool collision;
    int mode = g_clientExoApp->GetGameMode();
    if (mode == 4 || mode == 5)
    {
        collision = true;
        if (!keep)
            collision = false;
    }
    else
    {
        collision = false;
    }
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0)
    {
        ECBase::ECDynArray<unsigned int> &ids = area->objectIds;
        for (unsigned int i = 0; i < ids.size(); ++i)
        {
            CCPlaceable *placeable = g_clientExoApp->GetPlaceableById(ids[i]);
            if (placeable != 0)
                placeable->UpdateDoorCollision(collision);
        }
    }
}

// From
// src/GameModes/0x006404F0_GameModeController_RegisterHandler_GameMessage.cpp
// FUNCTION: 0x006404F0
void GameModeController::RegisterHandler_GameMessage()
{
    Handler *h = new Handler();
    if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&Messages::GameMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x00640550_GameModeController_RegisterHandler_ShutDownToStartMenuMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, ShutDownToStartMenuMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x00640550;
template <> inline Handler_0x00640550::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const ShutDownToStartMenuMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeCharGen::HandleMessage_ExitToStartMenuMessage);
}

// FUNCTION: 0x00640550
void GameModeController::RegisterHandler_ShutDownToStartMenuMessage()
{
    Handler_0x00640550 *h = new Handler_0x00640550();
    if ((ShutDownToStartMenuMessage::GetType::s_guard & 1) == 0)
    {
        ShutDownToStartMenuMessage::GetType::s_guard = ShutDownToStartMenuMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShutDownToStartMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&ShutDownToStartMenuMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x006405D0_GameModeController_RegisterHandler_GUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, GUI::GUIMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x006405D0;
template <> inline Handler_0x006405D0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const GUI::GUIMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_GUIMessage);
}

// FUNCTION: 0x006405D0
void GameModeController::RegisterHandler_GUIMessage()
{
    Handler_0x006405D0 *h = new Handler_0x006405D0();
    if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
        GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&GUI::GUIMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GameModes/0x00640630_GameModeController_RegisterHandler_OpenConsoleMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, OpenConsoleMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x00640630;
template <> inline Handler_0x00640630::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const OpenConsoleMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_OpenConsoleMessage);
}

// FUNCTION: 0x00640630
void GameModeController::RegisterHandler_OpenConsoleMessage()
{
    Handler_0x00640630 *h = new Handler_0x00640630();
    if ((OpenConsoleMessage::GetType::s_guard & 1) == 0)
    {
        OpenConsoleMessage::GetType::s_guard = OpenConsoleMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        OpenConsoleMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&OpenConsoleMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x006406B0_GameModeController_RegisterHandler_PauseMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, PauseMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x006406B0;
template <> inline Handler_0x006406B0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const PauseMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_PauseMessage);
}

// FUNCTION: 0x006406B0
void GameModeController::RegisterHandler_PauseMessage()
{
    Handler_0x006406B0 *h = new Handler_0x006406B0();
    if ((PauseMessage::GetType::s_guard & 1) == 0)
    {
        PauseMessage::GetType::s_guard = PauseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        PauseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&PauseMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GameModes/0x00640730_GameModeController_RegisterHandler_UnpauseMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, UnpauseMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x00640730;
template <> inline Handler_0x00640730::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const UnpauseMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_UnpauseMessage);
}

// FUNCTION: 0x00640730
void GameModeController::RegisterHandler_UnpauseMessage()
{
    Handler_0x00640730 *h = new Handler_0x00640730();
    if ((UnpauseMessage::GetType::s_guard & 1) == 0)
    {
        UnpauseMessage::GetType::s_guard = UnpauseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UnpauseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&UnpauseMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GameModes/0x006407B0_GameModeController_RegisterHandler_UserTogglePauseMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, UserTogglePauseMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x006407B0;
template <> inline Handler_0x006407B0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const UserTogglePauseMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_UserTogglePauseMessage);
}

// FUNCTION: 0x006407B0
void GameModeController::RegisterHandler_UserTogglePauseMessage()
{
    Handler_0x006407B0 *h = new Handler_0x006407B0();
    if ((UserTogglePauseMessage::GetType::s_guard & 1) == 0)
    {
        UserTogglePauseMessage::GetType::s_guard = UserTogglePauseMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UserTogglePauseMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&UserTogglePauseMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x00640830_GameModeController_RegisterHandler_SaveGameMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, SaveGameMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x00640830;
template <> inline Handler_0x00640830::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const SaveGameMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_LoadGameMessage);
}

// FUNCTION: 0x00640830
void GameModeController::RegisterHandler_SaveGameMessage()
{
    Handler_0x00640830 *h = new Handler_0x00640830();
    if ((SaveGameMessage::GetType::s_guard & 1) == 0)
    {
        SaveGameMessage::GetType::s_guard = SaveGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SaveGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SaveGameMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GameModes/0x006408B0_GameModeController_RegisterHandler_LoadGameMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, LoadGameMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x006408B0;
template <> inline Handler_0x006408B0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const LoadGameMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_LoadGameMessage);
}

// FUNCTION: 0x006408B0
void GameModeController::RegisterHandler_LoadGameMessage()
{
    Handler_0x006408B0 *h = new Handler_0x006408B0();
    if ((LoadGameMessage::GetType::s_guard & 1) == 0)
    {
        LoadGameMessage::GetType::s_guard = LoadGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&LoadGameMessage::s_classInfo, (unsigned int)h);
}

// From
// src/GameModes/0x00640930_GameModeController_RegisterHandler_SelectNextCharacterMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, SelectNextCharacterMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x00640930;
template <> inline Handler_0x00640930::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const SelectNextCharacterMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_SelectNextCharacterMessage);
}

// FUNCTION: 0x00640930
void GameModeController::RegisterHandler_SelectNextCharacterMessage()
{
    Handler_0x00640930 *h = new Handler_0x00640930();
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectNextCharacterMessage::GetType::s_guard = SelectNextCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectNextCharacterMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x006409B0_GameModeController_RegisterHandler_SelectPreviousCharacterMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, SelectPreviousCharacterMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x006409B0;
template <> inline Handler_0x006409B0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const SelectPreviousCharacterMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_SelectNextCharacterMessage);
}

// FUNCTION: 0x006409B0
void GameModeController::RegisterHandler_SelectPreviousCharacterMessage()
{
    Handler_0x006409B0 *h = new Handler_0x006409B0();
    if ((SelectPreviousCharacterMessage::GetType::s_guard & 1) == 0)
    {
        SelectPreviousCharacterMessage::GetType::s_guard = SelectPreviousCharacterMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectPreviousCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SelectPreviousCharacterMessage::s_classInfo,
                   (unsigned int)h);
}

// From
// src/GameModes/0x00640A30_GameModeController_RegisterHandler_RawInputMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, RawInputMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x00640A30;
template <> inline Handler_0x00640A30::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const RawInputMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_RawInputMessage);
}

// FUNCTION: 0x00640A30
void GameModeController::RegisterHandler_RawInputMessage()
{
    Handler_0x00640A30 *h = new Handler_0x00640A30();
    if ((RawInputMessage::GetType::s_guard & 1) == 0)
    {
        RawInputMessage::GetType::s_guard = RawInputMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RawInputMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&RawInputMessage::s_classInfo, (unsigned int)h);
}

// From src/GameModes/0x00640B50_GameModeController_GameModeController.cpp
// FUNCTION: 0x00640B50
GameModeController::~GameModeController()
{
    if (field_0xAC != 0)
    {
        ::operator delete(field_0xAC);
        field_0xAC = 0;
    }
    CameraRig *rig = cameraRig;
    if (rig != 0)
    {
        rig->~CameraRig();
        ::operator delete(rig);
        cameraRig = 0;
    }
    if (cameraController != 0)
    {
        delete cameraController;
        cameraController = 0;
    }
}

// From src/GameModes/0x00640C20_GameModeController_GetClassInfo.cpp
// FUNCTION: 0x00640C20
Messages::ClassInfo *GameModeController::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x00640C60_GameModeController_TakeRequest.cpp
// FUNCTION: 0x00640C60
bool GameModeController::TakeRequest(GameModeRequest *out, bool *taken, bool *fromQueue)
{
    do
    {
        *taken = false;
        *fromQueue = false;
        while (currentModeObject == 0 || (*(GameMode *volatile *)&currentModeObject)->IsBaseMode() ||
               (*(GameMode *volatile *)&currentModeObject)->IsFinished() ||
               ((unsigned char)(*(GameMode *volatile *)&currentModeObject)->IsInterruptible() &&
                !reinterpret_cast<Stub *>(&requestQueue)->VectorEmpty_Shift4()))
        {
            RequestArray *queue = static_cast<RequestArray *>(&requestQueue);
            bool empty = reinterpret_cast<Stub *>(queue)->VectorEmpty_Shift4();
            *fromQueue = !empty;
            if (*fromQueue)
            {
                GameModeRequest *b = &queue->Back();
                ((int *)out->unk0)[0] = ((int *)b->unk0)[0];
                ((int *)out->unk0)[1] = ((int *)b->unk0)[1];
                ((int *)out->unk0)[2] = ((int *)b->unk0)[2];
                out->data = b->data;
                if (queue->RawFirst() != 0 && (unsigned)(((int)queue->RawLast() - (int)queue->RawFirst()) >> 4) > 0)
                {
                    queue->RawLastRef() = queue->RawLastRef() - 1;
                }
            }
            else
            {
                ((int *)out->unk0)[0] = ((int *)baseRequest.unk0)[0];
                ((int *)out->unk0)[1] = ((int *)baseRequest.unk0)[1];
                ((int *)out->unk0)[2] = ((int *)baseRequest.unk0)[2];
                out->data = baseRequest.data;
            }
            if (((int *)out->unk0)[2] != 0 || currentMode != ((int *)out->unk0)[0])
            {
                *taken = true;
                break;
            }
            if (!*fromQueue)
                break;
            if (out->data != 0)
            {
                out->data->FreeContents();
                if (out->data != 0)
                {
                    delete out->data;
                    out->data = 0;
                }
            }
        }
        if (!*taken)
            goto fail;

        {
            bool ret = true;
            if (((int *)out->unk0)[0] == -1)
            {
                if (out->data == 0)
                    return true;
                out->data->FreeContents();
                if (out->data != 0)
                {
                    delete out->data;
                    out->data = 0;
                }
                return true;
            }
            GameMode *m = modes[((int *)out->unk0)[0]];
            bool takes = m->TakesData();
            if (takes)
            {
                if (out->data == 0)
                    goto fail;
                m = modes[((int *)out->unk0)[0]];
                ret = m->AcceptData(out->data);
                if (!*fromQueue)
                    ret = true;
            }
            if (out->data != 0)
            {
                delete out->data;
                out->data = 0;
            }
            if (ret)
                return true;
        }
    } while (true);
fail:
    return false;
}

// From
// src/GameModes/0x00641050_GameModeController_GameModeController_constGameModeController.cpp
// FUNCTION: 0x00641050
GameModeController::GameModeController(const GameModeController &other)
    : SmartData::SmartObject(other), modes(other.modes), cameraRig(other.cameraRig),
      cameraController(other.cameraController), currentModeAttribute(other.currentModeAttribute),
      currentModeObject(other.currentModeObject), currentMode(other.currentMode),
      requestedFromMode(other.requestedFromMode), requestForce(other.requestForce),
      clearedAtSwitch(other.clearedAtSwitch), previousMode(other.previousMode), baseRequest(other.baseRequest),
      requestQueue(other.requestQueue), field_0xAC(other.field_0xAC), roofFade(other.roofFade)
{
    // the last two words copied whole (the flag with its padding)
    reinterpret_cast<int *>(&roofFadeValueCopy)[0] = reinterpret_cast<const int *>(&other.roofFadeValueCopy)[0];
    reinterpret_cast<int *>(&roofFadeValueCopy)[1] = reinterpret_cast<const int *>(&other.roofFadeValueCopy)[1];
}

// From src/GameModes/0x00641370_GameModeController_GameModeController.cpp
// The base request's words (mode, the mode it was filed in, force, data) as the
// constructor stores them, before the queue is built; the queue starts empty.
static __forceinline unsigned int EmptyQueueAfterBaseRequest(GameModeRequest &request)
{
    ((int *)request.unk0)[0] = -1;
    ((int *)request.unk0)[1] = -1;
    ((int *)request.unk0)[2] = 0;
    request.data = 0;
    return 0;
}

// FUNCTION: 0x00641370
GameModeController::GameModeController()
    : SmartData::SmartObject(), modes(0), cameraRig(0), cameraController(0), currentModeAttribute(-1),
      currentModeObject(0), currentMode(-1), requestedFromMode(-1), requestForce(0), clearedAtSwitch(0),
      previousMode(-1), requestQueue(EmptyQueueAfterBaseRequest(baseRequest)), field_0xAC(::operator new(1))
{
    roofFadeValueCopy = 0.0f;
    roofFadeFlag = false;
    roofFade.active = false;
    roofFade.from = 1.0f;
    roofFade.to = 1.0f;
    roofFade.current = 1.0f;
    roofFade.duration = 0.0f;
    roofFade.elapsed = 0.0f;
}

// The request header still exposes its three scalar fields as an opaque byte
// array.
static __forceinline int &RequestMode(GameModeRequest &request)
{
    return reinterpret_cast<int *>(request.unk0)[0];
}

static __forceinline int &RequestFiledInMode(GameModeRequest &request)
{
    return reinterpret_cast<int *>(request.unk0)[1];
}

static __forceinline int &RequestForce(GameModeRequest &request)
{
    return reinterpret_cast<int *>(request.unk0)[2];
}

static __forceinline void InitializeRequest(GameModeRequest &request)
{
    RequestMode(request) = -1;
    RequestFiledInMode(request) = -1;
    RequestForce(request) = 0;
    request.data = 0;
}

// FUNCTION: 0x006414A0
void GameModeController::SetGameMode(int mode, int force, GameModeData *data)
{
    // Aligned word storage preserves the stack layout of the request's scalar
    // fields.
    unsigned int requestStorage[sizeof(GameModeRequest) / sizeof(unsigned int)];
    GameModeRequest &request = *new (requestStorage) GameModeRequest;
    const int activeMode = static_cast<const volatile int &>(mode);
    const int savedMode = mode;
    RequestMode(request) = savedMode;
    RequestFiledInMode(request) = GetGameMode();
    RequestForce(request) = force;
    request.data = data;
    if (activeMode != -1 && !modes[activeMode]->IsBaseMode())
    {
        if (activeMode == 9)
        {
            int type = reinterpret_cast<const int *>(data->vf14())[1];
            if (type == 4 || type == 5 || type == 7)
            {
                unsigned count = requestQueue.size();
                for (unsigned i = 0; i < count; ++i)
                {
                    if (RequestMode(static_cast<RequestArray &>(requestQueue)[i]) == 9)
                    {
                        int queuedType =
                            reinterpret_cast<const int *>(static_cast<RequestArray &>(requestQueue)[i].data->vf14())[1];
                        if (queuedType == 4 || queuedType == 5 || queuedType == 7)
                        {
                            GameModeRequest &old = static_cast<RequestArray &>(requestQueue)[i];
                            if (old.data)
                            {
                                old.data->FreeContents();
                                if (old.data)
                                {
                                    delete old.data;
                                    old.data = 0;
                                }
                            }
                            GameModeRequest *__restrict destination = &static_cast<RequestArray &>(requestQueue)[i];
                            *destination = request;
                            return;
                        }
                    }
                }
            }
        }
        static_cast<RequestArray &>(requestQueue).InsertAt(request, 0);
        return;
    }
    unsigned int updatedStorage[sizeof(GameModeRequest) / sizeof(unsigned int)];
    GameModeRequest &updated = *new (updatedStorage) GameModeRequest;
    RequestMode(updated) = savedMode;
    RequestFiledInMode(updated) = RequestFiledInMode(request);
    RequestForce(updated) = RequestForce(request);
    updated.data = request.data;
    baseRequest = updated;
    if (baseRequest.data)
    {
        baseRequest.data->FreeContents();
        if (baseRequest.data)
        {
            delete baseRequest.data;
            baseRequest.data = 0;
        }
    }
    if (activeMode != -1 && modes[activeMode]->disablesSaving)
    {
        SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
        proxy->savingAllowed = 0;
        proxy->PublishSavingEnabled();
    }
}

// From
// src/GameModes/0x006416E0_GameModeController_HandleMessage_SetGameModeMessage.cpp
// FUNCTION: 0x006416E0
bool GameModeController::HandleMessage_SetGameModeMessage(const ::SetGameModeMessage &messageRef)
{
    SetGameMode(messageRef.gameMode, 0, 0);
    return true;
}

// From src/GameModes/0x00641700_GameModeController_ClearRequests.cpp
// The request's data released and cleared (GameModeRequest::FreeData, inlined
// here).
static __forceinline void FreeRequestData(GameModeRequest &request)
{
    if (request.data)
    {
        request.data->FreeContents();
        if (request.data)
        {
            delete request.data;
            request.data = 0;
        }
    }
}

// FUNCTION: 0x00641700
void GameModeController::ClearRequests()
{
    for (unsigned i = 0; i < static_cast<RequestArray &>(requestQueue).size(); ++i)
    {
        FreeRequestData(static_cast<RequestArray &>(requestQueue)[i]);
    }
    static_cast<RequestArray &>(requestQueue).Clear(false);
}

// From src/GameModes/0x00641780_GameModeController_Clone.cpp
// FUNCTION: 0x00641780
SmartData::SmartObject *GameModeController::Clone()
{
    return new GameModeController(*this);
}

// From
// src/GameModes/0x006417F0_GameModeController_RegisterHandler_SetGameModeMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, SetGameModeMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x006417F0;
template <> inline Handler_0x006417F0::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const SetGameModeMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_SetGameModeMessage);
}

// FUNCTION: 0x006417F0
void GameModeController::RegisterHandler_SetGameModeMessage()
{
    Handler_0x006417F0 *h = new Handler_0x006417F0();
    if ((SetGameModeMessage::GetType::s_guard & 1) == 0)
    {
        SetGameModeMessage::GetType::s_guard = SetGameModeMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetGameModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&SetGameModeMessage::s_classInfo,
                   (unsigned int)h);
}

// A game mode's number, read through an inline accessor.
static __forceinline int ModeNumberOf(const GameMode *mode)
{
    return mode->modeNumber;
}

// The switched-to mode, the mode it was requested from and the force flag,
// stored in that order.
static __forceinline void SetSwitchFields(GameModeController *self, int mode, int filed, int force)
{
    *(volatile int *)&self->currentMode = mode;
    *(volatile int *)&self->requestedFromMode = filed;
    *(volatile int *)&self->requestForce = force;
    self->clearedAtSwitch = 0;
    self->currentModeAttribute.Set(mode);
}

namespace Messages
{
void __cdecl RegisterFactories();
}

static __forceinline void RegisterControllerToken(const ECBase::ECString &name, GameModeController *controller)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    unsigned hash = Crc32Wide(name.c_str(), name.size());
    manager->SetObject(hash, controller);
    static_cast<SmartData::IAttribute &>(manager->tokens).SetMemberName(const_cast<ECBase::ECString *>(&name), hash);
}

static __forceinline void RegisterControllerMember(SmartData::IAttribute &owner, const ECBase::ECString &name,
                                                   void *member)
{
    unsigned hash = Crc32Wide(name.c_str(), name.size());
    owner.AddMember(hash, member);
    owner.SetMemberName(const_cast<ECBase::ECString *>(&name), hash);
}

// FUNCTION: 0x00641870
int GameModeController::Initialize(int startMode)
{
    SpellRimSlots::Refresh();
    Messages::RegisterFactories();
    Input::RegisterInputNames();
    Input::RegisterInputMessages();
    Input::RegisterActions();
    Input::ResetKeys();
    Input::LoadKeyBindings();
    cameraRig = new CameraRig();
    cameraRig->ClearBehaviours();
    cameraController = new CameraControllerExplore(cameraRig);
    if (modes == 0)
    {
        modes = new GameMode *[13];
        for (int i = 0; i < 13; ++i)
            modes[i] = 0;
        modes[0] = new GameModeExplore(reinterpret_cast<int>(this), cameraRig);
        modes[1] = new GameModeCombat(reinterpret_cast<int>(this), reinterpret_cast<int>(cameraRig));
        modes[2] = new GameModeDead(reinterpret_cast<int>(this), reinterpret_cast<int>(cameraRig));
        modes[4] = new GameModeDialog(reinterpret_cast<int>(this), cameraRig);
        modes[5] = new GameModeCutscene(reinterpret_cast<int>(this), cameraRig);
        modes[6] = new GameModeFlyCam(reinterpret_cast<int>(this), cameraRig);
        modes[7] = new GameModeFixed(reinterpret_cast<int>(this), reinterpret_cast<int>(cameraRig));
        modes[3] = new GameModeGUI(this, cameraRig);
        modes[8] = new GameModePregame(this, cameraRig);
        modes[9] = new GameModeLoading(reinterpret_cast<int>(this), cameraRig);
        modes[10] = new GameModeMovie(this, cameraRig);
        modes[11] = new GameModeCharGen(reinterpret_cast<int>(this), reinterpret_cast<int>(cameraRig));
        modes[12] = new GameModePartyPicker(reinterpret_cast<int>(this), cameraRig);
    }
    SetGameMode(0, 0, 0);
    SetGameMode(startMode, 0, 0);
    RegisterClass();
    RegisterControllerToken(L"GameModeController", this);
    RegisterControllerMember(*this, L"CurrentGameMode", &currentModeAttribute);
    reinterpret_cast<Stub *>(InputMapper::Get())->SetDword_0x0(reinterpret_cast<unsigned int>(this));
    return 1;
}

// FUNCTION: 0x00641D30
void GameModeController::SwitchMode()
{
    // Aligned word storage preserves the stack layout of the request's scalar
    // fields.
    unsigned int requestStorage[sizeof(GameModeRequest) / sizeof(unsigned int)];
    GameModeRequest &request = *new (requestStorage) GameModeRequest;
    InitializeRequest(request);
    GameModeData *piVar12;
    bool a = false, b = false;
    const int none = -1;
    if (!TakeRequest(&request, &a, &b))
    {
        return;
    }
    unsigned iVar13 = RequestMode(request);
    if (currentModeObject != 0)
    {
        previousMode = ModeNumberOf(currentModeObject);
        currentModeObject->Leave(iVar13);
        if (!b && !reinterpret_cast<Stub *>(&requestQueue)->VectorEmpty_Shift4())
        {
            unsigned int nextStorage[sizeof(GameModeRequest) / sizeof(unsigned int)];
            GameModeRequest &req2 = *new (nextStorage) GameModeRequest;
            InitializeRequest(req2);
            if (TakeRequest(&req2, &a, &b))
            {
                request.FreeData();
                RequestFiledInMode(request) = RequestFiledInMode(req2);
                RequestForce(request) = RequestForce(req2);
                iVar13 = RequestMode(req2);
                piVar12 = req2.data;
            }
            else
                piVar12 = request.data;
        }
        else
            piVar12 = request.data;
    }
    else
    {
        previousMode = none;
        piVar12 = request.data;
    }
    Stub::ReturnFalse();
    SetSwitchFields(this, iVar13, RequestFiledInMode(request), RequestForce(request));
    if (iVar13 == -1)
    {
        if (piVar12 != 0)
        {
            piVar12->FreeContents();
            delete piVar12;
        }
        currentModeObject = 0;
    }
    else
    {
        currentModeObject = modes[iVar13];
        cameraRig->ClearBehaviours();
        currentModeObject->Enter();
        if (iVar13 == 9)
        {
            if (currentModeObject->GetLoadKind() != 3)
            {
                ClearRequests();
            }
        }
        else if (iVar13 == 8)
        {
            ClearRequests();
        }
    }
    if (!b)
    {
        RequestForce(baseRequest) = 0;
    }
    g_clientExoApp->guiSystem->OnGameModeChanged();
    CCModule *module = g_clientExoApp->GetModule();
    CDataArrays *ev = 0;
    if (module != 0)
    {
        CScriptEvent *p = new CScriptEvent();
        ev = p;
        p->type = 0x3c;
        p->creator = module->CGameObject_data.Get();
        ev->SetObject(0, module->CGameObject_data.Get());
        ev->SetInteger(0, iVar13);
        ev->SetInteger(1, previousMode);
        g_clientExoApp->aiMaster->DeliverNow(module->CGameObject_data.Get(), module->CGameObject_data.Get(), 10, ev);
    }
    Stub::ReturnFalse();
}

// From src/GameModes/0x00641F90_GameModeController_Update.cpp
// FUNCTION: 0x00641F90
void GameModeController::Update(float dt)
{
    ((Stub *)this)->NoOp();
    SwitchMode();
    GameMode *mode = currentModeObject;
    if (mode != 0)
    {
        if (mode->RunsWorld())
        {
            ClientAIMaster *ai = g_clientExoApp->clientAIMaster;
            if (ai != 0)
            {
                ai->Update();
                g_clientExoApp->aiMaster->UpdateObjects();
            }
        }
    }
    mode = currentModeObject;
    if (mode != 0)
    {
        mode->Update(dt);
    }
    roofFade.Advance(dt);
    roofFadeValueCopy = roofFade.current;
}

// From src/GameModes/0x00642010_GameModeController_Shutdown.cpp
// FUNCTION: 0x00642010
void GameModeController::Shutdown()
{
    GameMode *m = currentModeObject;
    if (m != 0)
    {
        previousMode = m->modeNumber;
        m->Leave(-1);
    }
    ClearRequests();
    SetGameMode(-1, 0, 0);
    SwitchMode();
}

// From
// src/GameModes/0x00642050_GameModeController_HandleMessage_TakeScreenshotMessage.cpp
namespace ECFileAccess
{
bool __cdecl CreateDirectory(const ECBase::ECString &, bool);
}

extern Eclipse::IGraphicsInternal *g_graphics;
extern const ECBase::ECString DAT_00C3478C;

static __forceinline ECBase::ECString &AsECString(const ECBase::ECString &s)
{
    return const_cast<ECBase::ECString &>(s);
}

static __forceinline void SetLocalized(ECFileAccess::ImageTextInfo *info, const LocString &value,
                                       const ECBase::ECString &key)
{
    ECBase::ECString &dest = info->entries[key];
    dest = *const_cast<LocString &>(value).GetText();
}

static __forceinline void SetText(ECFileAccess::ImageTextInfo *info, const ECBase::ECString &value,
                                  const ECBase::ECString &key)
{
    info->entries[key] = value;
}

static __forceinline const ECBase::ECString &FindAlias(const ECBase::ECString &key)
{
    return ECFileAccess::Aliases::Get()->Find(key);
}

// FUNCTION: 0x00642050
bool GameModeController::HandleMessage_TakeScreenshotMessage(const TakeScreenshotMessage &msg)
{
    unsigned event = 0;
    ECBase::ECString path(FindAlias(L"SCREENSHOTS_USER"));
    if (AsECString(msg.screenshotType) == *LocString(0x615f3).GetText() ||
        AsECString(msg.screenshotType) == *LocString(0x61bbc).GetText())
        path = FindAlias(L"SCREENSHOTS_STORY");
    else if (AsECString(msg.screenshotType) == *LocString(0x615f2).GetText() ||
             AsECString(msg.screenshotType) == *LocString(0x61bbb).GetText())
        path = FindAlias(L"SCREENSHOTS_ACHIEVEMENT");
    ECFileAccess::CreateDirectory(path, true);
    ECBase::ECString prefix(s_screenshotPrefix), hero("---"), heroClass(L""), folder;
    if (g_clientExoApp && g_clientExoApp->GetParty() && g_clientExoApp->saveGame)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
        if (creature)
        {
            hero = *creature->nameAttribute.GetValueAddress()->GetText();
            if (creature->stats.Get())
                ECBase::ECString::Format(&heroClass, L"%d", creature->stats.Get()->GetClass());
        }
        SaveGame *saveGame = g_clientExoApp->saveGame;
        folder = saveGame->characterFolderName;
        if (AsECString(msg.storyEventIdText).size())
        {
            const int id = AsECString(msg.storyEventIdText).WideToLong();
            if (id != 0)
            {
                event = AsECString(msg.storyEventIdText).WideToLong();
                if (event > 0 && folder.size())
                    prefix = folder;
            }
        }
    }
    SYSTEMTIME t;
    GetLocalTime(&t);
    ECBase::ECString full, filename;
    if (event > 0)
        ECBase::ECString::Format(&filename, L"%ls_%d%ls", prefix.c_str(), event, DAT_00C3478C.c_str());
    else
        ECBase::ECString::Format(&filename, L"%ls%04d%02d%02d%02d%02d%02d%03d%ls", prefix.c_str(), t.wYear, t.wMonth,
                                 t.wDay, t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, DAT_00C3478C.c_str());
    ECBase::ECString::Format(&full, L"%ls%ls", path.c_str(), filename.c_str());
    ECBase::ECString date;
    __time64_t time;
    _time64(&time);
    DateTimeLocalization::FormatDate(time, &date);
    ECBase::ECString type(AsECString(msg.screenshotType).empty() ? *LocString(0x615f4).GetText()
                                                                 : AsECString(msg.screenshotType));
    float aspect = 0;
    if (g_graphics)
    {
        Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
        if (scene)
        {
            Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(scene->GetCamera());
            if (camera)
                aspect = camera->GetAspectRatio();
        }
    }
    ECFileAccess::ImageTextInfo *info = new ECFileAccess::ImageTextInfo(ECBase::ECString());
    info->entries[L"Hero"] = hero;
    info->entries[L"Date"] = date;
    info->entries[L"Type"] = type;
    SetLocalized(info, LocString(0x5d925), L"Status");
    info->entries[L"Description"] = AsECString(msg.description);
    info->entries[L"Title"] = AsECString(msg.title);
    info->entries[L"HeroClassID"] = heroClass;
    SetText(info, ECBase::ECString(aspect, (const wchar_t *)0), L"Aspect");
    Renderer::ShaderParameter param(full, 4, 0, Renderer::ShaderParameter::Vec4I(), (int)info,
                                    AsECString(msg.screenshotType).size() != 0, -1);
    g_graphics->RequestScreenshot(&param, msg.hideInterface, msg.hideInterface);
    SaveGame *save;
    if (event > 0 && g_clientExoApp && (save = g_clientExoApp->saveGame))
        save->ForScript_LogStoryEvent(AsECString(msg.storyEventIdText).WideToLong(), &filename);
    return true;
}

// From
// src/GameModes/0x00642A50_GameModeController_RegisterHandler_TakeScreenshotMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, TakeScreenshotMessage,
                                                        &GameModeController::HandleMessage>
    Handler_0x00642A50;
template <> inline Handler_0x00642A50::MemberFunctionMessageHandler()
{
    typedef bool (GameModeController::*Callback)(const TakeScreenshotMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) =
        reinterpret_cast<Callback>(&GameModeController::HandleMessage_TakeScreenshotMessage);
}

// FUNCTION: 0x00642A50
void GameModeController::RegisterHandler_TakeScreenshotMessage()
{
    Handler_0x00642A50 *h = new Handler_0x00642A50();
    if ((TakeScreenshotMessage::GetType::s_guard & 1) == 0)
    {
        TakeScreenshotMessage::GetType::s_guard = TakeScreenshotMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        TakeScreenshotMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register((unsigned int *)StaticClassInfo(), (unsigned int *)&TakeScreenshotMessage::s_classInfo,
                   (unsigned int)h);
}

// From src/GameModes/0x00642AD0_GameModeController_RegisterMessageHandlers.cpp
// FUNCTION: 0x00642AD0
void GameModeController::RegisterMessageHandlers()
{
    GameModeController *self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_GameMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_ShutDownToStartMenuMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_GUIMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_SetGameModeMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_TakeScreenshotMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_OpenConsoleMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_PauseMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_UnpauseMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_UserTogglePauseMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_SaveGameMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_LoadGameMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (GameModeController *)MessageRegistry::Get();
    self->RegisterHandler_RawInputMessage();
}

// From src/GameModes/0x00642B80_GameModeController_RegisterClass.cpp
#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x00642B80
int GameModeController::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        GameModeController::RegisterMessageHandlers();
    }
}
#pragma warning(pop)

// FUNCTION: 0x00694990
void *GetControlledCreature()
{
    return g_clientExoApp->GetControlledCreature();
}

// From src/GameModes/0x006949C0_GameModeController_RequestCameraReset.cpp
// FUNCTION: 0x006949C0
void __fastcall GameModeController::RequestCameraReset(GameMode *)
{
    g_clientExoApp->gameModeController->cameraController->resetPending = true;
}
