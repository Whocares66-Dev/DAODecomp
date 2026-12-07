// The original translation unit of the object 0x006C50B0..0x006C9760 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
bool IsLogSuppressed();

#include <new>
#include "MapWithDescriptor.h"
#include <vector>
#include "GameModeLoading.h"
#include "GameModeLoadingData.h"
#include "GameModePregameData.h"
#include "GameModeLoadingState.h"
#include "AIMaster.h"
#include "CCArea.h"
#include "CAmbientDialogManager.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CCObject.h"
#include "CResRef.h"
#include "Gff4/StructReader.h"
#include "Gff4/FlatFile.h"
#include "CCParty.h"
#include "CCPlayer.h"
#include "CCWayPoint.h"
#include "CSAreaList.h"
#include "CScriptEvent.h"
#include "CameraControllerExplore.h"
#include "CameraRig.h"
#include "EC/ChunkManager.h"
#include "GUI/GUIWorldMap.h"
#include "GameModeGUI.h"
#include "GUI/GUIBookback.h"
#include "GUI/GUIPaperdoll.h"
#include "GameModeController.h"
#include "GameModeCutsceneData.h"
#include "IGUISystem.h"
#include "IRoomLayout.h"
#include "Journal.h"
#include "LoadVFXTask.h"
#include "ModuleResourceManager.h"
#include "PopupData.h"
#include "SaveGame.h"
#include "SmartData/TokenManager.h"
#include "SoundManager.h"
#include "CProjectileManager.h"
#include "WorldMap.h"
#include <hash_map>
#include <xmmintrin.h>
#include "Resources.h"
#include "ArrivalPoint.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observable.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GameMode.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "Graphics/MaterialShaderManager.h"
#include "Animation/AnimationManager.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Graphics/MaterialStateManager.h"
#include "Graphics/MaterialManager.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "Math/Vector3.h"
#include "Math/Matrix4x4fArray.h"
#include "TexManager/TextureManager.h"
#include "CTlkTable.h"
#include "WorldDatabase.h"
#include "EC/WorldTimer.h"
#include "CGameEffect.h"
#include "Gff4/BlockRef.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "SaveLoadProxy.h"
#include "AddInList.h"
#include "AddInsManager.h"
#include "Renderer/ShaderParameter.h"
#include "MovementPath.h"
#include "MovementParameters.h"
#include "PartyFollow.h"
#include "LodManager.h"
#include "ECBase/ECString.h"
#include "D3DDriver/D3DBatch.h"
#include <d3d9.h>
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "D3DDriver/D3DStateCache.h"
#include "D3DDriver/D3DBatchIndex.h"
#include "Graphics/Batch.h"

namespace
{
enum LoadKind
{
    LoadAborted = 0,
    LoadIdle = 1, // also set on a failed ReadArrivalPoint
    LoadFromSave = 2,
    LoadWriteSave = 3,
    LoadAreaListSwap = 4,
    LoadLightAreaTransition = 5,
    LoadFinishArea = 6,
    LoadResolveArrival = 7, // area transition requested
    LoadNewGame = 8,
};

enum LoadFailure
{
    LoadFailureModuleIfo = 0x11,
    LoadFailureArea = 0x12,
    LoadFailureBadSave = 0x21,
    LoadFailureVersionMismatch = 0x22,
    LoadFailureCharacter = 0x23,
};

enum GameLoadStep
{
    GameLoadIdle = 0,
    GameLoadPrepare = 1,
    GameLoadShowScreen = 2,
    GameLoadUnloadModule = 3,
    GameLoadResetWorldDatabase = 4,
    GameLoadRestoreSaveState = 5,
    GameLoadModuleResources = 6,
    GameLoadOpenCampaign = 7,
    GameLoadInitializeModule = 8,
    GameLoadChooseArrival = 9,
    GameLoadCreateParty = 10,
    GameLoadRestorePlayer = 11,
    GameLoadPrepareSaveGame = 12,
    GameLoadReadAreaList = 13,
    GameLoadSelectResourceTree = 14,
    GameLoadUpdateResourceTree = 15,
    GameLoadRestoreParty = 16,
    GameLoadBuildAreas = 17,
    GameLoadRestoreAI = 18,
    GameLoadSwitchToArrivalArea = 19,
    GameLoadWaitForObjects = 20,
    GameLoadPlaceParty = 21,
    GameLoadClearAreaSaveFlags = 22,
    GameLoadFinish = 23,
};

enum ListSwapStep
{
    ListSwapIdle = 0,
    ListSwapPrepare = 1,
    ListSwapShowScreen = 2,
    ListSwapPrepareAreaSaves = 3,
    ListSwapWriteAreas = 4,
    ListSwapDropAreaList = 5,
    ListSwapReadAreaList = 6,
    ListSwapSelectResourceTree = 7,
    ListSwapUpdateResourceTree = 8,
    ListSwapBuildAreas = 9,
    ListSwapSwitchToArrivalArea = 10,
    ListSwapRestoreAreaState = 11,
    ListSwapClearAreaSaveFlags = 12,
    ListSwapPlaceParty = 13,
    ListSwapFinish = 14,
};

enum SaveStep
{
    SaveIdle = 0,
    SaveWaitForKeyFrame = 1,
    SaveWriteModule = 2,
    SaveWriteAreas = 3,
    SaveWriteParty = 4,
    SaveWritePlayer = 5,
    SaveWriteWorldDatabase = 6,
    SaveWriteGameState = 7,
    SaveWriteMetadata = 8,
    SaveWriteSlot = 9,
    SaveRequestScreenshot = 10,
    SaveFinalize = 11,
};

enum AreaLoadStep
{
    AreaLoadIdle = 0,
    AreaLoadEnterExploreMode = 1,
    AreaLoadNotifyWorldMap = 2,
    AreaLoadRaiseSpecialEvent = 3,
    AreaLoadRaisePreloadExitEvent = 4,
    AreaLoadUpdateObjects = 5,
    AreaLoadWaitForRooms = 6,
    AreaLoadWaitForTravel = 7,
    AreaLoadFinish = 8,
};

enum AreaLoadResult
{
    AreaBatchPending = 0,
    AreaBatchComplete = 1,
};

enum LoadingScreen
{
    NoLoadingScreen = -1,
    BookbackScene = 0x3b,
};

enum SaveKind
{
    SavePostCampaign = 3,
};

} // namespace

extern Eclipse::IGraphicsInternal *g_graphics;

class CProjectileManager;

CClientExoApp *g_clientExoApp;

extern ECBase::ECString g_emptyString;

void *GetControlledCreature();

extern "C" DWORD __stdcall GetTickCount();

extern CTlkTable *g_tlkTable;

extern const bool DAT_00AF1110;

extern const bool DAT_00AF1111;

namespace EC
{
namespace Cutscene
{
char __cdecl ReadAreaTagAndLodPosition(void *resourceName, ECBase::ECString *outAreaTag,
                                       Math::Vector4f *outLodPosition);

}

} // namespace EC

Messages::ClassInfo GameModeLoading::s_classInfo = {-1, 0};

// From src/GameModes/0x006C50B0_GameModeLoadingState_Begin.cpp
// FUNCTION: 0x006C50B0
void GameModeLoadingState::Begin()
{
    if (this->begun == 0)
    {
        this->failCode = 0;
        this->saveSlot = 0;
        this->saveKind = 0;
        ((ECBase::ECString *)&this->copyToPath)->Assign(L"");
        ((ECBase::ECString *)&this->moduleName)->Assign(L"");
        this->listSwapStep = 0;
        this->gameLoadStep = 0;
        this->saveStep = 0;
        this->areaStep = 0;
        this->loadedFromSave = 0;
        this->begun = 1;
    }
}

// FUNCTION: 0x006C5100
void GameModeLoadingState::SetAreaStep(int value)
{
    areaStep = value;
}

// Folded by ICF in the exe with GameModeLoadingState::SetAreaStep / Stub::SetDword_0x74 (0x006C5100).
void D3DDriver::D3DBatchIndex::SetStartIndex(unsigned int index)
{
    startIndex = index;
}

// Empty base virtual (slot 6) for Graphics::Batch; overridden by D3DBatchIndex::SetStartIndex above.
void Graphics::Batch::SetStartIndex(unsigned int)
{
}

// From src/GameModes/0x006C5110_GameModeLoadingData_InitDefaults.cpp
// FUNCTION: 0x006C5110
void GameModeLoadingData::InitDefaults()
{
    flag8 = false;
    moduleName.Assign(L"");
    arrivalPoint.areaTag.Assign(L"");
    saveSlot = 0;
    saveKind = 0;
    copyToPath.Assign(L"");
    saveName.Assign(L"");
}

// From src/GameModes/0x006C5170_GameModeLoadingState_GameModeLoadingState.cpp
// FUNCTION: 0x006C5170
GameModeLoadingState::~GameModeLoadingState()
{
}

// From src/GameModes/0x006C51E0_GameModeLoading_IsFinished.cpp
// FUNCTION: 0x006C51E0
bool GameModeLoading::IsFinished()
{
    return state->begun == false;
}

// From src/GameModes/0x006C5200_GameModeLoading_ReleaseGraphicsCaches.cpp
// FUNCTION: 0x006C5200
void GameModeLoading::ReleaseGraphicsCaches()
{
    TexManager::TextureManager::Get()->PruneTextureCache();
    if (Animation::AnimationManager::Get() != 0)
    {
        Animation::AnimationManager::Get()->PurgeReleased();
    }
    if (GraphicsStructures::GraphicsStructuresManager::Get() != 0)
    {
        GraphicsStructures::GraphicsStructuresManager::Get()->PurgeExpired();
    }
    Graphics::MaterialManager::Get()->PurgeExpired();
    Graphics::MaterialStateManager::Get()->PurgeExpired();
    Graphics::MaterialShaderManager::Get()->PurgeReleased();
    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(true);
}

