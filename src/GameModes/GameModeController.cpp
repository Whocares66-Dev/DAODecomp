// The original translation unit of the object 0x0063FE70..0x00642BA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define FADE_MAX(x) ((x) > 0.0f ? (x) : 0.0f)
#define FADE_MIN(x) ((x) < 1.0f ? (x) : 1.0f)

#include "PCH/GamePCH.h"
#include <windows.h>
#include "MapWithDescriptor.h"
#undef CreateDirectory
#include <time.h>
#include <new>
#include "GameModeController.h"
#include "Orders.h"
#include "GameModeLoadingData.h"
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
#include "Diagnostics.h"
#include "CCObject.h"
#include "CDataArrays.h"
#include "World.h"
#include "GameModeRequest.h"
#include "Game/ScriptConstants.h"

Messages::ClassInfo GameModeController::s_classInfo = {-1, 0};
Messages::ClassInfo TakeScreenshotMessage::s_classInfo = {-1, 0};

// FUNCTION: 0x00AD0A50 `dynamic initializer for 'DAT_00c34690''
// FUNCTION: 0x00AD6CB0 `dynamic atexit destructor for 'DAT_00c34690''
MapWithDescriptor DAT_00c34690((LocString()));
// FUNCTION: 0x00AD0A80 `dynamic initializer for 'DAT_00c346c8''
// FUNCTION: 0x00AD6CC0 `dynamic atexit destructor for 'DAT_00c346c8''
MapWithDescriptor DAT_00c346c8((LocString()));
// FUNCTION: 0x00AD0AB0 `dynamic initializer for 'DAT_00c34700''
// FUNCTION: 0x00AD6CD0 `dynamic atexit destructor for 'DAT_00c34700''
MapWithDescriptor DAT_00c34700((LocString()));
// FUNCTION: 0x00AD0AE0 `dynamic initializer for 'DAT_00c34738''
// FUNCTION: 0x00AD6CE0 `dynamic atexit destructor for 'DAT_00c34738''
MapWithDescriptor DAT_00c34738((LocString()));

// FUNCTION: 0x00AD0B10 `dynamic initializer for 'GameModeController::s_screenshotPrefix''
// FUNCTION: 0x00AD6C90 `dynamic atexit destructor for 'GameModeController::s_screenshotPrefix''
ECBase::ECString GameModeController::s_screenshotPrefix(L"Screenshot");

// FUNCTION: 0x00AD0B30 `dynamic initializer for 'g_screenshotJpgExtension''
// FUNCTION: 0x00AD6CA0 `dynamic atexit destructor for 'g_screenshotJpgExtension''
extern const ECBase::ECString g_screenshotJpgExtension(L".jpg");

// The exe folds this trivial body with Stub::NoOp (0x005BDCF0).
void TakeScreenshotMessage::vf0C()
{
}

extern CClientExoApp *g_clientExoApp; // 0x00C327EC

extern const unsigned short DAT_00AF02C0;

extern Eclipse::IGraphicsInternal *g_graphics;

// From src/GameModes/0x0063FE70_GameModeController_HandleMessage_RawInputMessage.cpp
// FUNCTION: 0x0063FE70
bool GameModeController::HandleMessage(const RawInputMessage &msg)
{
    return Messages::Send(&msg, Eclipse::GroupedInputMappings::Get());
}

// From src/Messaging/0x0063FE90_UserTogglePauseMessage_GetType.cpp
// FUNCTION: 0x0063FE90
Messages::ClassInfo *UserTogglePauseMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/Messaging/0x0063FED0_ShutDownToStartMenuMessage_GetType.cpp
// FUNCTION: 0x0063FED0
Messages::ClassInfo *ShutDownToStartMenuMessage::GetType() const
{
    return StaticClassInfo();
}

// From src/GameModes/0x0063FF10_GameModeRequest_FreeData.cpp
// FUNCTION: 0x0063FF10
inline void GameModeRequest::FreeData()
{
    if (data)
    {
        data->FreeContents();
        if (data)
        {
            delete data;
            data = 0;
        }
    }
}

// Keep the COMDAT out of line so callers use the executable's register
// convention.
// FUNCTION: 0x0063FF40
inline Messages::ClassInfo *GameModeController::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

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
    ::operator delete(modes);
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
    return currentMode == ScriptConst::GM_LOADING;
}

