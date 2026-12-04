// The original translation unit of the object 0x0063FE70..0x0063FE90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

bool IsLogSuppressed();

// The request queue as the engine array it is used as (the header declares the
// std::vector it derives from).
typedef ECBase::ECDynArray<GameModeRequest> RequestArray;

// Out of line in the exe: the queue's sized constructor (the constructor) and
// its release (the destructor).
template __declspec(noinline) std::vector<GameModeRequest>::vector(size_type count);

template __declspec(noinline) std::vector<GameModeRequest>::~vector();

extern CClientExoApp *g_clientExoApp; // 0x00C327EC

static __forceinline void PushInputMode(const ECBase::ECString &name)
{
    InputModes::Get()->Push(&name);
}

extern const unsigned short DAT_00AF02C0;

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeController, Messages::GameMessage,
                                                        &GameModeController::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeController::HandleMessage_GameMessage);
}

// From
// src/GameModes/0x0063FE70_GameModeController_HandleMessage_RawInputMessage.cpp
// FUNCTION: 0x0063FE70
void GameModeController::HandleMessage_RawInputMessage(void *msg)
{
    Messages::Send(static_cast<Messages::Message *>(msg), Eclipse::GroupedInputMappings::Get());
}