// FUNCTION: 0x006C52B0
ArrivalPoint &ArrivalPoint::operator=(const ArrivalPoint &src)
{
    reinterpret_cast<CResRef *>(&areaResRef)->CopyLowered(*(const CResRef *)&src.areaResRef);
    areaTag = src.areaTag;
    waypointTag = src.waypointTag;
    flags7C = src.flags7C;
    position.v = src.position.v;
    facing.v = src.facing.v;
    return *this;
}

// FUNCTION: 0x006C5310
void EclipseGame::SetStartupScript(ECBase::ECString script)
{
    startupScript = script;
}

// FUNCTION: 0x006C5370
ECBase::ECString EclipseGame::GetStartupScript()
{
    return startupScript;
}

// FUNCTION: 0x006C53A0
ArrivalPoint::ArrivalPoint(const ArrivalPoint &src)
    : areaResRef(src.areaResRef), areaTag(src.areaTag), waypointTag(src.waypointTag)
{
    flags7C = src.flags7C;
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    facing.x = src.facing.x;
    facing.y = src.facing.y;
    facing.z = src.facing.z;
}

// From src/GameModes/0x006C5470_GameModeLoadingState_GameModeLoadingState.cpp
// FUNCTION: 0x006C5470
GameModeLoadingState::GameModeLoadingState() : begun(0)
{
    this->failCode = 0;
    this->saveSlot = 0;
    this->saveKind = 0;
    ((ECBase::ECString *)&this->copyToPath)->Assign(L"");
    ((ECBase::ECString *)&this->moduleName)->Assign(L"");
    this->listSwapStep = 0;
    this->gameLoadStep = 0;
    this->saveStep = 0;
    this->areaStep = 0;
    this->loadedFromSave = 0;
}

// From
// src/GameModes/0x006C5510_GameModeLoadingData_GameModeLoadingData_load.cpp
// FUNCTION: 0x006C5510
GameModeLoadingData::GameModeLoadingData(int kind, unsigned char flag, void *name)
{
    InitDefaults();
    kind4 = kind;
    flag8 = flag;
    moduleName = *(ECBase::ECString *)name;
}

// From
// src/GameModes/0x006C5640_GameModeLoadingData_GameModeLoadingData_transition.cpp
// FUNCTION: 0x006C5640
GameModeLoadingData::GameModeLoadingData(int kind, void *request)
{
    InitDefaults();
    kind4 = kind;
    arrivalPoint = *static_cast<ArrivalPoint *>(request);
}

// From
// src/GameModes/0x006C56F0_GameModeLoadingData_GameModeLoadingData_save.cpp
// FUNCTION: 0x006C56F0
GameModeLoadingData::GameModeLoadingData(int kind, int a, int b, void *name, void *desc)
    : moduleName(), arrivalPoint(), copyToPath(), saveName()
{
    InitDefaults();
    kind4 = kind;
    saveSlot = a;
    saveKind = b;
    copyToPath = *(ECBase::ECString *)name;
    saveName = *(ECBase::ECString *)desc;
}

// Preserve the original destructor's omitted derived vftable store.  The
// constructors above still emit their normal vftable initialization.
class __declspec(novtable) GameModeLoadingData;

// From src/GameModes/0x006C55C0_GameModeLoadingData_GameModeLoadingData.cpp
// FUNCTION: 0x006C55C0
GameModeLoadingData::~GameModeLoadingData()
{
}

void GameModeLoadingState::SetListSwapStep(int value)
{
    listSwapStep = value;
}

void GameModeLoadingState::SetSaveStep(int value)
{
    saveStep = value;
}

// From src/GameModes/0x006C57C0_GameModeLoading_GameModeLoading.cpp
// FUNCTION: 0x006C57C0
GameModeLoading::GameModeLoading(int a, void *b) : GameMode(a, b), loadKind(LoadIdle), loadingResources()
{
    guardArg = a;
    interruptible = false;
    screen = NoLoadingScreen;
    modeNumber = ScriptConst::GM_LOADING;
    loadPhase = 0;
    phaseStartTick = 0;
    loadEndTick = 0;
    disablesSaving = 1;
    enablesSaving = 0;
    GameModeLoadingState *p = new GameModeLoadingState();
    state = p;
}

// From src/GameModes/0x006C58C0_GameModeLoading_IsInterruptible.cpp
// FUNCTION: 0x006C58C0
bool GameModeLoading::IsInterruptible()
{
    return interruptible;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
int GameModeLoadingData::vf14()
{
    return reinterpret_cast<int>(this);
}

// From src/GameModes/0x006C58D0_GameModeLoading_GetLoadKind.cpp
// FUNCTION: 0x006C58D0
unsigned short GameModeLoading::GetLoadKind()
{
    return loadKind;
}

// From src/GameModes/0x006C58E0_GameModeLoading_ShouldUpdateLod.cpp
// FUNCTION: 0x006C58E0
bool GameModeLoading::ShouldUpdateLod()
{
    return updateLod;
}

// From src/GameModes/0x006C5920_GameModeLoading_GetClassInfo.cpp
// FUNCTION: 0x006C5920
Messages::ClassInfo *GameModeLoading::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GameModes/0x006C5950_GameModeLoading_Enter.cpp
// FUNCTION: 0x006C5950
void GameModeLoading::Enter()
{
    updateLod = false;
    GameMode::Enter();
    CameraRig *rig = cameraRig;
    interruptible = false;
    rig->SetCollisionMode(0, true);
    int s = screen;
    if (s != NoLoadingScreen)
    {
        g_clientExoApp->guiSystem->ShowScene(s);
    }
    if (loadKind == LoadWriteSave)
    {
        GameModeController *c = g_clientExoApp->gameModeController;
        int pm = c->previousMode;
        if (pm == ScriptConst::GM_CUTSCENE || pm == ScriptConst::GM_DIALOG)
        {
            CameraControllerBase *cc = c->cameraController;
            unsigned int id = g_clientExoApp->GetControlledCreatureId();
            cc->SetTarget(id);
            cc->resetPending = true;
            cc->SyncZoomToScene();
            cc->Update(65505.0f);
            cameraRig->Update(65505.0f);
        }
    }
}

// FUNCTION: 0x006C5A00
void GameModeLoading::Leave(int arg)
{
    g_graphics->SetLoadingScreenRendering(false);
    TexManager::TextureManager::Get()->FlushPendingLoads();
    int s = screen;
    if (s != NoLoadingScreen)
    {
        g_clientExoApp->guiSystem->CloseScene(s);
        screen = NoLoadingScreen;
    }
    GameMode::Leave(arg);
}

// From src/GameModes/0x006C5A60_GameModeLoading_FailLoad.cpp

// FUNCTION: 0x006C5A60
void GameModeLoading::FailLoad(int code)
{
    GameModeLoadingState *st = state;
    unsigned int stringId = 0;
    switch (GetLoadKind())
    {
    case LoadFromSave:
    case LoadNewGame:
        stringId = 0x609f6;
        break;
    case LoadAreaListSwap:
    case LoadLightAreaTransition:
    case LoadResolveArrival:
        stringId = 0x609f8;
        break;
    }
    ECBase::ECString text;
    switch (code)
    {
    case LoadFailureModuleIfo:
        text.Assign(L"COULD NOT LOAD IFO");
        break;
    case LoadFailureArea:
        text.Assign(L"LOAD AREA FAILED");
        break;
    case LoadFailureBadSave:
        stringId = 0x5b697;
        text.Assign(L"BAD SAVE GAME");
        break;
    case LoadFailureVersionMismatch:
        stringId = 0x609f7;
        text.Assign(L"VERSION MISMATCH");
        break;
    case LoadFailureCharacter:
        stringId = 0x609f7;
        text.Assign(L"FAILED CHARACTER LOAD");
        break;
    }
    g_clientExoApp->UnloadModule();
    g_clientExoApp->DeleteSaveGame();
    st->failCode = code;
    SetLoadKind(LoadAborted);
    PopupData *popup = 0;
    if (stringId != 0)
    {
        popup = new PopupData();
        popup->first.SetStringId(stringId);
        popup->showInputBox = false;
        popup->locs28[0].SetStringId(0x4f76b);
        popup->slots[0].Assign(L"GUI.DialogBoxClosed");
    }
    void *storage = ::operator new(sizeof(GameModePregameData));
    GameModePregameData *data;
    if (storage != 0)
    {
        data = new (storage) GameModePregameData;
        data->initialSceneId = -1;
        data->popup = popup;
    }
    else
    {
        data = 0;
    }
    g_clientExoApp->SetGameMode(ScriptConst::GM_PREGAME, 0, data);
}

// From src/GameModes/0x006C5C50_GameModeLoading_SwitchToArrivalArea.cpp
// FUNCTION: 0x006C5C50
void GameModeLoading::SwitchToArrivalArea()
{
    CCPlayer *player = g_clientExoApp->player;
    if (player != 0)
    {
        CCParty *party = player->party;
        if (party != 0)
        {
            CCModule *module = g_clientExoApp->GetModule();
            if (module != 0)
            {
                CCArea *area = party->GetControlledArea();
                if (area != 0)
                {
                    area->UnloadRooms();
                }
                CCArea *arrival = (CCArea *)module->areaList->FindArea(&arrivalPoint.areaTag);
                if (arrival == 0)
                {
                    arrival = (CCArea *)module->areaList->GetAreaByIndex(0);
                    if (arrival == 0)
                    {
                        return;
                    }
                    arrivalPoint.areaTag = arrival->tag;
                }
                if (arrival->scene != 0)
                {
                    g_graphics->SetCurrentScene(arrival->scene);
                }
                if (!arrivalPoint.waypointTag.empty())
                {
                    int id = module->GetWaypointIdByTag(&arrivalPoint.waypointTag);
                    CCWayPoint *wp = (CCWayPoint *)g_clientExoApp->GetWayPointById(id);
                    if (wp != 0)
                    {
                        *(__m128 *)&arrivalPoint.position = *(__m128 *)&wp->position;
                        *(__m128 *)&arrivalPoint.facing = *(__m128 *)&wp->orientation;
                    }
                }
                __declspec(align(16)) struct ArrivalVec4
                {
                    float x, y, z, w;
                };
                ArrivalVec4 fac;
                ArrivalVec4 arrPos;
                ArrivalVec4 zneg;
                ArrivalVec4 creaturePos;
                arrPos.x = arrivalPoint.position.x;
                arrPos.y = arrivalPoint.position.y;
                arrPos.z = arrivalPoint.position.z;

                fac.x = arrivalPoint.facing.x;
                fac.y = arrivalPoint.facing.y;
                fac.z = arrivalPoint.facing.z;
                CCCreature *creature = player->GetControlledCreature();

                Math::Vector4f *cp = &creature->position;
                creaturePos.x = cp->x;
                creaturePos.y = cp->y;
                creaturePos.z = cp->z;
                zneg.x = 0.0f;
                zneg.y = 0.0f;
                zneg.z = -1.0f;
                if ((char)Vector3::Equals((Vector3 *)&fac, (Vector3 *)&zneg))
                {
                    EC::ChunkManager *cm = arrival->chunkManager_658;
                    if (cm != 0)
                    {
                        IRoomLayout *room = cm->GetRoomAtIndex(0);
                        if (room != 0)
                        {
                            // Reuses zneg's 16-byte stack slot as the output buffer (matching original layout).
                            float *p = room->GetLayoutBoundsCenter(&zneg.x);
                            *(__m128 *)&arrPos = *(__m128 *)p;
                        }
                    }
                    *(__m128 *)&arrivalPoint.position = *(__m128 *)&arrPos;
                    fac.y = 1.0f;
                    fac.z = 0.0f;
                    *(__m128 *)&arrivalPoint.facing = *(__m128 *)&fac;
                }
                float *position = &creaturePos.x;
                if (state->loadedFromSave == 0)
                {
                    position = &arrPos.x;
                }
                arrival->LoadStaticPhysicsFile(position);
            }
        }
    }
}

// From src/GameModes/0x006C5E40_GameModeLoading_ResetWorldForLoad.cpp
// FUNCTION: 0x006C5E40
void GameModeLoading::ResetWorldForLoad()
{
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        CCArea *area = module->CurrentArea();
        if (area != 0)
        {
            area->SetSoundsAndMusicActive(false);
            area->RemoveAllEffects();
        }
    }
    VfxManager::Get()->DestroyAllEffects();
    g_clientExoApp->projectileManager->ClearProjectiles();
    CAmbientDialogManager::Get()->Clear(0xffffffff, true, 1);
    g_clientExoApp->guiSystem->vf12C();
}

