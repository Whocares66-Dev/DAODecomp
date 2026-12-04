// The original translation unit of the object 0x00717BA0..0x00717BC0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GameModeGUI.h"
#include "AIMaster.h"
#include "CScriptEvent.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCModule.h"
#include "GUI/GUICharacterRecord.h"
#include "GUI/GUICharGen.h"
#include "HideFullScreenGUIMessage.h"
#include "InputModes.h"
#include "LodManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "SmartData/TokenManager.h"
#include "TutorialControl.h"
#include "WorldMap.h"
#include "CClientExoApp.h"
#include "GiftItemMessage.h"
#include "CCParty.h"
#include "MessageRegistry.h"
#include "FindAbilityChainsMessage.h"
#include "Messages/Message.h"
#include "Messages/GameMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "AreaTransitionMessage.h"
#include "ExitToStartMenuMessage.h"
#include "GameModeCharGen.h"
#include "PerformAbilityMessage.h"
#include "ShowAllGuiLabelsMessage.h"
#include "ShowPartyPickerMessage.h"
#include "GameModeController.h"
#include "GUI/DragonAgeGUISystem.h"

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, FindAbilityChainsMessage,
                                                        &GameModeGUI::HandleMessage>
    GuiFindAbilityChainsHandler;

template <> inline GuiFindAbilityChainsHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeGUI::HandleMessage_FindAbilityChainsMessage);
}

extern LodManager g_lodManager;

static __forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Activate(&slot, name);
}

static __forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Deactivate(&slot, name);
}

static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    manager->ClearObject(manager->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

template <class T> static __forceinline void RegisterMessageText(const ECBase::ECString &name)
{
    MessageFactoryRegistry::Get()->RegisterText<T>(name);
}

#include "GameMode.h"
#include "GameModeData.h"
#include "GameModeFlyCam.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "NextPageMessage.h"
#include "Messages/Private/MessageHandler.h"
#include "PrevPageMessage.h"
#include "CameraRig.h"
#include "GameModeDialog.h"
#include "GameModeExplore.h"
#include "PlayerSteering.h"
#include <windows.h>
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "Input.h"
#include "SaveLoadProxy.h"
#include "CAmbientDialogManager.h"
#include "Eclipse/IPlatform.h"
#undef GameModeData

void *GetControlledCreature();

extern Eclipse::IGraphicsInternal *g_graphics;

extern const float g_cameraFarClipDistance;

class GameModeController;

class CameraRig;

extern CClientExoApp *g_clientExoApp;

static __forceinline void SetCursorText(IGUISystem *gui, const ECBase::ECString &text)
{
    gui->SetCursor(const_cast<ECBase::ECString *>(&text));
}

static __forceinline int GetLastAxisX(const GameMode *mode)
{
    return mode->lastAxis.x;
}

static __forceinline int GetLastAxisY(const GameMode *mode)
{
    return mode->lastAxis.y;
}

// the exe calls the import thunk 0x0041E870 directly (no dllimport)
extern "C" DWORD __stdcall GetTickCount();

static __forceinline Eclipse::IPlatform *GetPlatform(EclipseGame *game)
{
    return game->platform;
}

static __forceinline void SetPlatformCursor(const ECBase::ECString &name)
{
    GetPlatform(EclipseGame::Get())->SetCursorByName(const_cast<ECBase::ECString *>(&name));
}

#undef CreateDirectory
#include <time.h>
#include <new>
#include "ECMemory/ECMemory.h"
#include "Console/Console.h"
#include "InputMapper.h"
#include "SpellRimSlots.h"
#include "GameModeCombat.h"
#include "GameModeDead.h"
#include "GameModeCutscene.h"
#include "GameModeFixed.h"
#include "GameModePregame.h"
#include "GameModeLoading.h"
#include "GameModeMovie.h"
#include "GameModePartyPicker.h"
#include "IGUISystem.h"
#include "ClientAIMaster.h"
#include "Math/SineFade.h"
#include "ShutDownToStartMenuMessage.h"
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
#include "CCArea.h"
#include "CCPlaceable.h"
#include "ECBase/ECDynArray.h"
#include "Eclipse/GroupedInputMappings.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/ImageTextInfo.h"
#include "LocString.h"
#include "SaveGame.h"
#include "DateTimeLocalization.h"
#include "Renderer/ShaderParameter.h"

bool IsLogSuppressed();

// The request queue as the engine array it is used as (the header declares the
// std::vector it derives from).
typedef ECBase::ECDynArray<GameModeRequest> RequestArray;

// Out of line in the exe: the queue's sized constructor (the constructor) and
// its release (the destructor).
template __declspec(noinline) std::vector<GameModeRequest>::vector(size_type count);

template __declspec(noinline) std::vector<GameModeRequest>::~vector();

static __forceinline void PushInputMode(const ECBase::ECString &name)
{
    InputModes::Get()->Push(&name);
}

extern const unsigned short DAT_00AF02C0;

typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, Messages::GameMessage,
                                                        &GameModeController::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeController::HandleMessage_GameMessage);
}

static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    SmartData::IAttribute *tokens = &manager->tokens;
    manager->ClearObject(tokens->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

// FUNCTION: 0x00717BA0
void GameModeGUI::SetFinished()
{
    closeSceneCompletely.Set(true);
}
