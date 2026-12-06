// The original translation unit of the object 0x00691CF0..0x00692DF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#define LOCSTRING_ASSIGN

bool IsLogSuppressed();

#include <xlocale>
#include "MapWithDescriptor.h"
#include "dao_vc8_intrin.h"
#include <windows.h>
#undef FindResource
#include "GameModeCutscene.h"
#include "GameModeCutsceneData.h"
#include "GameMode.h"
#include "GameModeData.h"
#include "CutscenePlayer.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CCObject.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "CameraRig.h"
#include "CVirtualMachine.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "GameModeController.h"
#include "GameModes.h"
#include "Graphics/IMoviePlayer.h"
#include "Graphics/ISceneInstance.h"
#include "IGUISystem.h"
#include "InputModes.h"
#include "LocString.h"
#include "LodManager.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "MessageRegistry.h"
#include "Messages/GameMessage.h"
#include "Messages/Message.h"
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observable.h"
#include "Messages/Observer.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"
#include "MovementController.h"
#include "OnlineFeatures.h"
#include "Physics/IPhysicsScene.h"
#include "Quaternion.h"
#include "SkipCutsceneMessage.h"
#include "SmartData/Attribute.h"
#include "SmartData/IAttribute.h"
#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"
#include "Animation/AnimationManager.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

void *__cdecl GetControlledCreature();

extern Eclipse::IGraphicsInternal *g_graphics;
extern LodManager g_lodManager;
extern CClientOptions *g_ClientOptions;

template <> int SmartData::Attribute<int>::Get() const throw();
template <> ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress();
template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::~Attribute();
template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(const ECBase::ECString &);
template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(const Attribute &);
template <> SmartData::Attribute<int, SmartData::NoMemberLookup>::~Attribute();

Messages::ClassInfo GameModeCutscene::s_classInfo = {-1, 0};

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GameModeCutscene, SkipCutsceneMessage,
                                                        &GameModeCutscene::HandleMessage>
    Handler;

template <> inline Handler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&GameModeCutscene::HandleMessage_SkipCutsceneMessage);
}

// The names below are the caller's temporaries, built from the literals at the
// call.
static __forceinline void CopyCameraXYZ(float *dst, const Math::Vector4f &src)
{
    dst[0] = src.x;
    dst[1] = src.y;
    dst[2] = src.z;
}

static __forceinline void CopyCameraOrientation(Quaternion &dst, const Quaternion &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.w = src.w;
}

static __forceinline void ActivateCutsceneInputMode(const ECBase::ECString &name)
{
    int slot = 0;
    InputModes::Get()->Activate(&slot, name);
}

// FUNCTION: 0x00691CF0
ECBase::ECString CutscenePlayer::GetEndScript()
{
    return endScript;
}

// From src/GameModes/0x00691D20_GameModeCutscene_AcceptData.cpp
// FUNCTION: 0x00691D20
bool GameModeCutscene::AcceptData(void *data)
{
    GameModeData *src = static_cast<GameModeData *>(data);
    GameModeCutsceneData *request = reinterpret_cast<GameModeCutsceneData *>(src->vf08());
    if (request == 0)
    {
        src->FreeContents();
        return false;
    }
    CutscenePlayer *p = request->player4;
    pendingPlayer = p;
    if (p == 0)
        return false;
    return true;
}

// FUNCTION: 0x00691D60
bool GameModeCutscene::HandleMessage_SkipCutsceneMessage(void *m)
{
    if (player != 0)
    {
        if (!skipTelemetrySent)
        {
            ECBase::ECString text;
            float v = player->accumulator;
            ECBase::ECString::Format(&text, L"%f", (double)v);
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x4d54494d, &text, 0);
            skipTelemetrySent = true;
        }
        bool found = player->SeekToNextSkipMarker();
        if (!found)
        {
            player->skipped = true;
            player->Skip();
        }
    }
    return true;
}

// From src/GameModes/0x00691E70_GameModeCutscene_SetLodBandEdges.cpp
// FUNCTION: 0x00691E70
void GameModeCutscene::SetLodBandEdges()
{
    g_lodManager.SetBandEdge(0, 19.0f, 1e+01f);
    g_lodManager.SetBandEdge(1, 0.0f, 0.0f);
    g_lodManager.SetBandEdge(2, 39.0f, 1e+01f);
    g_lodManager.skipDistanceScale = false;
}