// From src/GameModes/0x006C5EC0_GameModeLoading_NotifyGuiLoadStarted.cpp
// FUNCTION: 0x006C5EC0
void GameModeLoading::NotifyGuiLoadStarted()
{
    g_clientExoApp->guiSystem->vf12C();
}

// From src/GameModes/0x006C5EE0_GameModeLoading_SendLoadFrameRateTelemetry.cpp
// FUNCTION: 0x006C5EE0
void GameModeLoading::SendLoadFrameRateTelemetry()
{
    EclipseGame *g = EclipseGame::Get();
    int frames = g->frameCount;
    g->frameCount = 0;
    DWORD elapsed = GetTickCount() - loadStartTick;
    float rate = (float)frames / ((float)elapsed / 1000.0);
    if (EclipseGame::Get() != 0)
    {
        ECBase::ECString telemetry;
        ECBase::ECString::Format(&telemetry, L"%f", (double)rate);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x48464d52, &telemetry, 0);
    }
}

// From src/GameModes/0x006C5FE0_GameModeLoading_SetScreen.cpp
// FUNCTION: 0x006C5FE0
void GameModeLoading::SetScreen(int newScreen)
{
    int old = screen;
    if (newScreen != old)
    {
        if (old != NoLoadingScreen)
        {
            g_clientExoApp->guiSystem->CloseScene(old);
        }
        screen = newScreen;
        if (newScreen != NoLoadingScreen)
        {
            int cur = modeNumber;
            if (g_clientExoApp->gameModeController->GetGameMode() == cur)
            {
                g_clientExoApp->guiSystem->ShowScene(screen);
            }
        }
    }
}

// FUNCTION: 0x006C6060
bool GameModeLoading::UseWorldMapAsScreen()
{
    GUI::GUIScene *worldMapScene = g_clientExoApp->guiSystem->Scene(ScriptConst::GUI_WORLD_MAP);
    if (worldMapScene->shown)
    {
        WorldMap *worldMap = g_clientExoApp->GetWorldMap();
        if (worldMap->GetTravelState() != 0)
        {
            static_cast<GameModeGUI *>(g_clientExoApp->gameModeController->modes[ScriptConst::GM_GUI])
                ->popFullScreensOnLeave = 0;
            SetScreen(ScriptConst::GUI_WORLD_MAP);
            GUI::GUIBookback *bookback =
                static_cast<GUI::GUIBookback *>(g_clientExoApp->guiSystem->Scene(BookbackScene));
            if (bookback != 0)
                bookback->SetShowBlack(true);
            return true;
        }
    }
    return false;
}

// From src/GameModes/0x006C6190_GameModeLoading_RegisterClass.cpp
// FUNCTION: 0x006C6190
void GameModeLoading::RegisterClass()
{
    StaticClassInfo();
    if (s_classInfo.id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
    }
}

// From
// src/GameModes/0x006C61E0_GameModeLoading_GameModeLoading_constGameModeLoading.cpp
// FUNCTION: 0x006C61E0
GameModeLoading::GameModeLoading(const GameModeLoading &other)
    : GameMode(other), loadKind(other.loadKind), arrivalPoint(other.arrivalPoint), state(other.state),
      loadingResources(other.loadingResources)
{
    guardArg = other.guardArg;
    loadPhase = other.loadPhase;
    phaseStartTick = other.phaseStartTick;
    loadEndTick = other.loadEndTick;
    interruptible = other.interruptible;
    hasStartupOverride = other.hasStartupOverride;
    saveFailed = other.saveFailed;
    updateLod = other.updateLod;
    screen = other.screen;
    loadStartTick = other.loadStartTick;
}

// From src/GameModes/0x006C6330_GameModeLoading_GameModeLoading.cpp
// FUNCTION: 0x006C6330
GameModeLoading::~GameModeLoading()
{
    GameModeLoadingState *s = state;
    if (s != 0)
    {
        s->~GameModeLoadingState();
        ::operator delete(s);
        state = 0;
    }
}

// From src/GameModes/0x006C63F0_GameModeLoading_SetLoadKind.cpp
// FUNCTION: 0x006C63F0
bool GameModeLoading::SetLoadKind(unsigned short kind)
{
    loadKind = kind;
    switch (kind)
    {
    case LoadFromSave:
    case LoadNewGame:
        state->Begin();
        state->SetGameLoadStep(GameLoadPrepare);
        SetScreen(ScriptConst::GUI_LOADING);
        return true;
    case LoadWriteSave:
        state->Begin();
        state->SetSaveStep(SaveWaitForKeyFrame);
        SetScreen(ScriptConst::GUI_SAVING);
        return true;
    case LoadAreaListSwap:
        state->Begin();
        state->SetListSwapStep(ListSwapPrepare);
        if (!UseWorldMapAsScreen())
        {
            SetScreen(ScriptConst::GUI_LOADING);
        }
        break;
    case LoadLightAreaTransition:
        state->Begin();
        state->SetListSwapStep(ListSwapPrepare);
        if (!UseWorldMapAsScreen())
        {
            SetScreen(ScriptConst::GUI_LIGHT_LOADING);
        }
        return true;
    case LoadFinishArea:
        BeginFade();
        return true;
    case LoadResolveArrival:
        UseWorldMapAsScreen();
        state->Begin();
        return true;
    case LoadAborted:
    case LoadIdle:
        state->begun = false;
        return true;
    default:
        return false;
    }
    return true;
}

// From src/GameModes/0x006C60F0_GameModeLoading_BeginFade.cpp
// FUNCTION: 0x006C60F0
void GameModeLoading::BeginFade()
{
    CameraControllerBase *cam = g_clientExoApp->gameModeController->cameraController;
    unsigned int id = g_clientExoApp->GetControlledCreatureId();
    cam->SetTarget(id);
    cam->resetPending = 1;
    cam->SyncZoomToScene();
    cam->Update(65505.0f);
    cameraRig->Update(65505.0f);
    CCObject *obj = (CCObject *)GetControlledCreature();
    if (obj != 0)
    {
        obj->UpdateRoom();
        CCArea *area = obj->GetArea();
        if (area != 0)
        {
            area->SetFocusObject(obj->room);
        }
    }
    g_clientExoApp->guiSystem->vf130();
}

// From src/GameModes/0x006C6520_GameModeLoading_Worker.cpp

extern CRules *g_rules;

namespace ECFileAccess
{
bool __cdecl DeleteTree(const ECBase::ECString &path, bool a, bool b, bool c, bool d);

}

namespace Online
{
void __cdecl UploadCharacterInfo(bool silent);

}

