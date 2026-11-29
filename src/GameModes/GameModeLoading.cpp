#include <new>
#include <vector>
template <> unsigned int std::vector<unsigned int>::size() const;
template <> void std::vector<unsigned int>::_Tidy() throw();
#include "GameModeLoading.h"
#include "GameModeLoadingData.h"
#include "GameModePregameData.h"
#include "GameModeLoadingState.h" // verified class header (tools/adopt.py)
#include "AIMaster.h"
#include "CCArea.h"
#include "CAmbientDialogManager.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CCObject.h"
#include "CResRef.h"
#include "Gff4/StructReader.h"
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
#include "Stub.h"
#include "WorldMap.h"
#include <vector>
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
#include "Multithreading/SynchSafeDeleteQueue.h" // verified class header (tools/adopt.py)
#include "Graphics/MaterialStateManager.h"       // verified class header (tools/adopt.py)
#include "Graphics/MaterialManager.h"            // verified class header (tools/adopt.py)
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Eclipse/IGraphics.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "Math/Vector3.h"
#include "TexManager/TextureManager.h"
#include "CTlkTable.h"
#include "WorldDatabase.h"
#include "EC/WorldTimer.h"
#include "CGameEffect.h"
#include "Gff4/BlockRef.h"

extern Eclipse::IGraphics *g_graphics;
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(const ECBase::ECDynArray<unsigned int> &other);

class CProjectileManager;

extern CClientExoApp *g_clientExoApp;
extern ECBase::ECString g_emptyString;

void *GetControlledCreature();

extern "C" DWORD __stdcall GetTickCount();
extern CTlkTable *g_tlkTable;
extern bool DAT_00AF1110;
extern bool DAT_00AF1111;

namespace EC
{
namespace Cutscene
{
char __cdecl ReadAreaTagAndLodPosition(void *resourceName, ECBase::ECString *outAreaTag,
                                       Math::Vector4f *outLodPosition);
}
} // namespace EC

Messages::ClassInfo GameModeLoading::s_classInfo;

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
    TexManager::TextureManager::Get()->FUN_00845A50();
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