// From src/GameModes/0x00691EE0_GameModeCutscene_HasActor.cpp
// FUNCTION: 0x00691EE0
bool GameModeCutscene::HasActor(unsigned int objectId)
{
    return player != 0 && player->IsObjectBound(objectId);
}

// From src/GameModes/0x00691F10_GameModeCutsceneData_FreeContents.cpp
// FUNCTION: 0x00691F10
void GameModeCutsceneData::FreeContents()
{
    CutscenePlayer *p = player4;
    if (p)
    {
        p->~CutscenePlayer();
        ::operator delete(p);
        player4 = 0;
    }
}

// FUNCTION: 0x00691F40
void GameModeCutscene::MarkFinished()
{
    CameraRig *rig = cameraRig;
    Math::Vector4f pos;
    pos.x = rig->finalPosition.x;
    pos.y = rig->finalPosition.y;
    pos.z = rig->finalPosition.z;
    Quaternion q;
    q.x = rig->orientation.x;
    q.y = rig->orientation.y;
    q.z = rig->orientation.z;
    q.w = rig->orientation.w;
    float fov = rig->fieldOfViewDegrees;
    rig->SetPosition(&pos, 0.0f, 0);
    cameraRig->SetOrientation(&q, 0.0f, 0);
    cameraRig->SetFOV(fov, 0.0f, 0);
    finished = true;
}

// FUNCTION: 0x00691FF0
void GameModeCutscene::SetSubtitle(const ECBase::ECString &text, bool hasVO)
{
    if (hasVO)
    {
        if (g_ClientOptions->attr78.Get() <= 0) // SubtitlesLevel option
        {
            subtitleText.Set(L"");
            return;
        }
    }
    subtitleText.Set(text);
}

// FUNCTION: 0x006920B0
void GameModeCutscene::ClearSubtitle(const ECBase::ECString &text)
{
    if (!text.empty())
    {
        if (!(const_cast<ECBase::ECString &>(text) == *subtitleText.GetValueAddress()))
            return;
    }
    subtitleText.Set(L"");
}