// FUNCTION: 0x006C6520
void GameModeLoading::Worker(float dt)
{
    GameModeLoadingState *s = state;
    switch (s->saveStep)
    {
    case SaveWaitForKeyFrame:
        if (g_clientExoApp->saveGame != 0)
        {
            g_clientExoApp->SetPaused(true, false);
            SaveLoadProxy *p = g_clientExoApp->saveLoadProxy;
            if (p != 0 && p->KeyFrameTimer(dt))
            {
                s->SetSaveStep(SaveWriteModule);
            }
            updateLod = true;
        }
        break;
    case SaveWriteModule:
        if (!g_clientExoApp->saveGame->IsFileValid())
        {
            saveFailed = 1;
            g_clientExoApp->SetPaused(false, false);
            SetLoadKind(LoadAborted);
            break;
        }
        if (!IsLogSuppressed() && EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\GameModeLoading.cpp", 0x4cd, 0x16,
                       L"Saving - Start");
        }
        g_clientExoApp->GetModule()->WriteToSave();
        g_clientExoApp->GetModule()->areaList->PrepareSaveStructs();
        s->SetSaveStep(SaveWriteAreas);
        break;
    case SaveWriteAreas:
        if (!g_clientExoApp->GetModule()->areaList->WriteNextAreaToSave())
        {
            s->SetSaveStep(SaveWriteParty);
        }
        break;
    case SaveWriteParty:
        if (g_clientExoApp->GetParty() != 0)
        {
            g_clientExoApp->GetParty()->WriteToSave();
        }
        s->SetSaveStep(SaveWritePlayer);
        break;
    case SaveWritePlayer:
        if (g_clientExoApp->player != 0)
        {
            if (s->saveKind == SavePostCampaign && g_clientExoApp->GetParty() != 0)
            {
                CClientExoApp *app = g_clientExoApp;
                CCCreature *hero = app->GetCreatureById(g_clientExoApp->GetParty()->GetHero());
                if (hero != 0)
                {
                    Math::Vector4f pos(hero->position.x, hero->position.y, hero->position.z);
                    Math::Vector4f ori(hero->orientation.x, hero->orientation.y, hero->orientation.z);
                    C2DASource *table = g_rules->gdaStore->FindTable(0x120);
                    if (table != 0)
                    {
                        Math::Vector4f p(0.0f, 0.0f, 0.0f);
                        table->GetFloatByRowId(1, 0xcf96218c, &p.x);
                        table->GetFloatByRowId(1, 0xd68d10cd, &p.y);
                        table->GetFloatByRowId(1, 0xfda0430e, &p.z);
                        hero->SetPosition(&p, false);
                        Math::Vector4f o(0.0f, 0.0f, 0.0f);
                        table->GetFloatByRowId(1, 0x256d749b, &o.x);
                        table->GetFloatByRowId(1, 0x3c7645da, &o.y);
                        table->GetFloatByRowId(1, 0x175b1619, &o.z);
                        hero->SetOrientation(&o.v);
                    }
                    g_clientExoApp->player->WriteToSave();
                    hero->SetPosition(&pos, false);
                    hero->SetOrientation(&ori.v);
                }
            }
            else
            {
                g_clientExoApp->player->WriteToSave();
            }
        }
        s->SetSaveStep(SaveWriteWorldDatabase);
        break;
    case SaveWriteWorldDatabase: {
        Gff4::BlockRef root = g_clientExoApp->saveGame->GetRootStruct();
        WorldDatabase::Get()->WriteToSave(&root);
        s->SetSaveStep(SaveWriteGameState);
        break;
    }
    case SaveWriteGameState: {
        Gff4::BlockRef game;
        g_clientExoApp->saveGame->GetGameStateStruct(&game);
        if (game.block != 0)
        {
            Gff4::BlockRef timer = game.GetStructField(Gff4::FieldId::SavegameWorldTimer);
            g_clientExoApp->worldTimer->Save(&timer);
            if (g_clientExoApp->aiMaster != 0)
            {
                Gff4::BlockRef ai = game.GetStructField(Gff4::FieldId::SavegameAIMaster);
                if (ai.block != 0)
                {
                    g_clientExoApp->aiMaster->WriteEventQueue(&ai);
                }
            }
            if (game.HasField(Gff4::FieldId::SavegameEffectStartingID))
            {
                game.SetInt32(Gff4::FieldId::SavegameEffectStartingID, &CGameEffect::s_nextEffectId);
            }
        }
        reinterpret_cast<AddInList *>(EclipseGame::Get()->GetAddInManager())->WriteToSave();
        s->SetSaveStep(SaveWriteMetadata);
        break;
    }
    case SaveWriteMetadata:
        g_clientExoApp->saveGame->WriteMetadata(&s->saveName);
        s->SetSaveStep(SaveWriteSlot);
        break;
    case SaveWriteSlot:
        if (!g_clientExoApp->saveGame->IsFileValid())
        {
            saveFailed = 1;
            g_clientExoApp->SetPaused(false, false);
            SetLoadKind(LoadAborted);
        }
        else
        {
            int slot = s->saveSlot;
            int kind = s->saveKind;
            g_clientExoApp->saveGame->CreateSlotFolder(slot, kind);
            g_clientExoApp->saveLoadProxy->ChooseHero();
            {
                SaveGame *save = g_clientExoApp->saveGame;
                ECBase::ECString folder(static_cast<const ECBase::PoolString &>(
                    SaveGame::SlotFolder(save->characterFolderName, slot, kind)));
                if (!ECFileAccess::DeleteTree(folder + L"\\", true, false, true, true))
                {
                    g_clientExoApp->SetPaused(false, false);
                    SetLoadKind(LoadAborted);
                    break;
                }
                save = g_clientExoApp->saveGame;
                save->Write(slot, kind, &s->saveName, &s->copyToPath);
                s->SetSaveStep(SaveIdle);
            }
            s->SetSaveStep(SaveRequestScreenshot);
        }
        break;
    case SaveRequestScreenshot: {
        int kind = s->saveKind;
        if (kind != SavePostCampaign)
        {
            int slot = s->saveSlot;
            SaveGame *save = g_clientExoApp->saveGame;
            SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
            ECBase::ECString path = proxy->ScreenshotPath(save->characterFolderName, slot, kind, false);
            Renderer::ShaderParameter param(path.c_str(), 2, 1, Renderer::ShaderParameter::Vec4I(), 0, 1, -1);
            g_graphics->RequestScreenshot(&param, true, true);
        }
        s->SetSaveStep(SaveFinalize);
        break;
    }
    case SaveFinalize:
        if (EclipseGame::Get() != 0)
        {
            EclipseGame::Get()->GetOnlineFeatures()->LoadOrCreateProfile();
            Online::UploadCharacterInfo(true);
            g_clientExoApp->saveGame->ExportStorySoFar(s->saveSlot, s->saveKind);
        }
        if (!IsLogSuppressed() && EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\GameModeLoading.cpp", 0x586, 0x16,
                       L"Saving - End");
        }
        g_clientExoApp->SetPaused(false, false);
        SetLoadKind(LoadIdle);
        break;
    default:
        SetLoadKind(LoadAborted);
        g_clientExoApp->SetGameMode(g_clientExoApp->gameModeController->requestedFromMode, 0, 0);
        break;
    }
}

// From src/GameModes/0x006C6D00_GameModeLoading_Clone.cpp
// FUNCTION: 0x006C6D00
SmartData::SmartObject *GameModeLoading::Clone()
{
    return new GameModeLoading(*this);
}

// FUNCTION: 0x006C6D90
bool GameModeLoading::AcceptData(void *data)
{
    GameModeData *src = static_cast<GameModeData *>(data);
    GameModeLoadingData *r = (GameModeLoadingData *)src->vf14();
    if (r == 0)
    {
        src->FreeContents();
        return false;
    }
    unsigned short kind = (unsigned short)r->kind4;
    if (kind == LoadWriteSave)
    {
        GameModeController *gmc = g_clientExoApp->gameModeController;
        int count = gmc->requestQueue.size();
        if (count != 0 && r->saveKind != SavePostCampaign)
        {
            return false;
        }
        if (gmc->modes[gmc->baseRequest.mode]->enablesSaving == 0)
        {
            return false;
        }
    }
    GameModeLoadingState *volatile &vst =
        *(GameModeLoadingState *volatile *)&this->state; // the exe re-reads state at each use
    switch (kind)
    {
    case LoadFromSave:
    case LoadNewGame:
        this->SetLoadKind(kind);
        vst->loadedFromSave = r->flag8;
        {
            ECBase::ECString *dst = &vst->moduleName;
            dst->operator=(r->moduleName);
        }
        return true;
    case LoadAreaListSwap:
    case LoadLightAreaTransition:
    case LoadResolveArrival:
        this->SetLoadKind(kind);
        this->arrivalPoint.operator=(r->arrivalPoint);
        return true;
    case LoadWriteSave:
        this->SetLoadKind(kind);
        vst->saveSlot = r->saveSlot;
        this->state->saveKind = r->saveKind;
        vst->copyToPath = r->copyToPath;
        {
            ECBase::ECString *dst = &vst->saveName;
            dst->operator=(r->saveName);
        }
        return true;
    }
    return false;
}

inline unsigned int &ObjIdAt(ECBase::ECDynArray<unsigned int> &a, unsigned int n)
{
    if (n < a.InlineSize())
        return a.CheckedAt(n);
    return a.s_default;
}

// From src/GameModes/0x006C6EE0_GameModeLoading_IsAnyObjectLoading.cpp
// FUNCTION: 0x006C6EE0
bool GameModeLoading::IsAnyObjectLoading()
{
    bool any = false;
    ECBase::ECDynArray<unsigned int> &members = *g_clientExoApp->GetParty()->poolMembers.GetValueAddress();
    int i;
    for (i = 0; (unsigned int)i < (unsigned int)members.size(); ++i)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(ObjIdAt(members, i));
        if (creature->pendingAppearance != 0)
        {
            creature->UpdateModelLoads();
            any = true;
        }
    }
    CSAreaList *areaList = g_clientExoApp->GetModule()->areaList;
    int count = areaList->entries.size();
    for (i = 0; i < count; ++i)
    {
        CCArea *area = static_cast<CCArea *>(areaList->GetAreaByIndex(i));
        if (area != 0)
        {
            any |= area->AddWaitingObjects();
        }
    }
    return any;
}

// From src/GameModes/0x006C6FD0_GameModeLoading_RegisterAreaToken.cpp
// FUNCTION: 0x006C6FD0
void GameModeLoading::RegisterAreaToken()
{
    CCCreature *c = (CCCreature *)GetControlledCreature();
    if (c != 0)
    {
        CCArea *area = c->GetArea();
        if (area != 0)
        {
            SmartData::TokenManager::Get()->RegisterToken(L"Area", static_cast<SmartData::SmartObject *>(area));
        }
    }
    Journal *j = g_clientExoApp->GetJournal();
    if (j != 0)
    {
        j->RebuildPlotGivers();
        j->RebuildPlotDestinations();
    }
}