// From src/GameModes/0x006C57C0_GameModeLoading_GameModeLoading.cpp
// FUNCTION: 0x006C57C0
GameModeLoading::GameModeLoading(int a, void *b) : GameMode(a, b), loadKind(1), field134()
{
    unk138 = a;
    interruptible = false;
    screen = -1;
    modeNumber = 9;
    field13C = 0;
    field140 = 0;
    field144 = 0;
    disablesSaving = 1;
    enablesSaving = 0;
    GameModeLoadingState *p = new GameModeLoadingState();
    state = p;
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
    if (s != -1)
    {
        g_clientExoApp->guiSystem->ShowScene(s);
    }
    if (loadKind == 3)
    {
        GameModeController *c = g_clientExoApp->gameModeController;
        int pm = c->previousMode;
        if (pm == 5 || pm == 4)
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
    if (s != -1)
    {
        g_clientExoApp->guiSystem->CloseScene(s);
        screen = -1;
    }
    GameMode::Leave(arg);
}

// From src/GameModes/0x006C5A60_GameModeLoading_FailLoad.cpp
#pragma code_seg(push, ".text$FailLoad")
// FUNCTION: 0x006C5A60
void GameModeLoading::FailLoad(int code)
{
    GameModeLoadingState *st = state;
    unsigned int stringId = 0;
    switch (GetLoadKind())
    {
    case 2:
    case 8:
        stringId = 0x609f6;
        break;
    case 4:
    case 5:
    case 7:
        stringId = 0x609f8;
        break;
    }
    ECBase::ECString text;
    switch (code)
    {
    case 0x11:
        text.Assign(L"COULD NOT LOAD IFO");
        break;
    case 0x12:
        text.Assign(L"LOAD AREA FAILED");
        break;
    case 0x21:
        stringId = 0x5b697;
        text.Assign(L"BAD SAVE GAME");
        break;
    case 0x22:
        stringId = 0x609f7;
        text.Assign(L"VERSION MISMATCH");
        break;
    case 0x23:
        stringId = 0x609f7;
        text.Assign(L"FAILED CHARACTER LOAD");
        break;
    }
    g_clientExoApp->UnloadModule();
    g_clientExoApp->DeleteSaveGame();
    st->failCode = code;
    SetLoadKind(0);
    PopupData *popup = 0;
    if (stringId != 0)
    {
        popup = new PopupData();
        popup->first.SetStringId(stringId);
        reinterpret_cast<unsigned char &>(popup->pad138) = 0;
        popup->locs28[0].SetStringId(0x4f76b);
        popup->slots[0].Assign(L"GUI.DialogBoxClosed");
    }
    void *storage = ::operator new(sizeof(GameModePregameData));
    GameModePregameData *data;
    if (storage != 0)
    {
        data = new (storage) GameModePregameData;
        data->unk4 = -1;
        data->popup = popup;
    }
    else
    {
        data = 0;
    }
    g_clientExoApp->SetGameMode(8, 0, data);
}
#pragma code_seg(pop)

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
                __declspec(align(16)) struct Vec4
                {
                    float x, y, z, w;
                };
                Vec4 fac;
                Vec4 arrPos;
                Vec4 zneg;
                Vec4 creaturePos;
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
                            float *p = ((Stub *)room)->GetVector3_0xF0(&zneg.x);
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
    // 0x00442940: a shared stub calling slot 1
    // (CProjectileManager::RemoveAllProjectiles) of its this
    reinterpret_cast<Stub *>(g_clientExoApp->projectileManager)->TailCallVirtual_0x4();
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
    DWORD elapsed = GetTickCount() - field150;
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
        if (old != -1)
        {
            g_clientExoApp->guiSystem->CloseScene(old);
        }
        screen = newScreen;
        if (newScreen != -1)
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
    GUI::GUIScene *worldMapScene = g_clientExoApp->guiSystem->Scene(0x10);
    if (worldMapScene->shown)
    {
        WorldMap *worldMap = g_clientExoApp->GetWorldMap();
        // GetTravelState returns the attribute value in EAX at 0x00700160.
        typedef int (WorldMap::*TravelState)();
        if ((worldMap->*reinterpret_cast<TravelState>(&WorldMap::GetTravelState))() != 0)
        {
            static_cast<GameModeGUI *>(g_clientExoApp->gameModeController->modes[3])->unk95 = 0;
            SetScreen(0x10);
            GUI::GUIBookback *bookback = static_cast<GUI::GUIBookback *>(g_clientExoApp->guiSystem->Scene(0x3b));
            if (bookback != 0)
                bookback->SetShowBlack(true);
            return true;
        }
    }
    return false;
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

// From src/GameModes/0x006C6190_GameModeLoading_RegisterClass.cpp
#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x006C6190
int GameModeLoading::RegisterClass()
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
#pragma warning(pop)

// From
// src/GameModes/0x006C61E0_GameModeLoading_GameModeLoading_constGameModeLoading.cpp
// FUNCTION: 0x006C61E0
GameModeLoading::GameModeLoading(const GameModeLoading &other)
    : GameMode(other), loadKind(other.loadKind), arrivalPoint(other.arrivalPoint), state(other.state),
      field134(other.field134)
{
    unk138 = other.unk138;
    field13C = other.field13C;
    field140 = other.field140;
    field144 = other.field144;
    interruptible = other.interruptible;
    field149 = other.field149;
    saveFailed = other.saveFailed;
    updateLod = other.updateLod;
    screen = other.screen;
    field150 = other.field150;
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
    case 2:
    case 8:
        state->Begin();
        ((Stub *)state)->SetDword_0x64(1);
        SetScreen(0xe);
        return true;
    case 3:
        state->Begin();
        ((Stub *)state)->SetDword_0x70(1);
        SetScreen(0x24);
        return true;
    case 4:
        state->Begin();
        ((Stub *)state)->SetDword_0x6C(1);
        if (!UseWorldMapAsScreen())
        {
            SetScreen(0xe);
        }
        break;
    case 5:
        state->Begin();
        ((Stub *)state)->SetDword_0x6C(1);
        if (!UseWorldMapAsScreen())
        {
            SetScreen(0x21);
        }
        return true;
    case 6:
        BeginFade();
        return true;
    case 7:
        UseWorldMapAsScreen();
        state->Begin();
        return true;
    case 0:
    case 1:
        state->begun = false;
        return true;
    default:
        return false;
    }
    return true;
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
    if (kind == 3)
    {
        GameModeController *gmc = g_clientExoApp->gameModeController;
        int count = gmc->requestQueue.size();
        if (count != 0 && r->saveKind != 3)
        {
            return false;
        }
        if (gmc->modes[*(int *)gmc->baseRequest.unk0]->enablesSaving == 0)
        {
            return false;
        }
    }
    GameModeLoadingState *volatile &vst =
        *(GameModeLoadingState *volatile *)&this->state; // the exe re-reads state at each use
    switch (kind)
    {
    case 2:
    case 8:
        this->SetLoadKind(kind);
        vst->loadedFromSave = r->flag8;
        {
            ECBase::ECString *dst = &vst->moduleName;
            dst->operator=(reinterpret_cast<const ECBase::ECString &>(r->moduleName));
        }
        return true;
    case 4:
    case 5:
    case 7:
        this->SetLoadKind(kind);
        this->arrivalPoint.operator=(&r->arrivalPoint);
        return true;
    case 3:
        this->SetLoadKind(kind);
        vst->saveSlot = r->saveSlot;
        this->state->saveKind = r->saveKind;
        vst->copyToPath = reinterpret_cast<const ECBase::ECString &>(r->copyToPath);
        {
            ECBase::ECString *dst = &vst->saveName;
            dst->operator=(reinterpret_cast<const ECBase::ECString &>(r->saveName));
        }
        return true;
    }
    return false;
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
        CCCreature *creature = g_clientExoApp->GetCreatureById(members[i]);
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

namespace
{
// ReadWStringById constructs its ECString in caller-provided storage.
class ArrivalResourceName
{
  public:
    __forceinline ArrivalResourceName(Gff4::StructReader &row, unsigned int id, const ECBase::ECString &fallback,
                                      ECBase::ECString *&result)
    {
        result = static_cast<ECBase::ECString *>(
            row.ReadWStringById(storage, id, const_cast<ECBase::ECString *>(&fallback)));
    }

    __forceinline ~ArrivalResourceName()
    {
        reinterpret_cast<ECBase::ECString *>(storage)->~ECString();
    }

  private:
    unsigned int storage[sizeof(ECBase::ECString) / sizeof(unsigned int)];
};
} // namespace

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
    ECBase::ECString *name;
    areaRef->SetFromWString((ArrivalResourceName(row, 0xcdd, ECBase::ECString(), name), *name));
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
                    SetLoadKind(5);
                    result = true;
                }
            }
        }
        else
        {
            SetLoadKind(4);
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
                SetLoadKind(1);
            }
        }
        else
        {
            FailLoad(0x12);
        }
    }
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
    case 0:
        return;
    case 1:
        if (!Stub::ReturnFalse() && EngineServices::Get())
        {
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x27f, 0x16, L"Loading - Start");
        }
        ReleaseGraphicsCaches();
        field13C = 2;
        field140 = GetTickCount();
        g_clientExoApp->SetPaused(true, false);
        saveFailed = 0;
        EclipseGame::Get()->f1E8 = 1;
        if (EclipseGame::Get())
        {
            ECBase::ECString name(ModuleName(state));
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'MMOD', &name, 0);
            if (loadKind == 8)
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
        s->SetGameLoadStep(2);
        break;
    case 2:
        g_graphics->SetLoadingScreenRendering(true);
        s->SetGameLoadStep(3);
        break;
    case 3:
        g_clientExoApp->UnloadModule();
        ReleaseGraphicsCaches();
        if (!s->loadedFromSave)
        {
            g_clientExoApp->DeleteSaveGame();
        }
        s->SetGameLoadStep(4);
        break;
    case 4:
        WorldDatabase::Get()->Reset(true);
        s->SetGameLoadStep(5);
        break;
    case 5: {
        if (s->loadedFromSave && !g_clientExoApp->saveGame->ParseData())
        {
            FailLoad(0x21);
            break;
        }
        g_clientExoApp->ResetTimeScale();
        if (s->loadedFromSave)
        {
            Gff4::BlockRef root = g_clientExoApp->saveGame->GetRootStruct();
            WorldDatabase::Get()->ReadFromSave(&root);
            Gff4::BlockRef game = g_clientExoApp->saveGame->GetGameStateStruct();
            if (game.block)
            {
                __declspec(align(16)) Gff4::BlockRef timer = game.GetStructField(0x413c);
                if (game.block)
                {
                    g_clientExoApp->worldTimer->Load(&timer);
                }
                if (!game.IsFieldUnset(0x40f2))
                {
                    CGameEffect::s_nextEffectId =
                        game.GetRawDword(0x40f2, reinterpret_cast<unsigned int *>(&CGameEffect::s_nextEffectId));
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
        s->SetGameLoadStep(6);
        break;
    }
    case 6: {
        ModuleResourceManager *resources = g_clientExoApp->moduleResourceManager;
        resources->LoadModuleResources(ModuleName(state), false, true, true);
        g_clientExoApp->LoadModuleResources(ModuleName(state));
        SoundManager::Get()->SyncProjects();
        s->SetGameLoadStep(7);
        break;
    }
    case 7:
        module = new CCModule(ModuleName(state));
        g_clientExoApp->moduleId = module->CGameObject_data.Get();
        module->OpenCampaignCif(ModuleName(state));
        s->SetGameLoadStep(8);
        break;
    case 8: {
        bool female = false;
        if (s->loadedFromSave && g_clientExoApp && g_clientExoApp->saveGame)
        {
            Gff4::BlockRef pc = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
            if (pc.block)
            {
                Gff4::BlockRef appearance = pc.GetStructField(0x3fc0);
                if (appearance.block)
                {
                    unsigned char def = 1;
                    if (appearance.GetUInt8(0x3fc2, &def) == 2)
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
            s->SetGameLoadStep(9);
        }
        break;
    }
    case 9: {
        field149 = 0;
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
                    ECBase::ECString res = row.ReadWStringById(0xcdd, ECBase::ECString());
                    if (res.size())
                    {
                        ArrivalPoint point(module->arrival);
                        reinterpret_cast<CResRef *>(&point.areaResRef)->SetFromWString(res);
                        point.areaTag = tag;
                        point.position = position;
                        point.waypointTag = g_emptyString;
                        module->arrival = &point;
                    }
                }
                field149 = 1;
            }
            if (StartAreaLength(*EclipseGame::Get()) != 0)
            {
                ECBase::ECString tag(EclipseGame::Get()->str17C);
                __declspec(align(16)) Gff4::StructReader row = module->GetAreaRowByTag(tag);
                ECBase::ECString res = row.ReadWStringById(0xcdd, ECBase::ECString());
                if (res.size())
                {
                    ArrivalPoint point(module->arrival);
                    reinterpret_cast<CResRef *>(&point.areaResRef)->SetFromWString(res);
                    point.areaTag = tag;
                    point.waypointTag = g_emptyString;
                    module->arrival = &point;
                }
                field149 = 1;
            }
        }
        arrivalPoint = &module->arrival;
        s->SetGameLoadStep(10);
        break;
    }
    case 10: {
        unsigned int id = -1;
        if (s->loadedFromSave)
        {
            __declspec(align(16)) Gff4::BlockRef party = g_clientExoApp->saveGame->GetPartyListStruct();
            unsigned int def = 0;
            id = party.GetRawDword(0x17, &def);
        }
        g_clientExoApp->player->CreateParty(id);
        s->SetGameLoadStep(11);
        break;
    }
    case 11:
        if (!g_clientExoApp->player->LoadFromSavegame(0))
        {
            FailLoad(0x23);
        }
        else
        {
            s->SetGameLoadStep(12);
        }
        break;
    case 12:
        if (!s->loadedFromSave)
        {
            g_clientExoApp->NewSaveGame();
        }
        if (!field149 && !s->loadedFromSave)
        {
            interruptible = true;
            g_clientExoApp->aiMaster->Update(0);
        }
        s->SetGameLoadStep(13);
        break;
    case 13: {
        interruptible = false;
        if (screen == 0x21)
        {
            SetScreen(14);
        }
        __declspec(align(16)) Gff4::StructReader row = module->GetAreaRowByTag(arrivalPoint.areaTag);
        if (row.dataPtr)
        {
            {
                ECBase::ECString res = row.ReadWStringById(0xcdd, ECBase::ECString());
                CResRef *areaRef = reinterpret_cast<CResRef *>(&arrivalPoint.areaResRef);
                if (areaRef->NotEqualsWString(&res))
                {
                    areaRef->SetFromWString(res);
                    CCModule *loadedModule = g_clientExoApp->GetModule();
                    loadedModule->arrival = &arrivalPoint;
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
                s->SetGameLoadStep(14);
                break;
            }
        }
        FailLoad(0x12);
        break;
    }
    case 14: {
        ModuleResourceManager *m = g_clientExoApp->moduleResourceManager;
        if (m->rootTree)
        {
            m->SetCurrentTree(&arrivalPoint.areaTag);
            s->SetGameLoadStep(15);
        }
        else
        {
            goto resetStep;
        }
        break;
    }
    case 15: {
        ModuleResourceManager *m = g_clientExoApp->moduleResourceManager;
        if (m->rootTree)
        {
            float dt = GetGameClock(EclipseGame::Get())->GetDeltaSeconds();
            if (m->Update(dt) == true)
            {
                s->SetGameLoadStep(16);
            }
        }
        else
        {
            goto resetStep;
        }
        break;
    }
    resetStep:
        s->SetGameLoadStep(0);
        break;
    case 16:
        if (s->loadedFromSave)
        {
            g_clientExoApp->GetParty()->Load();
        }
        s->SetGameLoadStep(17);
        break;
    case 17: {
        int areasResult = module->LoadAreas();
        if (areasResult == 1)
        {
            ReleaseGraphicsCaches();
            s->SetGameLoadStep(18);
        }
        else if (areasResult)
        {
            FailLoad(areasResult);
        }
        break;
    }
    case 18:
        if (s->loadedFromSave)
        {
            Gff4::BlockRef game = g_clientExoApp->saveGame->GetGameStateStruct();
            if (game.block)
            {
                Gff4::BlockRef ai = game.GetStructField(0x40fc);
                g_clientExoApp->aiMaster->Load(&ai);
            }
        }
        s->SetGameLoadStep(19);
        break;
    case 19:
        SwitchToArrivalArea();
        s->SetGameLoadStep(20);
        break;
    case 20:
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
                s->SetGameLoadStep(21);
            }
        }
        break;
    case 21:
        PlaceParty();
        g_clientExoApp->GetParty()->RestoreSelection();
        s->SetGameLoadStep(22);
        break;
    case 22: {
        CSAreaList *list = g_clientExoApp->GetModule()->areaList;
        int count = list->GetEntryCount();
        for (int i = 0; i < count; ++i)
        {
            CCArea *area = static_cast<CCArea *>(list->GetAreaByIndex(i));
            if (area)
            {
                area->loadedFromSave = 0;
            }
        }
        s->SetGameLoadStep(23);
        break;
    }
    case 23: {
        CSAreaList *list = g_clientExoApp->GetModule()->areaList;
        list->GetAreaById(g_clientExoApp->player->GetControlledCreatureAreaId());
        arrivalPoint.areaTag.Assign(L"");
        s->SetAreaStep(1);
        SetLoadKind(6);
        g_graphics->SetLoadingScreenRendering(false);
        g_clientExoApp->guiSystem->CacheInGameScenes();
        ReleaseGraphicsCaches();
        g_clientExoApp->SetPaused(false, false);
        if (!Stub::ReturnFalse() && EngineServices::Get())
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
        case 0:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
            return;
        case 1:
            if (!Stub::ReturnFalse() && EngineServices::Get() != 0)
            {
                ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x708, 0x16,
                           L"Area Transition - Start");
            }
            field13C = 5;
            field140 = GetTickCount();
            SendLoadFrameRateTelemetry();
            g_clientExoApp->SetPaused(1, 0);
            ResetWorldForLoad();
            st->SetListSwapStep(2);
            break;
        case 2:
            g_graphics->SetLoadingScreenRendering(true);
            st->SetListSwapStep(10);
            break;
        case 10:
            SwitchToArrivalArea();
            st->SetListSwapStep(0xd);
            // fall through
        case 0xd:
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
                st->SetListSwapStep(0xe);
            }
            break;
        case 0xe:
            g_clientExoApp->SetPaused(0, 0);
            arrivalPoint.areaTag.Assign(L"");
            st->SetAreaStep(1);
            SetLoadKind(6);
            if (!Stub::ReturnFalse() && EngineServices::Get() != 0)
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
    case 0:
        goto done;
    case 1: {
        if (!Stub::ReturnFalse() && EngineServices::Get())
        {
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x5af, 0x16,
                       L"Area List Swap - Start");
        }
        field13C = 4;
        field140 = GetTickCount();
        if (!g_clientExoApp->saveGame)
        {
            break;
        }
        EclipseGame *game = EclipseGame::Get();
        int frames = game->frameCount;
        game->frameCount = 0;
        unsigned elapsed = GetTickCount() - field150;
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
        loadingState->SetListSwapStep(2);
        break;
    }
    case 2:
        g_graphics->SetLoadingScreenRendering(true);
        loadingState->SetListSwapStep(3);
        break;
    case 3:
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
        loadingState->SetListSwapStep(4);
        break;
    case 4: {
        CSAreaList *list = GetModuleAreaList(g_clientExoApp->GetModule());
        if (!list || !list->WriteNextAreaToSave())
        {
            if (!g_clientExoApp->saveGame->IsFileValid() && !saveFailed)
            {
                saveFailed = true;
            }
            loadingState->SetListSwapStep(5);
        }
        break;
    }
    case 5:
        g_clientExoApp->GetModule()->DropAreaList();
        SoundManager::Get()->SyncProjects();
        loadingState->SetListSwapStep(6);
        break;
    case 6:
        g_clientExoApp->GetModule()->CreateAreaList((ResRef *)&arrivalPoint);
        if (!GetModuleAreaList(g_clientExoApp->GetModule())->ReadAreas((void *)1))
        {
            g_clientExoApp->GetModule()->DropAreaList();
            FailLoad(0x12);
        }
        else
        {
            loadingState->SetListSwapStep(7);
            ReleaseGraphicsCaches();
        }
        break;
    case 7: {
        ModuleResourceManager *m = g_clientExoApp->moduleResourceManager;
        if (m->rootTree)
        {
            SetCurrentTreeStr(m, LoadingTreeName(arrivalPoint.areaTag.c_str()));
            loadingState->SetListSwapStep(8);
        }
        else
        {
            goto resetStep;
        }
        break;
    }
    case 8: {
        ModuleResourceManager *m = g_clientExoApp->moduleResourceManager;
        if (m->rootTree)
        {
            float seconds = GetGameClock(EclipseGame::Get())->GetDeltaSeconds();
            if (m->Update(seconds) == true)
            {
                loadingState->SetListSwapStep(9);
            }
        }
        else
        {
            goto resetStep;
        }
        break;
    }
    resetStep:
        loadingState->SetListSwapStep(0);
        break;
    case 9: {
        int result = GetModuleAreaList(g_clientExoApp->GetModule())->LoadAreas();
        switch (result)
        {
        case 0:
            break;
        case 1:
            loadingState->SetListSwapStep(10);
            break;
        default:
            FailLoad(result);
        }
        break;
    }
    case 10:
        SwitchToArrivalArea();
        loadingState->SetListSwapStep(11);
        break;
    case 11:
        if (!IsAnyObjectLoading())
        {
            g_clientExoApp->GetModule()->RestoreStateOnAreas();
            loadingState->SetListSwapStep(12);
        }
        break;
    case 12: {
        CSAreaList *list = GetModuleAreaList(g_clientExoApp->GetModule());
        int count = list->GetEntryCount();
        int i = 0;
        for (; i < count; ++i)
        {
            CCArea *a = (CCArea *)list->GetAreaByIndex(i);
            if (a)
            {
                a->loadedFromSave = 0;
            }
        }
        loadingState->SetListSwapStep(13);
        break;
    }
    case 13:
        PlaceParty();
        loadingState->SetListSwapStep(14);
        break;
    case 14:
        g_clientExoApp->SetPaused(false, false);
        arrivalPoint.areaTag.Assign(L"");
        loadingState->SetAreaStep(1);
        SetLoadKind(6);
        if (!Stub::ReturnFalse() && EngineServices::Get())
        {
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\GameModeLoading.cpp", 0x6e3, 0x16,
                       L"Area List Swap - End");
        }
        break;
    }