// From src/GameModes/0x00692150_GameModeCutsceneData_Create.cpp
// FUNCTION: 0x00692150
void *GameModeCutsceneData::Create(const ECBase::ECString *name)
{
    CutscenePlayer *p = new CutscenePlayer(*name);
    if (p->state == 6)
    {
        p->~CutscenePlayer();
        ::operator delete(p);
        return 0;
    }
    return new GameModeCutsceneData(p);
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int GameModeData::vf08()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
int GameModeCutsceneData::vf08()
{
    return reinterpret_cast<int>(this);
}

// FUNCTION: 0x00692200
bool GameModeCutscene::ShouldUpdateLod()
{
    Graphics::IMoviePlayer *player = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
    return !player->IsPlaying();
}

// From src/GameModes/0x00692250_GameModeCutscene_GameModeCutscene.cpp
// FUNCTION: 0x00692250
GameModeCutscene::~GameModeCutscene()
{
}

// FUNCTION: 0x006922D0
bool GameModeCutscene::IsFinished()
{
    return finished;
}

// From src/GameModes/0x00692310_GameModeCutscene_GetClassInfo.cpp
// FUNCTION: 0x00692310
Messages::ClassInfo *GameModeCutscene::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x00692340
GameModeCutscene::GameModeCutscene(const GameModeCutscene &other)
    : GameMode(other),
      savedCameraOrientation((savedCameraPosition[0] = other.savedCameraPosition[0],
                              savedCameraPosition[1] = other.savedCameraPosition[1],
                              savedCameraPosition[2] = other.savedCameraPosition[2], other.savedCameraOrientation)),
      savedCameraFov(other.savedCameraFov), subtitleText(other.subtitleText), finished(other.finished),
      skipTelemetrySent(other.skipTelemetrySent), player(other.player), pendingPlayer(other.pendingPlayer)
{
}

static __forceinline void ClearToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline void DeactivateMode(const ECBase::ECString &name)
{
    int slot = 0;
    InputModes::Get()->Deactivate(&slot, name);
}

// FUNCTION: 0x00692450
void GameModeCutscene::Leave(int arg)
{
    g_graphics->EndPillarbox();
    {
        Math::Vector4f position;
        reinterpret_cast<Vector3 &>(position).CopyXYZ(savedCameraPosition);
        cameraRig->SetPosition(&position, 0.0f, 0);
    }
    cameraRig->SetOrientation(&savedCameraOrientation, 0.0f, 0);
    cameraRig->SetFOV(savedCameraFov, 0.0f, 0);
    ClearSubtitle(L"");
    ECBase::ECString script(player == 0 ? ECBase::ECString() : player->GetEndScript());
    if (player)
    {
        delete player;
        player = 0;
    }
    if (script.size() != 0)
    {
        g_pVirtualMachine->RunScript(&script, -1, 0, -1);
    }
    g_clientExoApp->SetWorldClocksStopped(false);
    g_clientExoApp->guiSystem->CloseConversation();
    ClearToken(L"Cutscene");
    DeactivateMode(L"GameModeCutscene");
    GameModeController::RequestCameraReset(this);
    g_clientExoApp->gameModeController->ShowRoofsForScene(true);
    GameMode::Leave(arg);
    const EclipseGame &game = *EclipseGame::Get();
    if (game.str144.GetLength() > 0)
    {
        EclipseGame::Get()->Shutdown();
    }
}

// From
// src/GameModes/0x00692720_GameModeCutscene_RegisterHandler_SkipCutsceneMessage.cpp
// FUNCTION: 0x00692720
void GameModeCutscene::RegisterHandler_SkipCutsceneMessage()
{
    Handler *h = new Handler();
    if ((SkipCutsceneMessage::GetType::s_guard & 1) == 0)
    {
        SkipCutsceneMessage::GetType::s_guard = SkipCutsceneMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SkipCutsceneMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SkipCutsceneMessage::s_classInfo, h);
}

// FUNCTION: 0x006927B0
SmartData::SmartObject *GameModeCutscene::Clone()
{
    return (SmartData::SmartObject *)(new GameModeCutscene(*this));
}

// FUNCTION: 0x00692840
GameModeCutscene::GameModeCutscene(int arg1, void *camera)
    : GameMode(arg1, camera), savedCameraOrientation(0.0f, 0.0f, 0.0f, 1.0f), subtitleText(ECBase::ECString())
{
    finished = false;
    skipTelemetrySent = false;
    player = 0;
    pendingPlayer = 0;
    modeNumber = 5;
    disablesSaving = true;
    enablesSaving = false;
    AddNamedMember(L"SubtitleText", &subtitleText);
}

// FUNCTION: 0x00692980
void GameModeCutscene::Enter()
{
    g_graphics->BeginPillarbox();
    int zero = 0;
    finished = false;
    skipTelemetrySent = false;
    player = pendingPlayer;
    pendingPlayer = (CutscenePlayer *)zero;
    GameMode::Enter();
    g_clientExoApp->gameModeController->ShowRoofsForScene(false);
    subtitleText.Set(L"");
    CCCreature *creature = (CCCreature *)GetControlledCreature();
    if (creature != 0)
    {
        creature->movementController.HardStop();
    }
    CopyCameraXYZ(savedCameraPosition, cameraRig->finalPosition);
    CopyCameraOrientation(savedCameraOrientation, cameraRig->orientation);
    float fov = cameraRig->fieldOfViewDegrees;
    savedCameraFov = fov;
    CutscenePlayer *p = player;
    if (p != 0)
    {
        float camFov;
        Math::Vector4f pos(0.0f, 0.0f, 0.0f);
        Quaternion orient(0.0f, 0.0f, 0.0f, 1.0f);
        p->GetCameraView(&pos, &orient, &camFov);
        cameraRig->SetCutscenePlayer(player);
        cameraRig->SetCollisionMode(0, true);
        g_clientExoApp->SetWorldClocksStopped(true);
        Animation::AnimationManager::Get()->SetPaused(false);
        Eclipse::IGraphicsInternal *graphics = g_graphics;
        Graphics::ISceneInstance *scene = graphics->GetCurrentScene();
        if (scene != 0)
        {
            Physics::IPhysicsScene *phys = (Physics::IPhysicsScene *)scene->GetPhysicsScene(0);
            if (phys != 0)
            {
                phys->Resume();
            }
        }
        graphics->SetApplicationTimePaused(false);
        player->Start();
    }
    SmartData::TokenManager::Get()->RegisterToken(L"Cutscene", this);
    g_clientExoApp->guiSystem->ShowConversation();
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        party->RemoveMembersAreaEntries();
    }
    GameModes::ClearType2EffectVisualsInArea();
    ActivateCutsceneInputMode(L"GameModeCutscene");
}