// From src/GameModes/0x006C7080_GameModeLoading_ReadArrivalPoint.cpp
// FUNCTION: 0x006C7080
bool GameModeLoading::ReadArrivalPoint(ArrivalPoint *ap)
{
    bool result = false;
    Gff4::StructReader row = g_clientExoApp->GetModule()->GetAreaRowByTag(ap->areaTag);
    if (row.dataPtr == 0)
    {
        return false;
    }
    CResRef *areaRef = reinterpret_cast<CResRef *>(&ap->areaResRef);
    areaRef->SetFromWString(row.ReadWStringById(Gff4::FieldId::RimTreeNodeTag, ECBase::ECString()));
    ModuleResourceManager *mgr = g_clientExoApp->moduleResourceManager;
    if (mgr)
    {
        ECBase::ECString area;
        mgr->GetAreaListName(&area);
        if (areaRef->EqualsWString(&area) && g_clientExoApp->GetModule()->areaList)
        {
            CCPlayer *player = g_clientExoApp->player;
            if (player && player->GetControlledCreature())
            {
                CCObject *object = player->GetControlledCreature()->GetCreature();
                CSAreaList *list = g_clientExoApp->GetModule()->areaList;
                CCArea *found = reinterpret_cast<CCArea *>(list->FindArea(&ap->areaTag));
                if (found)
                {
                    unsigned int current = object->areaId;
                    if (current == found->CGameObject_data.Get())
                    {
                        return false;
                    }
                    CCWayPoint *wp = static_cast<CCWayPoint *>(g_clientExoApp->GetWayPointById(
                        g_clientExoApp->GetModule()->GetWaypointIdByTag(&ap->waypointTag)));
                    if (!ap->waypointTag.empty() && wp)
                    {
                        ap->position = wp->position;
                        ap->facing = wp->orientation;
                    }
                    else
                    {
                        __declspec(align(16)) Vector3 down(0.0f, 0.0f, -1.0f);
                        bool isDown = Vector3::Equals(reinterpret_cast<const Vector3 *>(&ap->facing), &down);
                        // Reuses v's stack temporary for both position and facing (matching original layout).
                        Pathfinding::Vector4f v;
                        v.x = 0.0f;
                        v.y = 0.0f;
                        v.z = 0.0f;
                        ap->position = v;
                        if (isDown)
                        {
                            v.x = 0.0f;
                            v.y = 0.0f;
                            v.z = -1.0f;
                            ap->facing = v;
                        }
                        else
                        {
                            v.x = 0.0f;
                            v.y = 1.0f;
                            v.z = 0.0f;
                            ap->facing = v;
                        }
                    }
                    SetLoadKind(LoadLightAreaTransition);
                    result = true;
                }
            }
        }
        else
        {
            SetLoadKind(LoadAreaListSwap);
            result = true;
        }
    }
    return result;
}

// From src/GameModes/0x006C7380_GameModeLoading_UpdateAreaTransition.cpp
// FUNCTION: 0x006C7380
void GameModeLoading::UpdateAreaTransition()
{
    if (state->failCode == 0)
    {
        if (arrivalPoint.areaTag.size() != 0)
        {
            if (!ReadArrivalPoint(&arrivalPoint))
            {
                SetLoadKind(LoadIdle);
            }
        }
        else
        {
            FailLoad(LoadFailureArea);
        }
    }
}

// FUNCTION: 0x006C73C0
void GameModeLoading::PlaceParty()
{
    CCPlayer *player = g_clientExoApp->player;
    if (!player || !player->party)
        return;
    CCParty *party = player->party;
    CSAreaList *list = g_clientExoApp->GetModule()->areaList;
    CCArea *area = reinterpret_cast<CCArea *>(list->FindArea(&arrivalPoint.areaTag));
    ECBase::ECDynArray<unsigned> &ids = *party->poolMembers.GetValueAddress();
    Pathfinding::Vector4f &arrivalPos = arrivalPoint.position;
    Pathfinding::Vector4f &arrivalDir = arrivalPoint.facing;
    unsigned count = ids.InlineSize();
    unsigned controlled = !g_clientExoApp ? -1 : g_clientExoApp->GetControlledCreatureId();
    unsigned char loaded = state->loadedFromSave;
    for (unsigned i = 0; i < count; ++i)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(ids[i]);
        if (creature)
        {
            unsigned id = creature->CGameObject_data.Get();
            creature->Movement()->parameters->moverId = id;
            creature->movementController.HardStop();
            creature->Movement()->Clear();
            if (party->IsInParty(creature->CGameObject_data.Get()))
                creature->Play(1, 1.0f, -2.0f, 1);

            Pathfinding::Vector4f position(0, 0, 0), safe(0, 0, 0), facing(0, 0, 0);
            if (!loaded && party->activePartyIds.VectorContains(ids[i]))
            {
                if (creature->CGameObject_data.Get() != controlled)
                {
                    unsigned follower = creature->CGameObject_data.Get();
                    int slot = party->GetFollowerSlot(follower, controlled);
                    PartyFollow::SlotLocation(controlled, &arrivalPos.x, &arrivalDir.x, slot, creature, area,
                                              &position.x, 1);
                }
                else
                {
                    position = arrivalPos;
                }
                facing = arrivalDir;
            }
            else
            {
                if (!loaded)
                    creature->SetActive(0);
                position = creature->position;
                facing = creature->orientation;
            }

            if (!creature->IsActive() || loaded ||
                !area->GetSafeLocation(&position, 20.0f, creature->Movement(), 1, &safe, true, 0, 0.0f))
                safe = position;
            creature->SetLocation(area, &safe, 0);
            creature->SetOrientation(&facing.v);
        }
    }
    CCModule *module = g_clientExoApp->GetModule();
    module->arrival = arrivalPoint;
    g_clientExoApp->RefreshAreaCreatureLightSubsets(area);
}

struct LoadingTreeName : ECBase::ECString
{
    __forceinline LoadingTreeName(const wchar_t *text) : ECBase::ECString(text)
    {
    }
};

__forceinline CSAreaList *GetModuleAreaList(CCModule *m)
{
    return m->areaList;
}

__forceinline EC::ITimer *GetGameClock(EclipseGame *g)
{
    return g->timerB4;
}

__forceinline bool SetCurrentTreeStr(ModuleResourceManager *m, const ECBase::ECString &s)
{
    return m->SetCurrentTree((void *)&s);
}

__forceinline ECBase::ECDynArray<unsigned int> &GetAreaObjectIds(CCArea *a)
{
    return a->objectIds;
}

static __forceinline unsigned StartAreaLength(const EclipseGame &game)
{
    return game.str17C.GetLength();
}

static __forceinline bool HasStartupCutscene(const EclipseGame &game)
{
    return !game.str144.empty();
}

static __forceinline const ECBase::ECString &ModuleName(const GameModeLoadingState *s)
{
    return s->moduleName;
}

// The flag is read as a bool (mov al / test al): the header types it as a byte.
static __forceinline bool IsLoadedFromSave(const GameModeLoadingState *s)
{
    return reinterpret_cast<const bool &>(s->loadedFromSave);
}