done:;
}

// From src/GameModes/0x006C9680_GameModeLoading_Update.cpp
// FUNCTION: 0x006C9680
void GameModeLoading::Update(float dt)
{
    switch (loadKind)
    {
    case 2:
    case 8:
        UpdateGameLoad();
        GameMode::Update(dt);
        return;
    case 3:
        Worker(dt);
        GameMode::Update(dt);
        return;
    case 4:
        UpdateAreaListSwap();
        GameMode::Update(dt);
        return;
    case 5:
        UpdateLightLoading();
        GameMode::Update(dt);
        return;
    case 6:
        AreaLoadSteps();
        GameMode::Update(dt);
        return;
    case 7:
        UpdateAreaTransition();
        break;
    }
    GameMode::Update(dt);
}

// From src/GameModes/0x006C6520_GameModeLoading_Worker.cpp
#include "GameModeLoading.h"
#include "GameModeLoadingState.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "CSAreaList.h"
#include "CCParty.h"
#include "CCPlayer.h"
#include "CCCreature.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "SaveGame.h"
#include "SaveLoadProxy.h"
#include "EC/WorldTimer.h"
#include "AIMaster.h"
#include "WorldDatabase.h"
#include "EclipseGame.h"
#include "AddInList.h"
#include "AddInsManager.h"
#include "OnlineFeatures.h"
#include "Renderer/ShaderParameter.h"
#include "Eclipse/IGraphics.h"
#include "GameModeController.h"
#include "CGameEffect.h"
#include "EngineServices.h"
#include "ECLog.h"
#include "Stub.h"