// From
// src/GameModes/0x00640080_GameModeController_HandleMessage_GameMessage.cpp
// FUNCTION: 0x00640080
bool GameModeController::HandleMessage(const ::Messages::GameMessage &messageRef)
{
    const Messages::Message *msg = &messageRef;
    IGUISystem *gui = g_clientExoApp->guiSystem;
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

// Folded with the GameModeGUI and GameModeCharGen ExitToStartMenuMessage handlers.
// FUNCTION: 0x006400C0
bool GameModeController::HandleMessage(const ::ShutDownToStartMenuMessage &)
{
    g_clientExoApp->ReturnToStartMenu(0);
    return true;
}

// From src/GameModes/0x006400E0_GameModeController_HandleMessage_GUIMessage.cpp
// FUNCTION: 0x006400E0
bool GameModeController::HandleMessage(const ::GUI::GUIMessage &message)
{
    IGUISystem *gui = g_clientExoApp->guiSystem;
    return Messages::Send(&message, gui);
}

// From
// src/GameModes/0x00640100_GameModeController_HandleMessage_PauseMessage.cpp
// FUNCTION: 0x00640100
bool GameModeController::HandleMessage(const ::PauseMessage &message)
{
    g_clientExoApp->SetPaused(true, false);
    return true;
}

// From
// src/GameModes/0x00640120_GameModeController_HandleMessage_UnpauseMessage.cpp
// FUNCTION: 0x00640120
bool GameModeController::HandleMessage(const ::UnpauseMessage &message)
{
    g_clientExoApp->SetPaused(0, 0);
    return true;
}

// From
// src/GameModes/0x00640140_GameModeController_HandleMessage_LoadGameMessage.cpp
// FUNCTION: 0x00640140
bool GameModeController::HandleMessage(const ::LoadGameMessage &message)
{
    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    return Messages::Send(&message, proxy);
}

// identical body: folded with the handler above (0x00640140)
bool GameModeController::HandleMessage(const ::SaveGameMessage &message)
{
    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    return Messages::Send(&message, proxy);
}

// From
// src/GameModes/0x00640160_GameModeController_HandleMessage_SelectNextCharacterMessage.cpp
// FUNCTION: 0x00640160
bool GameModeController::HandleMessage(const ::SelectNextCharacterMessage &message)
{
    bool handled = Messages::Send(&message, currentModeObject);
    if (handled || currentModeObject == 0)
    {
        return handled;
    }
    return Messages::Send(&message, g_clientExoApp->GetGUISystem());
}

// identical body: folded with the handler above (0x00640160)
bool GameModeController::HandleMessage(const ::SelectPreviousCharacterMessage &message)
{
    bool handled = Messages::Send(&message, currentModeObject);
    if (handled || currentModeObject == 0)
    {
        return handled;
    }
    return Messages::Send(&message, g_clientExoApp->GetGUISystem());
}

// From
// src/GameModes/0x006401A0_GameModeController_HandleMessage_OpenConsoleMessage.cpp
// FUNCTION: 0x006401A0
bool GameModeController::HandleMessage(const OpenConsoleMessage &message)
{
    if (GetEclipseGame() != 0)
    {
        if (GetEclipseGame()->IsConsoleEnabled() == false)
        {
            return true;
        }
    }
    {
        PushInputMode(L"Console");
    }
    EclipseGame::Get()->consoleActive = true;
    Console::Console::Get()->OnCharacter(DAT_00AF02C0);
    return true;
}

// From src/GameModes/0x00640250_GameModeController_SetRoofFade.cpp
// Starts the roof fade from a value towards target (inlined start of the eased
// value).
static inline void StartRoofFade(Math::SineFade &fade, const float &from, float target, float length)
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
void GameModeController::SetRoofFade(bool fadeOut, float length, bool flag)
{
    if (fadeOut)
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

// From src/Game/0x00640310_CCObject_GetNameText.cpp
// FUNCTION: 0x00640310
ECBase::ECString *CCObject::GetNameText()
{
    return nameAttribute.GetValueAddress()->GetText();
}

// FUNCTION: 0x00640330 ECBase::ECDynArray<GameModeRequest>::IsEmpty

// From src/GameModes/0x00640360_GameModeController_HasLoadingRequest.cpp
// FUNCTION: 0x00640360
bool GameModeController::HasLoadingRequest()
{
    bool result = false;
    for (unsigned i = 0; i < requestQueue.size(); ++i)
    {
        if (requestQueue[i].mode == ScriptConst::GM_LOADING)
            result = true;
    }
    return result;
}

// From
// src/GameModes/0x006403C0_GameModeController_HandleMessage_UserTogglePauseMessage.cpp
// FUNCTION: 0x006403C0
bool GameModeController::HandleMessage(const UserTogglePauseMessage &msg)
{
    CClientExoApp *app = g_clientExoApp;
    app->SetPaused(!app->pausedFlag.Get(), true);
    return true;
}

// From src/GameModes/0x006403F0_GameModeController_ShowRoofsForScene.cpp
// Sets the roof fade to a value at once (a zero-length start).
static inline void SetRoofFadeNow(Math::SineFade &fade, float value)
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
    if (mode == ScriptConst::GM_DIALOG || mode == ScriptConst::GM_CUTSCENE)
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

// From src/GameModes/0x00640B50_GameModeController_GameModeController.cpp
// FUNCTION: 0x00640B50
GameModeController::~GameModeController()
{
    if (orders != 0)
    {
        delete orders;
        orders = 0;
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

// FUNCTION: 0x00640C30 [thunk]:GameModeController::`vector deleting destructor'

// FUNCTION: 0x00640C40 [thunk]:GameModeController::`vector deleting destructor'

// FUNCTION: 0x00640C50 [thunk]:GameModeController::`vector deleting destructor'

// From src/GameModes/0x00640C60_GameModeController_TakeRequest.cpp
// FUNCTION: 0x00640C60
bool GameModeController::TakeRequest(GameModeRequest *out, bool *taken, bool *fromQueue)
{
    do
    {
        *taken = false;
        *fromQueue = false;
        while (currentModeObject == 0 || currentModeObject->IsBaseMode() || currentModeObject->IsFinished() ||
               (currentModeObject->IsInterruptible() && !requestQueue.IsEmpty()))
        {
            ECBase::ECDynArray<GameModeRequest> &queue = requestQueue;
            *fromQueue = !queue.IsEmpty();
            if (*fromQueue)
            {
                *out = queue.Back();
                if (queue.InlineSize() != 0)
                {
                    queue.RawLastRef() = queue.RawLastRef() - 1;
                }
            }
            else
            {
                *out = baseRequest;
            }
            if (out->force != 0 || currentMode != out->mode)
            {
                *taken = true;
                break;
            }
            if (!*fromQueue)
                break;
            out->FreeData();
        }
        if (!*taken)
            goto fail;

        bool accepted = true;
        if (out->mode == ScriptConst::GM_INVALID)
        {
            out->FreeData();
            return true;
        }
        if (modes[out->mode]->TakesData())
        {
            if (out->data == 0)
                goto fail;
            accepted = modes[out->mode]->AcceptData(out->data);
            if (!*fromQueue)
                accepted = true;
        }
        if (out->data != 0)
        {
            delete out->data;
            out->data = 0;
        }
        if (accepted)
            return true;
    } while (true);
fail:
    return false;
}

// FUNCTION: 0x00640E40 GameModeController::`scalar deleting destructor'

// FUNCTION: 0x00640FF0 ECBase::ECDynArray<GameModeRequest>::ECDynArray
// FUNCTION: 0x00641050
GameModeController::GameModeController(const GameModeController &other)
    : SmartData::SmartObject(other), modes(other.modes), cameraRig(other.cameraRig),
      cameraController(other.cameraController), currentModeAttribute(other.currentModeAttribute),
      currentModeObject(other.currentModeObject), currentMode(other.currentMode),
      requestedFromMode(other.requestedFromMode), requestForce(other.requestForce),
      clearedAtSwitch(other.clearedAtSwitch), previousMode(other.previousMode), baseRequest(other.baseRequest),
      requestQueue(other.requestQueue), orders(other.orders), roofFade(other.roofFade)
{
    // The copy includes the three bytes of padding after roofFadeFlag.
    memcpy(&roofFadeValueCopy, &other.roofFadeValueCopy, 8);
}

// FUNCTION: 0x006411A0 ECBase::ECDynArray<GameModeRequest>::ECDynArray
// FUNCTION: 0x00641220 ECBase::ECDynArray<GameModeRequest>::InsertAt

// FUNCTION: 0x00641370
GameModeController::GameModeController()
    : SmartData::SmartObject(), modes(0), cameraRig(0), cameraController(0), currentModeAttribute(-1),
      currentModeObject(0), currentMode(ScriptConst::GM_INVALID), requestedFromMode(ScriptConst::GM_INVALID),
      requestForce(0), clearedAtSwitch(0), previousMode(ScriptConst::GM_INVALID), orders(new Orders)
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

// FUNCTION: 0x006414A0
void GameModeController::SetGameMode(int mode, int force, GameModeData *data)
{
    GameModeRequest request;
    request.mode = mode;
    request.filedInMode = GetGameMode();
    request.force = force;
    request.data = data;
    if (mode != ScriptConst::GM_INVALID && !modes[mode]->IsBaseMode())
    {
        if (mode == ScriptConst::GM_LOADING)
        {
            int type = data->vf14()->kind4;
            if (type == 4 || type == 5 || type == 7)
            {
                unsigned count = requestQueue.size();
                for (unsigned i = 0; i < count; ++i)
                {
                    if (requestQueue[i].mode == ScriptConst::GM_LOADING)
                    {
                        int queuedType = requestQueue[i].data->vf14()->kind4;
                        if (queuedType == 4 || queuedType == 5 || queuedType == 7)
                        {
                            requestQueue[i].FreeData();
                            requestQueue[i] = request;
                            return;
                        }
                    }
                }
            }
        }
        requestQueue.InsertAt(request, 0);
        return;
    }
    baseRequest = request;
    baseRequest.FreeData();
    if (mode != ScriptConst::GM_INVALID && modes[mode]->disablesSaving)
    {
        SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
        proxy->savingAllowed = 0;
        proxy->PublishSavingEnabled();
    }
}

// From
// src/GameModes/0x006416E0_GameModeController_HandleMessage_SetGameModeMessage.cpp
// FUNCTION: 0x006416E0
bool GameModeController::HandleMessage(const ::SetGameModeMessage &messageRef)
{
    SetGameMode(messageRef.gameMode, 0, 0);
    return true;
}

// FUNCTION: 0x00641700
void GameModeController::ClearRequests()
{
    for (unsigned i = 0; i < requestQueue.size(); ++i)
    {
        requestQueue[i].FreeData();
    }
    requestQueue.Clear(false);
}

// From src/GameModes/0x00641780_GameModeController_Clone.cpp
// FUNCTION: 0x00641780
SmartData::SmartObject *GameModeController::Clone()
{
    return new GameModeController(*this);
}

// The switched-to mode, the mode it was requested from and the force flag,
// stored in that order.
static inline void SetSwitchFields(GameModeController *self, int mode, int filed, int force)
{
    self->currentMode = mode;
    *(volatile int *)&self->requestedFromMode = filed;
    *(volatile int *)&self->requestForce = force;
    self->clearedAtSwitch = 0;
    self->currentModeAttribute.Set(mode);
}

namespace Messages
{
void __cdecl RegisterFactories();

}

static inline void RegisterControllerToken(const ECBase::ECString &name, GameModeController *controller)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    unsigned hash = Crc32Wide(name.c_str(), name.size());
    manager->SetObject(hash, controller);
    manager->tokens.SetMemberName(&name, hash);
}

static inline void RegisterControllerMember(SmartData::IAttribute &owner, const ECBase::ECString &name,
                                                   SmartData::IAttribute *member)
{
    unsigned hash = Crc32Wide(name.c_str(), name.size());
    owner.AddMember(hash, member);
    owner.SetMemberName(&name, hash);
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
        modes[ScriptConst::GM_EXPLORE] = new GameModeExplore(this, cameraRig);
        modes[ScriptConst::GM_COMBAT] = new GameModeCombat(this, cameraRig);
        modes[ScriptConst::GM_DEAD] = new GameModeDead(this, cameraRig);
        modes[ScriptConst::GM_DIALOG] = new GameModeDialog(this, cameraRig);
        modes[ScriptConst::GM_CUTSCENE] = new GameModeCutscene(this, cameraRig);
        modes[ScriptConst::GM_FLYCAM] = new GameModeFlyCam(this, cameraRig);
        modes[ScriptConst::GM_FIXED] = new GameModeFixed(this, cameraRig);
        modes[ScriptConst::GM_GUI] = new GameModeGUI(this, cameraRig);
        modes[ScriptConst::GM_PREGAME] = new GameModePregame(this, cameraRig);
        modes[ScriptConst::GM_LOADING] = new GameModeLoading(this, cameraRig);
        modes[ScriptConst::GM_MOVIE] = new GameModeMovie(this, cameraRig);
        modes[ScriptConst::GM_CHARGEN] = new GameModeCharGen(this, cameraRig);
        modes[ScriptConst::GM_PARTYPICKER] = new GameModePartyPicker(this, cameraRig);
    }
    SetGameMode(ScriptConst::GM_EXPLORE, 0, 0);
    SetGameMode(startMode, 0, 0);
    RegisterClass();
    RegisterControllerToken(L"GameModeController", this);
    RegisterControllerMember(*this, L"CurrentGameMode", &currentModeAttribute);
    InputMapper::Get()->SetReceiver(this);
    return 1;
}

// FUNCTION: 0x00641D30
void GameModeController::SwitchMode()
{
    GameModeRequest request;
    bool taken = false, fromQueue = false;
    if (!TakeRequest(&request, &taken, &fromQueue))
    {
        return;
    }
    int nextMode = request.mode;
    GameModeData *nextData;
    if (currentModeObject != 0)
    {
        const int oldMode = currentModeObject->modeNumber;
        previousMode = oldMode;
        currentModeObject->Leave(nextMode);
        if (!fromQueue && !requestQueue.IsEmpty())
        {
            GameModeRequest queuedRequest;
            if (TakeRequest(&queuedRequest, &taken, &fromQueue))
            {
                request.FreeData();
                request.filedInMode = queuedRequest.filedInMode;
                request.force = queuedRequest.force;
                nextMode = queuedRequest.mode;
                nextData = queuedRequest.data;
            }
            else
                nextData = request.data;
        }
        else
            nextData = request.data;
    }
    else
    {
        previousMode = ScriptConst::GM_INVALID;
        nextData = request.data;
    }
    IsLogSuppressed();
    SetSwitchFields(this, nextMode, request.filedInMode, request.force);
    if (nextMode == ScriptConst::GM_INVALID)
    {
        if (nextData != 0)
        {
            nextData->FreeContents();
            delete nextData;
        }
        currentModeObject = 0;
    }
    else
    {
        currentModeObject = modes[nextMode];
        cameraRig->ClearBehaviours();
        currentModeObject->Enter();
        if (nextMode == ScriptConst::GM_LOADING)
        {
            if (currentModeObject->GetLoadKind() != 3)
            {
                ClearRequests();
            }
        }
        else if (nextMode == ScriptConst::GM_PREGAME)
        {
            ClearRequests();
        }
    }
    if (!fromQueue)
    {
        baseRequest.force = 0;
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
        ev->SetInteger(0, nextMode);
        ev->SetInteger(1, previousMode);
        g_clientExoApp->aiMaster->DeliverNow(module->CGameObject_data.Get(), module->CGameObject_data.Get(), 10, ev);
    }
    IsLogSuppressed();
}

// From src/GameModes/0x00641F90_GameModeController_Update.cpp
// FUNCTION: 0x00641F90
void GameModeController::Update(float dt)
{
    PreUpdate();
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

namespace ECFileAccess
{
bool __cdecl CreateDirectory(const ECBase::ECString &, bool);

}

static inline void SetLocalized(ECFileAccess::ImageTextInfo *info, const LocString &value,
                                       const ECBase::ECString &key)
{
    ECBase::ECString &dest = info->map[key];
    dest = *const_cast<LocString &>(value).GetText();
}

static inline void SetText(ECFileAccess::ImageTextInfo *info, const ECBase::ECString &value,
                                  const ECBase::ECString &key)
{
    info->map[key] = value;
}

// FUNCTION: 0x00642050
bool GameModeController::HandleMessage(const TakeScreenshotMessage &msg)
{
    unsigned event = 0;
    ECBase::ECString path(FindAlias(L"SCREENSHOTS_USER"));
    if (msg.screenshotType == *LocString(0x615f3).GetText() || msg.screenshotType == *LocString(0x61bbc).GetText())
        path = FindAlias(L"SCREENSHOTS_STORY");
    else if (msg.screenshotType == *LocString(0x615f2).GetText() || msg.screenshotType == *LocString(0x61bbb).GetText())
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
        if (msg.storyEventIdText.size())
        {
            const int id = msg.storyEventIdText.WideToLong();
            if (id != 0)
            {
                event = msg.storyEventIdText.WideToLong();
                if (event > 0 && folder.size())
                    prefix = folder;
            }
        }
    }
    SYSTEMTIME t;
    GetLocalTime(&t);
    ECBase::ECString full, filename;
    if (event > 0)
        ECBase::ECString::Format(&filename, L"%ls_%d%ls", prefix.c_str(), event, g_screenshotJpgExtension.c_str());
    else
        ECBase::ECString::Format(&filename, L"%ls%04d%02d%02d%02d%02d%02d%03d%ls", prefix.c_str(), t.wYear, t.wMonth,
                                 t.wDay, t.wHour, t.wMinute, t.wSecond, t.wMilliseconds,
                                 g_screenshotJpgExtension.c_str());
    ECBase::ECString::Format(&full, L"%ls%ls", path.c_str(), filename.c_str());
    ECBase::ECString date;
    __time64_t time;
    _time64(&time);
    DateTimeLocalization::FormatDate(time, &date);
    ECBase::ECString type(msg.screenshotType.empty() ? *LocString(0x615f4).GetText() : msg.screenshotType);
    float aspect = 0;
    if (g_graphics)
    {
        Graphics::ISceneInstance *scene = g_graphics->GetCurrentScene();
        if (scene)
        {
            Graphics::ICamera *camera = scene->GetCamera();
            if (camera)
                aspect = camera->GetAspectRatio();
        }
    }
    ECFileAccess::ImageTextInfo *info = new ECFileAccess::ImageTextInfo(ECBase::ECString());
    info->map[L"Hero"] = hero;
    info->map[L"Date"] = date;
    info->map[L"Type"] = type;
    SetLocalized(info, LocString(0x5d925), L"Status");
    info->map[L"Description"] = msg.description;
    info->map[L"Title"] = msg.title;
    info->map[L"HeroClassID"] = heroClass;
    SetText(info, ECBase::ECString(aspect, 0), L"Aspect");
    Renderer::ShaderParameter param(full, 4, 0, Renderer::ShaderParameter::Vec4I(), info,
                                    msg.screenshotType.size() != 0, -1);
    g_graphics->RequestScreenshot(&param, msg.hideInterface, msg.hideInterface);
    SaveGame *save;
    if (event > 0 && g_clientExoApp && (save = g_clientExoApp->saveGame))
        save->ForScript_LogStoryEvent(msg.storyEventIdText.WideToLong(), &filename);
    return true;
}

// From src/GameModes/0x00642AD0_GameModeController_RegisterMessageHandlers.cpp
// FUNCTION: 0x006404F0 MessageRegistry::RegisterHandler<GameModeController,Messages::GameMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x00640550 MessageRegistry::RegisterHandler<GameModeController,ShutDownToStartMenuMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x006405D0 MessageRegistry::RegisterHandler<GameModeController,GUI::GUIMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x00640630 MessageRegistry::RegisterHandler<GameModeController,OpenConsoleMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x006406B0 MessageRegistry::RegisterHandler<GameModeController,PauseMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x00640730 MessageRegistry::RegisterHandler<GameModeController,UnpauseMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x006407B0 MessageRegistry::RegisterHandler<GameModeController,UserTogglePauseMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x00640830 MessageRegistry::RegisterHandler<GameModeController,SaveGameMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x006408B0 MessageRegistry::RegisterHandler<GameModeController,LoadGameMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x00640930 MessageRegistry::RegisterHandler<GameModeController,SelectNextCharacterMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x006409B0 MessageRegistry::RegisterHandler<GameModeController,SelectPreviousCharacterMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x00640A30 MessageRegistry::RegisterHandler<GameModeController,RawInputMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x006417F0 MessageRegistry::RegisterHandler<GameModeController,SetGameModeMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x00642A50 MessageRegistry::RegisterHandler<GameModeController,TakeScreenshotMessage,{GameModeController::HandleMessage,0}>

// FUNCTION: 0x00642AD0
void GameModeController::RegisterMessageHandlers()
{
    MessageRegistry::Get()
        ->RegisterHandler<GameModeController, Messages::GameMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GameModeController, ShutDownToStartMenuMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeController, GUI::GUIMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GameModeController, SetGameModeMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GameModeController, TakeScreenshotMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GameModeController, OpenConsoleMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeController, PauseMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeController, UnpauseMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GameModeController, UserTogglePauseMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeController, SaveGameMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeController, LoadGameMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GameModeController, SelectNextCharacterMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()
        ->RegisterHandler<GameModeController, SelectPreviousCharacterMessage, &GameModeController::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<GameModeController, RawInputMessage, &GameModeController::HandleMessage>();
}

// From src/GameModes/0x00642B80_GameModeController_RegisterClass.cpp
// FUNCTION: 0x00642B80
void GameModeController::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        GameModeController::RegisterMessageHandlers();
    }
}