// From src/GameModes/0x006C76F0_GameModeLoading_UpdateGameLoad.cpp
// FUNCTION: 0x006C76F0
void GameModeLoading::UpdateGameLoad()
{
    GameModeLoadingState *s = state;
    CCModule *module = g_clientExoApp->GetModule();
    int result = s->failCode;
    if (result)
    {
        FailLoad(result);
        return;
    }
    switch (s->gameLoadStep)
    {
    case GameLoadIdle:
        return;
    case GameLoadPrepare:
        if (!IsLogSuppressed() && EngineServices::Get())
        {
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x27f, 0x16, L"Loading - Start");
        }
        ReleaseGraphicsCaches();
        loadPhase = 2;
        phaseStartTick = GetTickCount();
        g_clientExoApp->SetPaused(true, false);
        saveFailed = 0;
        EclipseGame::Get()->f1E8 = 1;
        if (EclipseGame::Get())
        {
            ECBase::ECString name(ModuleName(state));
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'MMOD', &name, 0);
            if (loadKind == LoadNewGame)
            {
                name.Assign(L"");
                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'MPTR', &name, 0);
            }
        }
        {
            CCPlayer *player = g_clientExoApp->player;
            if (player)
            {
                player->ResetPlayTime();
            }
        }
        s->SetGameLoadStep(GameLoadShowScreen);
        break;
    case GameLoadShowScreen:
        g_graphics->SetLoadingScreenRendering(true);
        s->SetGameLoadStep(GameLoadUnloadModule);
        break;
    case GameLoadUnloadModule:
        g_clientExoApp->UnloadModule();
        ReleaseGraphicsCaches();
        if (!s->loadedFromSave)
        {
            g_clientExoApp->DeleteSaveGame();
        }
        s->SetGameLoadStep(GameLoadResetWorldDatabase);
        break;
    case GameLoadResetWorldDatabase:
        WorldDatabase::Get()->Reset(true);
        s->SetGameLoadStep(GameLoadRestoreSaveState);
        break;
    case GameLoadRestoreSaveState: {
        if (s->loadedFromSave && !g_clientExoApp->saveGame->ParseData())
        {
            FailLoad(LoadFailureBadSave);
            break;
        }
        g_clientExoApp->ResetTimeScale();
        if (s->loadedFromSave)
        {
            Gff4::BlockRef root = g_clientExoApp->saveGame->GetRootStruct();
            WorldDatabase::Get()->ReadFromSave(&root);
            Gff4::BlockRef game;
            g_clientExoApp->saveGame->GetGameStateStruct(&game);
            if (game.block)
            {
                __declspec(align(16)) Gff4::BlockRef timer = game.GetStructField(Gff4::FieldId::SavegameWorldTimer);
                if (game.block)
                {
                    g_clientExoApp->worldTimer->Load(&timer);
                }
                if (!game.IsFieldUnset(Gff4::FieldId::SavegameEffectStartingID))
                {
                    CGameEffect::s_nextEffectId =
                        game.GetRawDword(Gff4::FieldId::SavegameEffectStartingID,
                                         reinterpret_cast<unsigned int *>(&CGameEffect::s_nextEffectId));
                }
                else
                {
                    CGameEffect::s_nextEffectId = 1;
                }
            }
        }
        else
        {
            CGameEffect::s_nextEffectId = 1;
        }
        s->SetGameLoadStep(GameLoadModuleResources);
        break;
    }
    case GameLoadModuleResources: {
        ModuleResourceManager *resources = g_clientExoApp->moduleResourceManager;
        resources->LoadModuleResources(ModuleName(state), false, true, true);
        g_clientExoApp->LoadModuleResources(ModuleName(state));
        SoundManager::Get()->SyncProjects();
        s->SetGameLoadStep(GameLoadOpenCampaign);
        break;
    }
    case GameLoadOpenCampaign:
        module = new CCModule(ModuleName(state));
        g_clientExoApp->moduleId = module->CGameObject_data.Get();
        module->OpenCampaignCif(ModuleName(state));
        s->SetGameLoadStep(GameLoadInitializeModule);
        break;
    case GameLoadInitializeModule: {
        bool female = false;
        if (s->loadedFromSave && g_clientExoApp && g_clientExoApp->saveGame)
        {
            Gff4::BlockRef pc = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
            if (pc.block)
            {
                Gff4::BlockRef appearance = pc.GetStructField(Gff4::FieldId::SavegameAppearance);
                if (appearance.block)
                {
                    unsigned char def = ScriptConst::GENDER_MALE;
                    if (appearance.GetUInt8(Gff4::FieldId::SavegameAppearanceGender, &def) ==
                        ScriptConst::GENDER_FEMALE)
                    {
                        female = true;
                    }
                }
            }
        }
        if (female)
        {
            g_tlkTable->SetGender(DAT_00AF1111);
        }
        else
        {
            g_tlkTable->SetGender(DAT_00AF1110);
        }
        int loaded = module->Load();
        if (loaded)
        {
            FailLoad(loaded);
        }
        else
        {
            s->SetGameLoadStep(GameLoadChooseArrival);
        }
        break;
    }
    case GameLoadChooseArrival: {
        hasStartupOverride = 0;
        if (!IsLoadedFromSave(s))
        {
            if (HasStartupCutscene(*EclipseGame::Get()))
            {
                ECBase::ECString tag;
                Math::Vector4f position(0.0f, 0.0f, 0.0f);
                EclipseGame *game = EclipseGame::Get();
                if (EC::Cutscene::ReadAreaTagAndLodPosition(&game->str144, &tag, &position))
                {
                    Gff4::StructReader row = module->GetAreaRowByTag(tag);
                    ECBase::ECString res = row.ReadWStringById(Gff4::FieldId::RimTreeNodeTag, ECBase::ECString());
                    if (res.size())
                    {
                        ArrivalPoint point(module->arrival);
                        reinterpret_cast<CResRef *>(&point.areaResRef)->SetFromWString(res);
                        point.areaTag = tag;
                        point.position = position;
                        point.waypointTag = g_emptyString;
                        module->arrival = point;
                    }
                }
                hasStartupOverride = 1;
            }
            if (StartAreaLength(*EclipseGame::Get()) != 0)
            {
                ECBase::ECString tag(EclipseGame::Get()->str17C);
                __declspec(align(16)) Gff4::StructReader row = module->GetAreaRowByTag(tag);
                ECBase::ECString res = row.ReadWStringById(Gff4::FieldId::RimTreeNodeTag, ECBase::ECString());
                if (res.size())
                {
                    ArrivalPoint point(module->arrival);
                    reinterpret_cast<CResRef *>(&point.areaResRef)->SetFromWString(res);
                    point.areaTag = tag;
                    point.waypointTag = g_emptyString;
                    module->arrival = point;
                }
                hasStartupOverride = 1;
            }
        }
        arrivalPoint = module->arrival;
        s->SetGameLoadStep(GameLoadCreateParty);
        break;
    }
    case GameLoadCreateParty: {
        unsigned int id = -1;
        if (s->loadedFromSave)
        {
            __declspec(align(16)) Gff4::BlockRef party;
            g_clientExoApp->saveGame->GetPartyListStruct(&party);
            unsigned int def = 0;
            id = party.GetRawDword(Gff4::FieldId::ObjectID, &def);
        }
        g_clientExoApp->player->CreateParty(id);
        s->SetGameLoadStep(GameLoadRestorePlayer);
        break;
    }
    case GameLoadRestorePlayer:
        if (!g_clientExoApp->player->LoadFromSavegame(0))
        {
            FailLoad(LoadFailureCharacter);
        }
        else
        {
            s->SetGameLoadStep(GameLoadPrepareSaveGame);
        }
        break;
    case GameLoadPrepareSaveGame:
        if (!s->loadedFromSave)
        {
            g_clientExoApp->NewSaveGame();
        }
        if (!hasStartupOverride && !s->loadedFromSave)
        {
            interruptible = true;
            g_clientExoApp->aiMaster->Update(0);
        }
        s->SetGameLoadStep(GameLoadReadAreaList);
        break;
    case GameLoadReadAreaList: {
        interruptible = false;
        if (screen == ScriptConst::GUI_LIGHT_LOADING)
        {
            SetScreen(ScriptConst::GUI_LOADING);
        }
        __declspec(align(16)) Gff4::StructReader row = module->GetAreaRowByTag(arrivalPoint.areaTag);
        if (row.dataPtr)
        {
            {
                ECBase::ECString res = row.ReadWStringById(Gff4::FieldId::RimTreeNodeTag, ECBase::ECString());
                CResRef *areaRef = reinterpret_cast<CResRef *>(&arrivalPoint.areaResRef);
                if (areaRef->NotEqualsWString(&res))
                {
                    areaRef->SetFromWString(res);
                    CCModule *loadedModule = g_clientExoApp->GetModule();
                    loadedModule->arrival = arrivalPoint;
                }
            }
            g_clientExoApp->GetModule()->CreateAreaList(&arrivalPoint.areaResRef);
            CSAreaList *areas = g_clientExoApp->GetModule()->areaList;
            if (!areas->ReadAreas((void *)1))
            {
                g_clientExoApp->GetModule()->DropAreaList();
            }
            else
            {
                s->SetGameLoadStep(GameLoadSelectResourceTree);
                break;
            }
        }
        FailLoad(LoadFailureArea);
        break;
    }
    case GameLoadSelectResourceTree: {
        ModuleResourceManager *m = g_clientExoApp->moduleResourceManager;
        if (m->rootTree)
        {
            m->SetCurrentTree(&arrivalPoint.areaTag);
            s->SetGameLoadStep(GameLoadUpdateResourceTree);
        }
        else
        {
            goto resetStep;
        }
        break;
    }
    case GameLoadUpdateResourceTree: {
        ModuleResourceManager *m = g_clientExoApp->moduleResourceManager;
        if (m->rootTree)
        {
            float dt = GetGameClock(EclipseGame::Get())->GetDeltaSeconds();
            if (m->Update(dt) == true)
            {
                s->SetGameLoadStep(GameLoadRestoreParty);
            }
        }
        else
        {
            goto resetStep;
        }
        break;
    }
    resetStep:
        s->SetGameLoadStep(GameLoadIdle);
        break;
    case GameLoadRestoreParty:
        if (s->loadedFromSave)
        {
            g_clientExoApp->GetParty()->Load();
        }
        s->SetGameLoadStep(GameLoadBuildAreas);
        break;
    case GameLoadBuildAreas: {
        int areasResult = module->LoadAreas();
        if (areasResult == AreaBatchComplete)
        {
            ReleaseGraphicsCaches();
            s->SetGameLoadStep(GameLoadRestoreAI);
        }
        else if (areasResult)
        {
            FailLoad(areasResult);
        }
        break;
    }
    case GameLoadRestoreAI:
        if (s->loadedFromSave)
        {
            Gff4::BlockRef game;
            g_clientExoApp->saveGame->GetGameStateStruct(&game);
            if (game.block)
            {
                Gff4::BlockRef ai = game.GetStructField(Gff4::FieldId::SavegameAIMaster);
                g_clientExoApp->aiMaster->Load(&ai);
            }
        }
        s->SetGameLoadStep(GameLoadSwitchToArrivalArea);
        break;
    case GameLoadSwitchToArrivalArea:
        SwitchToArrivalArea();
        s->SetGameLoadStep(GameLoadWaitForObjects);
        break;
    case GameLoadWaitForObjects:
        if (!IsAnyObjectLoading())
        {
            result = module->OnGameLoaded();
            if (result)
            {
                FailLoad(result);
                return;
            }
            else
            {
                s->SetGameLoadStep(GameLoadPlaceParty);
            }
        }
        break;
    case GameLoadPlaceParty:
        PlaceParty();
        g_clientExoApp->GetParty()->RestoreSelection();
        s->SetGameLoadStep(GameLoadClearAreaSaveFlags);
        break;
    case GameLoadClearAreaSaveFlags: {
        CSAreaList *list = g_clientExoApp->GetModule()->areaList;
        int count = list->GetEntryCount();
        for (int i = 0; i < count; ++i)
        {
            CCArea *area = static_cast<CCArea *>(list->GetAreaByIndex(i));
            if (area)
            {
                area->loadingFromSave = 0;
            }
        }
        s->SetGameLoadStep(GameLoadFinish);
        break;
    }
    case GameLoadFinish: {
        CSAreaList *list = g_clientExoApp->GetModule()->areaList;
        list->GetAreaById(g_clientExoApp->player->GetControlledCreatureAreaId());
        arrivalPoint.areaTag.Assign(L"");
        s->SetAreaStep(AreaLoadEnterExploreMode);
        SetLoadKind(LoadFinishArea);
        g_graphics->SetLoadingScreenRendering(false);
        g_clientExoApp->guiSystem->CacheInGameScenes();
        ReleaseGraphicsCaches();
        g_clientExoApp->SetPaused(false, false);
        if (!IsLogSuppressed() && EngineServices::Get())
        {
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x492, 0x16, L"Loading - End");
        }
        break;
    }
    }
}