extern CRules *g_rules;
extern Eclipse::IGraphics *g_graphics;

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
    case 1:
        if (g_clientExoApp->saveGame != 0)
        {
            g_clientExoApp->SetPaused(true, false);
            SaveLoadProxy *p = g_clientExoApp->saveLoadProxy;
            if (p != 0 && p->KeyFrameTimer(dt))
            {
                s->SetSaveStep(2);
            }
            updateLod = true;
        }
        break;
    case 2:
        if (!g_clientExoApp->saveGame->IsFileValid())
        {
            saveFailed = 1;
            g_clientExoApp->SetPaused(false, false);
            SetLoadKind(0);
            break;
        }
        if (!Stub::ReturnFalse() && EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\GameModeLoading.cpp", 0x4cd, 0x16,
                       L"Saving - Start");
        }
        g_clientExoApp->GetModule()->WriteToSave();
        g_clientExoApp->GetModule()->areaList->PrepareSaveStructs();
        s->SetSaveStep(3);
        break;
    case 3:
        if (!g_clientExoApp->GetModule()->areaList->WriteNextAreaToSave())
        {
            s->SetSaveStep(4);
        }
        break;
    case 4:
        if (g_clientExoApp->GetParty() != 0)
        {
            g_clientExoApp->GetParty()->WriteToSave();
        }
        s->SetSaveStep(5);
        break;
    case 5:
        if (g_clientExoApp->player != 0)
        {
            if (s->saveKind == 3 && g_clientExoApp->GetParty() != 0)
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
        s->SetSaveStep(6);
        break;
    case 6: {
        Gff4::BlockRef root = g_clientExoApp->saveGame->GetRootStruct();
        WorldDatabase::Get()->WriteToSave(&root);
        s->SetSaveStep(7);
        break;
    }
    case 7: {
        Gff4::BlockRef game;
        g_clientExoApp->saveGame->GetGameStateStruct(&game);
        if (game.block != 0)
        {
            Gff4::BlockRef timer = game.GetStructField(0x413c);
            g_clientExoApp->worldTimer->Save(&timer);
            if (g_clientExoApp->aiMaster != 0)
            {
                Gff4::BlockRef ai = game.GetStructField(0x40fc);
                if (ai.block != 0)
                {
                    g_clientExoApp->aiMaster->WriteEventQueue(&ai);
                }
            }
            if (game.HasField(0x40f2))
            {
                game.SetInt32(0x40f2, &CGameEffect::s_nextEffectId);
            }
        }
        reinterpret_cast<AddInList *>(EclipseGame::Get()->GetAddInManager())->WriteToSave();
        s->SetSaveStep(8);
        break;
    }
    case 8:
        g_clientExoApp->saveGame->WriteMetadata(&s->saveName);
        s->SetSaveStep(9);
        break;
    case 9:
        if (!g_clientExoApp->saveGame->IsFileValid())
        {
            saveFailed = 1;
            g_clientExoApp->SetPaused(false, false);
            SetLoadKind(0);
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
                    SetLoadKind(0);
                    break;
                }
                save = g_clientExoApp->saveGame;
                save->Write(slot, kind, &s->saveName, &s->copyToPath);
                s->SetSaveStep(0);
            }
            s->SetSaveStep(10);
        }
        break;
    case 10: {
        int kind = s->saveKind;
        if (kind != 3)
        {
            int slot = s->saveSlot;
            SaveGame *save = g_clientExoApp->saveGame;
            SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
            ECBase::ECString path = proxy->ScreenshotPath(&save->characterFolderName, slot, kind, false);
            Renderer::ShaderParameter param(path.c_str(), 2, 1, Renderer::ShaderParameter::Vec4I(), 0, 1, -1);
            g_graphics->RequestScreenshot(&param, true, true);
        }
        s->SetSaveStep(11);
        break;
    }
    case 11:
        if (EclipseGame::Get() != 0)
        {
            EclipseGame::Get()->GetOnlineFeatures()->LoadOrCreateProfile();
            Online::UploadCharacterInfo(true);
            g_clientExoApp->saveGame->ExportStorySoFar(s->saveSlot, s->saveKind);
        }
        if (!Stub::ReturnFalse() && EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\GameModeLoading.cpp", 0x586, 0x16,
                       L"Saving - End");
        }
        g_clientExoApp->SetPaused(false, false);
        SetLoadKind(1);
        break;
    default:
        SetLoadKind(0);
        g_clientExoApp->SetGameMode(g_clientExoApp->gameModeController->requestedFromMode, 0, 0);
        break;
    }
}