template <class T> __forceinline T &ArrayAt(ECBase::ECDynArray<T> &a, unsigned int i)
{
    if (i < a.size())
    {
        if (!(i < a.size()))
            _invalid_parameter_noinfo();
        T *result = a.RawFirst();
        _ReadWriteBarrier();
        result += i;
        return *result;
    }
    return ECBase::ECDynArray<T>::s_default;
}

// FUNCTION: 0x00692C60
void GameModeCutscene::Update(float dt)
{
    if (player != 0)
    {
        if (player->Update(dt))
        {
            if (cameraRig != 0)
            {
                CCArea *area = g_clientExoApp->GetModule()->CurrentArea();
                if (area != 0)
                {
                    Graphics::ISceneInstance *scene = area->scene;
                    unsigned int focus = (unsigned int)scene->focusObject;
                    unsigned int obj = (unsigned int)area->RoomAt(&cameraRig->finalPosition);
                    if (focus != obj)
                    {
                        scene->SetFocusObject(obj);
                    }
                    unsigned int count = area->soundObjectIds.size();
                    unsigned int i = 0;
                    if (i < count)
                    {
                        do
                        {
                            unsigned int *q = &ArrayAt(area->soundObjectIds, i);
                            CCObject *o = g_clientExoApp->GetObjectById(*q);
                            if (o != 0 && o->AsSoundObject() != 0)
                            {
                                o->AIUpdate(dt);
                            }
                            ++i;
                        } while (i < count);
                    }
                }
            }
        }
        else
        {
            MarkFinished();
            GameMode::Update(dt);
            return;
        }
    }
    GameMode::Update(dt);
}

// From src/GameModes/0x00692D90_GameModeCutscene_RegisterMessageHandlers.cpp
// FUNCTION: 0x00692D90
void GameModeCutscene::RegisterMessageHandlers()
{
    GameModeCutscene *self = (GameModeCutscene *)MessageRegistry::Get();
    self->RegisterHandler_SkipCutsceneMessage();
}

// FUNCTION: 0x00692DA0
void GameModeCutscene::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
        GameModeCutscene::RegisterMessageHandlers();
    }
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModeCutscene::TakesData()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool GameModeCutscene::RunsWorld()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int GameModeCutscene::vf7C()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int GameModeCutscene::vf84()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int GameModeCutscene::vf8C()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf78(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf80(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf88(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf90(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf94(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf98(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vf9C(int)
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnOne_4 (0x00917480)
int GameModeCutscene::vfA0(int)
{
    return 1;
}

// the exe folds this body with GameModeDialog::UpdateCursorShape (0x0068CD50)
void GameModeCutscene::UpdateCursorShape(float dt)
{
    GameMode::UpdateIdleCursor(dt);
}

// FUNCTION: 0x00AD0FF0 `dynamic initializer for 'DAT_00c34f54''
// FUNCTION: 0x00AD6F60 `dynamic atexit destructor for 'DAT_00c34f54''
MapWithDescriptor DAT_00c34f54((LocString()));
// FUNCTION: 0x00AD1020 `dynamic initializer for 'DAT_00c34f8c''
// FUNCTION: 0x00AD6F70 `dynamic atexit destructor for 'DAT_00c34f8c''
MapWithDescriptor DAT_00c34f8c((LocString()));
// FUNCTION: 0x00AD1050 `dynamic initializer for 'DAT_00c34fc4''
// FUNCTION: 0x00AD6F80 `dynamic atexit destructor for 'DAT_00c34fc4''
MapWithDescriptor DAT_00c34fc4((LocString()));
// FUNCTION: 0x00AD1080 `dynamic initializer for 'DAT_00c34ffc''
// FUNCTION: 0x00AD6F90 `dynamic atexit destructor for 'DAT_00c34ffc''
MapWithDescriptor DAT_00c34ffc((LocString()));