// From src/GameModes/0x006C8420_GameModeLoading_UpdateLightLoading.cpp
// FUNCTION: 0x006C8420
void GameModeLoading::UpdateLightLoading()
{
    GameModeLoadingState *st = state;
    int fail = st->failCode;
    if (fail == 0)
    {
        ECBase::ECString a;
        switch (st->listSwapStep)
        {
        case ListSwapIdle:
        case ListSwapPrepareAreaSaves:
        case ListSwapWriteAreas:
        case ListSwapDropAreaList:
        case ListSwapReadAreaList:
        case ListSwapSelectResourceTree:
        case ListSwapUpdateResourceTree:
        case ListSwapBuildAreas:
        case ListSwapRestoreAreaState:
            return;
        case ListSwapPrepare:
            if (!IsLogSuppressed() && EngineServices::Get() != 0)
            {
                ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x708, 0x16,
                           L"Area Transition - Start");
            }
            loadPhase = 5;
            phaseStartTick = GetTickCount();
            SendLoadFrameRateTelemetry();
            g_clientExoApp->SetPaused(1, 0);
            ResetWorldForLoad();
            st->SetListSwapStep(ListSwapShowScreen);
            break;
        case ListSwapShowScreen:
            g_graphics->SetLoadingScreenRendering(true);
            st->SetListSwapStep(ListSwapSwitchToArrivalArea);
            break;
        case ListSwapSwitchToArrivalArea:
            SwitchToArrivalArea();
            st->SetListSwapStep(ListSwapPlaceParty);
            // fall through
        case ListSwapPlaceParty:
            if (!IsAnyObjectLoading())
            {
                if (EclipseGame::Get() != 0)
                {
                    int sum = 0;
                    CCArea *area = g_clientExoApp->GetModule()->CurrentArea();
                    if (area != 0)
                    {
                        CCArea *area2 = g_clientExoApp->GetModule()->CurrentArea();
                        ECBase::ECDynArray<unsigned int> *ids = &area2->objectIds;
                        unsigned int index = 0;
                        if (ids->size() > 0)
                        {
                            do
                            {
                                CClientExoApp *app = g_clientExoApp;
                                unsigned int *p = (unsigned int *)ids->At(index);
                                CCObject *obj = app->GetObjectById(*p);
                                if (obj != 0)
                                {
                                    unsigned char r = obj->ShouldShowInteractiveEffect();
                                    sum += r;
                                }
                                index = index + 1;
                            } while (index < ids->size());
                        }
                        ECBase::ECString b;
                        ECBase::ECString::Format(&b, L"%s/%d", area->tag.c_str(), sum);
                        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x494e4c54, &b, 0);
                    }
                }
                PlaceParty();
                updateLod = true;
                st->SetListSwapStep(ListSwapFinish);
            }
            break;
        case ListSwapFinish:
            g_clientExoApp->SetPaused(0, 0);
            arrivalPoint.areaTag.Assign(L"");
            st->SetAreaStep(AreaLoadEnterExploreMode);
            SetLoadKind(LoadFinishArea);
            if (!IsLogSuppressed() && EngineServices::Get() != 0)
            {
                ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x769, 0x16,
                           L"Area Transition - End");
            }
            break;
        }
    }
}

// From src/GameModes/0x006C8720_GameModeLoading_RemovePartyFromArea.cpp
// FUNCTION: 0x006C8720
void GameModeLoading::RemovePartyFromArea()
{
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        ECBase::ECDynArray<unsigned int> ids(*party->poolMembers.GetValueAddress());
        unsigned int n = ids.InlineSize();
        unsigned int i = 0;
        if (n > 0)
        {
            do
            {
                unsigned int *p = (ids.RawFirst() != 0 && i < (unsigned int)(ids.RawLast() - ids.RawFirst()))
                                      ? ids.RawFirst() + i
                                      : &ECBase::ECDynArray<unsigned int>::s_default;
                CCCreature *c = g_clientExoApp->GetCreatureById(*p);
                if (c != 0)
                {
                    c->RemoveFromArea();
                }
                i = i + 1;
            } while (i < n);
        }
    }
}

// From src/GameModes/0x006C8800_GameModeLoading_UpdateAreaListSwap.cpp
// FUNCTION: 0x006C8800
void GameModeLoading::UpdateAreaListSwap()
{
    GameModeLoadingState *loadingState = state;
    if (loadingState->GetFailCode())
    {
        return;
    }
    switch (loadingState->GetListSwapStep())
    {
    case ListSwapIdle:
        goto done;
    case ListSwapPrepare: {
        if (!IsLogSuppressed() && EngineServices::Get())
        {
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x5af, 0x16,
                       L"Area List Swap - Start");
        }
        loadPhase = 4;
        phaseStartTick = GetTickCount();
        if (!g_clientExoApp->saveGame)
        {
            break;
        }
        EclipseGame *game = EclipseGame::Get();
        int frames = game->frameCount;
        game->frameCount = 0;
        unsigned elapsed = GetTickCount() - loadStartTick;
        float fps = frames / ((float)elapsed / 1000.0);
        if (EclipseGame::Get())
        {
            ECBase::ECString text;
            ECBase::ECString::Format(&text, L"%f", fps);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'HFMR', &text, 0);
        }
        if (EclipseGame::Get())
        {
            int count = 0;
            CCArea *area = g_clientExoApp->GetModule()->CurrentArea();
            if (area)
            {
                ECBase::ECDynArray<unsigned> *ids = &GetAreaObjectIds(g_clientExoApp->GetModule()->CurrentArea());
                unsigned i = 0;
                for (; i < ids->size(); ++i)
                {
                    CClientExoApp *app = g_clientExoApp;
                    CCObject *obj = app->GetObjectById(*(unsigned *)ids->At(i));
                    if (obj)
                    {
                        count += obj->ShouldShowInteractiveEffect();
                    }
                }
                ECBase::ECString text(area->tag);
                text = text.Left(text.find(L'_', 0) + 1) + (long)count;
                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'INLT', &text, 0);
            }
        }
        CameraControllerExplore *camera = g_clientExoApp->gameModeController->cameraController;
        if (camera)
        {
            camera->SendCameraTelemetry();
        }
        RemovePartyFromArea();
        AIMaster *ai = g_clientExoApp->aiMaster;
        if (ai)
        {
            ai->Update(0);
        }
        g_clientExoApp->SetPaused(true, false);
        NotifyGuiLoadStarted();
        loadingState->SetListSwapStep(ListSwapShowScreen);
        break;
    }
    case ListSwapShowScreen:
        g_graphics->SetLoadingScreenRendering(true);
        loadingState->SetListSwapStep(ListSwapPrepareAreaSaves);
        break;
    case ListSwapPrepareAreaSaves:
        if (!g_clientExoApp->saveGame->IsFileValid() && !saveFailed)
        {
            saveFailed = true;
        }
        {
            CSAreaList *list = GetModuleAreaList(g_clientExoApp->GetModule());
            if (list)
            {
                list->PrepareSaveStructs();
            }
        }
        loadingState->SetListSwapStep(ListSwapWriteAreas);
        break;
    case ListSwapWriteAreas: {
        CSAreaList *list = GetModuleAreaList(g_clientExoApp->GetModule());
        if (!list || !list->WriteNextAreaToSave())
        {
            if (!g_clientExoApp->saveGame->IsFileValid() && !saveFailed)
            {
                saveFailed = true;
            }
            loadingState->SetListSwapStep(ListSwapDropAreaList);
        }
        break;
    }
    case ListSwapDropAreaList:
        g_clientExoApp->GetModule()->DropAreaList();
        SoundManager::Get()->SyncProjects();
        loadingState->SetListSwapStep(ListSwapReadAreaList);
        break;
    case ListSwapReadAreaList:
        g_clientExoApp->GetModule()->CreateAreaList(&arrivalPoint.areaResRef);
        if (!GetModuleAreaList(g_clientExoApp->GetModule())->ReadAreas((void *)1))
        {
            g_clientExoApp->GetModule()->DropAreaList();
            FailLoad(LoadFailureArea);
        }
        else
        {
            loadingState->SetListSwapStep(ListSwapSelectResourceTree);
            ReleaseGraphicsCaches();
        }
        break;
    case ListSwapSelectResourceTree: {
        ModuleResourceManager *m = g_clientExoApp->moduleResourceManager;
        if (m->rootTree)
        {
            SetCurrentTreeStr(m, LoadingTreeName(arrivalPoint.areaTag.c_str()));
            loadingState->SetListSwapStep(ListSwapUpdateResourceTree);
        }
        else
        {
            goto resetStep;
        }
        break;
    }
    case ListSwapUpdateResourceTree: {
        ModuleResourceManager *m = g_clientExoApp->moduleResourceManager;
        if (m->rootTree)
        {
            float seconds = GetGameClock(EclipseGame::Get())->GetDeltaSeconds();
            if (m->Update(seconds) == true)
            {
                loadingState->SetListSwapStep(ListSwapBuildAreas);
            }
        }
        else
        {
            goto resetStep;
        }
        break;
    }
    resetStep:
        loadingState->SetListSwapStep(ListSwapIdle);
        break;
    case ListSwapBuildAreas: {
        int result = GetModuleAreaList(g_clientExoApp->GetModule())->LoadAreas();
        switch (result)
        {
        case AreaBatchPending:
            break;
        case AreaBatchComplete:
            loadingState->SetListSwapStep(ListSwapSwitchToArrivalArea);
            break;
        default:
            FailLoad(result);
        }
        break;
    }
    case ListSwapSwitchToArrivalArea:
        SwitchToArrivalArea();
        loadingState->SetListSwapStep(ListSwapRestoreAreaState);
        break;
    case ListSwapRestoreAreaState:
        if (!IsAnyObjectLoading())
        {
            g_clientExoApp->GetModule()->RestoreStateOnAreas();
            loadingState->SetListSwapStep(ListSwapClearAreaSaveFlags);
        }
        break;
    case ListSwapClearAreaSaveFlags: {
        CSAreaList *list = GetModuleAreaList(g_clientExoApp->GetModule());
        int count = list->GetEntryCount();
        int i = 0;
        for (; i < count; ++i)
        {
            CCArea *a = (CCArea *)list->GetAreaByIndex(i);
            if (a)
            {
                a->loadingFromSave = 0;
            }
        }
        loadingState->SetListSwapStep(ListSwapPlaceParty);
        break;
    }
    case ListSwapPlaceParty:
        PlaceParty();
        loadingState->SetListSwapStep(ListSwapFinish);
        break;
    case ListSwapFinish:
        g_clientExoApp->SetPaused(false, false);
        arrivalPoint.areaTag.Assign(L"");
        loadingState->SetAreaStep(AreaLoadEnterExploreMode);
        SetLoadKind(LoadFinishArea);
        if (!IsLogSuppressed() && EngineServices::Get())
        {
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x6e3, 0x16,
                       L"Area List Swap - End");
        }
        break;
    }