static __forceinline unsigned CutsceneLength(const EclipseGame &game)
{
    return game.str144.GetLength();
}

static __forceinline void SetAreaEventType(CScriptEvent *event, unsigned char fromSave)
{
    event->type = fromSave == 1 ? 0x2b : 0x27;
}

// FUNCTION: 0x006C8EF0
void GameModeLoading::AreaLoadSteps()
{
    g_graphics->SetLoadingScreenRendering(false);
    GameModeLoadingState *s = state;
    switch (s->areaStep)
    {
    case 0:
        return;
    case 1:
        field144 = GetTickCount();
        g_clientExoApp->GetWorldMap()->RefreshPlayerPins();
        RegisterAreaToken();
        g_clientExoApp->gameModeController->SetGameMode(0, 1, 0);
        GameModeController::RequestCameraReset(g_clientExoApp->gameModeController->modes[0]);
        s->SetAreaStep(2);
        break;
    case 2: {
        WorldMap *map;
        if (screen == 16 && (map = g_clientExoApp->GetWorldMap()) && map->IsTravelInProgress())
            map->RaisePostTransitionEvent();
        s->SetAreaStep(3);
        break;
    }
    case 3: {
        const EclipseGame &game = *EclipseGame::Get();
        CCPlayer *p;
        CCCreature *c;
        CCArea *a;
        if (game.str144.GetLength() == 0 && (p = g_clientExoApp->player) && (c = p->GetControlledCreature()) &&
            (a = c->Area()))
            a->RaiseAreaLoadSpecialEvent(p, s->loadedFromSave);
        s->SetAreaStep(4);
        break;
    }
    case 4: {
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
            e->type = s->loadedFromSave == 1 ? 0x2a : 0x26;
            e->creator = c->CGameObject_data.Get();
            CCArea *owner = c->GetArea();
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, g_clientExoApp->player->playerId,
                                                        owner->CGameObject_data.Get(), 10, reinterpret_cast<int>(e));
            g_clientExoApp->aiMaster->Update(0);
        }
        s->SetAreaStep(5);
        break;
    }
    case 5: {
        if (g_clientExoApp->aiMaster && CutsceneLength(*EclipseGame::Get()) == 0)
        {
            g_clientExoApp->aiMaster->UpdateObjects();
            g_clientExoApp->aiMaster->Update(0);
            CCArea *a = g_clientExoApp->GetControlledCreatureArea();
            if (a)
                a->CreatePoolCreatures();
        }
        s->SetAreaStep(6);
        break;
    }
    case 6: {
        updateLod = true;
        CCArea *a = g_clientExoApp->GetModule()->CurrentArea();
        a->chunkManager_658->Update();
        if (a->chunkManager_658->CountPendingRooms() > 0)
        {
            g_clientExoApp->SetPaused(true, false);
            break;
        }
        g_clientExoApp->SetPaused(false, false);
        s->SetAreaStep(7);
    }
    case 7: {
        if (screen == 16)
        {
            GUI::GUIWorldMap *m = static_cast<GUI::GUIWorldMap *>(g_clientExoApp->guiSystem->Scene(16));
            if (m->shown && !m->PollTravelDone())
            {
                g_clientExoApp->SetPaused(true, false);
                break;
            }
            g_clientExoApp->SetPaused(false, false);
        }
        s->SetAreaStep(8);
    }
    case 8: {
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
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, playerId, ownerId, 10, reinterpret_cast<int>(e));
            g_clientExoApp->aiMaster->Update(0);
        }
        g_clientExoApp->GetModule()->levelLoaded = true;
        SetLoadKind(1);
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
                g_clientExoApp->gameModeController->SetGameMode(5, 1, d);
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
        field150 = GetTickCount();
        break;
    }
    }
}