done:;
}

static __forceinline unsigned CutsceneLength(const EclipseGame &game)
{
    return game.str144.GetLength();
}

static __forceinline void SetAreaEventType(CScriptEvent *event, unsigned char fromSave)
{
    event->type = fromSave == 1 ? ScriptConst::EVENT_TYPE_AREALOADSAVE_POSTLOADEXIT
                                : ScriptConst::EVENT_TYPE_AREALOAD_POSTLOADEXIT;
}

// FUNCTION: 0x006C8EF0
void GameModeLoading::AreaLoadSteps()
{
    g_graphics->SetLoadingScreenRendering(false);
    GameModeLoadingState *s = state;
    switch (s->areaStep)
    {
    case AreaLoadIdle:
        return;
    case AreaLoadEnterExploreMode:
        loadEndTick = GetTickCount();
        g_clientExoApp->GetWorldMap()->RefreshPlayerPins();
        RegisterAreaToken();
        g_clientExoApp->gameModeController->SetGameMode(ScriptConst::GM_EXPLORE, 1, 0);
        GameModeController::RequestCameraReset(g_clientExoApp->gameModeController->modes[ScriptConst::GM_EXPLORE]);
        s->SetAreaStep(AreaLoadNotifyWorldMap);
        break;
    case AreaLoadNotifyWorldMap: {
        WorldMap *map;
        if (screen == ScriptConst::GUI_WORLD_MAP && (map = g_clientExoApp->GetWorldMap()) && map->IsTravelInProgress())
            map->RaisePostTransitionEvent();
        s->SetAreaStep(AreaLoadRaiseSpecialEvent);
        break;
    }
    case AreaLoadRaiseSpecialEvent: {
        const EclipseGame &game = *EclipseGame::Get();
        CCPlayer *p;
        CCCreature *c;
        CCArea *a;
        if (game.str144.GetLength() == 0 && (p = g_clientExoApp->player) && (c = p->GetControlledCreature()) &&
            (a = c->Area()))
            a->RaiseAreaLoadSpecialEvent(p, s->loadedFromSave);
        s->SetAreaStep(AreaLoadRaisePreloadExitEvent);
        break;
    }
    case AreaLoadRaisePreloadExitEvent: {
        CCPlayer *p = g_clientExoApp->player;
        CCCreature *c = 0;
        AIMaster *ai = 0;
        if (p)
        {
            c = p->GetControlledCreature();
            ai = g_clientExoApp->aiMaster;
        }
        if (ai && c && c->GetArea())
        {
            CScriptEvent *e = new CScriptEvent;
            e->type = s->loadedFromSave == 1 ? ScriptConst::EVENT_TYPE_AREALOADSAVE_PRELOADEXIT
                                             : ScriptConst::EVENT_TYPE_AREALOAD_PRELOADEXIT;
            e->creator = c->CGameObject_data.Get();
            CCArea *owner = c->GetArea();
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, g_clientExoApp->player->playerId,
                                                        owner->CGameObject_data.Get(), 10, e);
            g_clientExoApp->aiMaster->Update(0);
        }
        s->SetAreaStep(AreaLoadUpdateObjects);
        break;
    }
    case AreaLoadUpdateObjects: {
        if (g_clientExoApp->aiMaster && CutsceneLength(*EclipseGame::Get()) == 0)
        {
            g_clientExoApp->aiMaster->UpdateObjects();
            g_clientExoApp->aiMaster->Update(0);
            CCArea *a = g_clientExoApp->GetControlledCreatureArea();
            if (a)
                a->CreatePoolCreatures();
        }
        s->SetAreaStep(AreaLoadWaitForRooms);
        break;
    }
    case AreaLoadWaitForRooms: {
        updateLod = true;
        CCArea *a = g_clientExoApp->GetModule()->CurrentArea();
        a->chunkManager_658->Update();
        if (a->chunkManager_658->CountPendingRooms() > 0)
        {
            g_clientExoApp->SetPaused(true, false);
            break;
        }
        g_clientExoApp->SetPaused(false, false);
        s->SetAreaStep(AreaLoadWaitForTravel);
    }
    case AreaLoadWaitForTravel: {
        if (screen == ScriptConst::GUI_WORLD_MAP)
        {
            GUI::GUIWorldMap *m =
                static_cast<GUI::GUIWorldMap *>(g_clientExoApp->guiSystem->Scene(ScriptConst::GUI_WORLD_MAP));
            if (m->shown && !m->PollTravelDone())
            {
                g_clientExoApp->SetPaused(true, false);
                break;
            }
            g_clientExoApp->SetPaused(false, false);
        }
        s->SetAreaStep(AreaLoadFinish);
    }
    case AreaLoadFinish: {
        CCCreature *c;
        CCPlayer *p = g_clientExoApp->player;
        if (p && (c = p->GetControlledCreature(), g_clientExoApp->aiMaster) && c && c->GetArea())
        {
            CScriptEvent *e = new CScriptEvent;
            SetAreaEventType(e, s->loadedFromSave);
            e->creator = c->CGameObject_data.Get();
            CCArea *owner = c->GetArea();
            int ownerId = owner->CGameObject_data.Get();
            CCPlayer *player = g_clientExoApp->player;
            int playerId = player->playerId;
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, playerId, ownerId, 10, e);
            g_clientExoApp->aiMaster->Update(0);
        }
        g_clientExoApp->GetModule()->levelLoaded = true;
        SetLoadKind(LoadIdle);
        CCArea *a = g_clientExoApp->GetModule()->CurrentArea();
        if (a)
        {
            a->SetSceneActive(true);
            a->SetSoundsAndMusicActive(true);
            a->ApplyEffectsAfterLoad();
        }
        if (EclipseGame::Get()->GetStartupScript().size() > 0)
        {
            if (!g_clientExoApp->RunScriptOnControlledCreature(&EclipseGame::Get()->GetStartupScript()))
                EclipseGame::Get()->Shutdown();
            EclipseGame::Get()->SetStartupScript(g_emptyString);
        }
        if (a && g_clientExoApp->GetParty())
        {
            ECBase::ECDynArray<int> rooms(0);
            g_clientExoApp->GetParty()->GatherMemberRooms(&rooms, true);
            a->RoomsSeen(&rooms);
        }
        if (CutsceneLength(*EclipseGame::Get()) > 0)
        {
            GameModeCutsceneData *d =
                static_cast<GameModeCutsceneData *>(GameModeCutsceneData::Create(&EclipseGame::Get()->str144));
            if (d)
            {
                const EclipseGame &game = *EclipseGame::Get();
                if (game.str160.GetLength() > 0 && d->player4)
                    d->player4->SetStageByTag(EclipseGame::Get()->str160);
                g_clientExoApp->gameModeController->SetGameMode(ScriptConst::GM_CUTSCENE, 1, d);
            }
        }
        if (EclipseGame::Get())
        {
            ResRef r = a->GetResRef();
            ECBase::ECString name(r.ToCString());
            ECBase::ECString left = name.Left(15);
            ECBase::ECString right = name.CheckedSubstring(15u, ~0u);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x4d415241, &left, 0);
            if (right.size())
                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x4d415242, &right, 0);
        }
        EclipseGame::Get()->frameCount = 0;
        loadStartTick = GetTickCount();
        break;
    }
    }
}

// From src/GameModes/0x006C9680_GameModeLoading_Update.cpp
// FUNCTION: 0x006C9680
void GameModeLoading::Update(float dt)
{
    switch (loadKind)
    {
    case LoadFromSave:
    case LoadNewGame:
        UpdateGameLoad();
        GameMode::Update(dt);
        return;
    case LoadWriteSave:
        Worker(dt);
        GameMode::Update(dt);
        return;
    case LoadAreaListSwap:
        UpdateAreaListSwap();
        GameMode::Update(dt);
        return;
    case LoadLightAreaTransition:
        UpdateLightLoading();
        GameMode::Update(dt);
        return;
    case LoadFinishArea:
        AreaLoadSteps();
        GameMode::Update(dt);
        return;
    case LoadResolveArrival:
        UpdateAreaTransition();
        break;
    }
    GameMode::Update(dt);
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModeLoading::TakesData()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameModeLoading::UpdatesModule()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GameModeLoading::RegisterMessageHandlers()
{
}

// the exe folds this body with GameModeExplore::SetLodBandEdges (0x0070AB10)
extern LodManager g_lodManager;

void GameModeLoading::SetLodBandEdges()
{
    GameMode::SetLodBandEdges();
    g_lodManager.skipDistanceScale = true;
}

// FUNCTION: 0x00AD14B0 `dynamic initializer for 'DAT_00c356a0''
// FUNCTION: 0x00AD71C0 `dynamic atexit destructor for 'DAT_00c356a0''
MapWithDescriptor DAT_00c356a0((LocString()));
// FUNCTION: 0x00AD14E0 `dynamic initializer for 'DAT_00c356d8''
// FUNCTION: 0x00AD71D0 `dynamic atexit destructor for 'DAT_00c356d8''
MapWithDescriptor DAT_00c356d8((LocString()));
// FUNCTION: 0x00AD1510 `dynamic initializer for 'DAT_00c35710''
// FUNCTION: 0x00AD71E0 `dynamic atexit destructor for 'DAT_00c35710''
MapWithDescriptor DAT_00c35710((LocString()));
// FUNCTION: 0x00AD1540 `dynamic initializer for 'DAT_00c35748''
// FUNCTION: 0x00AD71F0 `dynamic atexit destructor for 'DAT_00c35748''
MapWithDescriptor DAT_00c35748((LocString()));
