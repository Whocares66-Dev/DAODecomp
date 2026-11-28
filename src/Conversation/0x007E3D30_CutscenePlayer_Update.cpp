#include "ECBase/ECString.h"
#include "CutscenePlayer.h"
#include <xutility>
// Full Update body: 0x007E3D30 through 0x007E45BD, including its jump table.
#include <windows.h>
#include <new>
#include <stddef.h>
#include <xmmintrin.h>
#include "AtmosphereConstants.h"
#include "Quaternion.h"
#include "Stub.h"
#include "SoundManager.h"
class CProjectileManager;
#include "EC/ChunkManager.h"
// The scene header carries alternate declarations for these support types.
#define EclipseUmbraScene SceneUmbraBase
#include "Graphics/ISceneInstance.h"
#undef EclipseUmbraScene
#define DAO_LIGHT_SCENE_DECLARED
#include "Renderer/LightManagerDefault.h"
#undef DAO_LIGHT_SCENE_DECLARED
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
class CCArea
{
  public:
    int pad0[0x658 / 4];
    EC::ChunkManager *chunkManager;
    __forceinline EC::ChunkManager *GetChunkManager()
    {
        return chunkManager;
    }
    void SuspendForCutscene(int);
    void UpdateLayout();
};
namespace Renderer
{
class EclipseUmbraScene : public SceneUmbraBase
{
  public:
    void BuildSceneDatabase();
};
} // namespace Renderer
class IGUISystem
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual bool Show(int);
    virtual bool Hide(int);
};
namespace Eclipse
{
class IGraphicsInternal
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual Graphics::ISceneInstance *GetCurrentScene();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void SetCutsceneRunning();
};
} // namespace Eclipse
extern Eclipse::IGraphicsInternal *g_graphics;
class CCObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void SetShownInRoom(bool);
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void SetFade(float);
};
class GameModeMovie
{
  public:
    void PlayMovie(const ECBase::ECString &);
};
class GameModeController
{
  public:
    int pad0[0x58 / 4];
    GameModeMovie **modes;
    __forceinline GameModeMovie *GetMovieMode()
    {
        return modes[10];
    }
};
class Conversation
{
  public:
    void RemoveMarkedParticipants();
};
// The executable calls a non-virtual thunk that dispatches RemoveAllProjectiles
// (Stub.h, included first: IAreaLayout.h brings it inside LayoutDeclarations
// otherwise).
class CClientExoApp
{
  public:
    int pad0[0x104 / 4];
    CProjectileManager *projectileManager;
    int pad108[3];
    GameModeController *gameModeController;
    int pad118[(0x158 - 0x118) / 4];
    IGUISystem *guiSystem;
    __forceinline GameModeController *GetGameModeController()
    {
        return gameModeController;
    }
    void *GetCamera();
    CCObject *GetObjectById(unsigned);
};
extern CClientExoApp *g_clientExoApp;
class EclipseGame
{
  public:
    char pad0[0x259];
    bool unk259;
    static EclipseGame *Get();
    void SetCurrentScene(Graphics::ISceneInstance *);
};

class LodManager
{
  public:
    char pad0[0x15c];
    char updatePending;
    void Update(float);
};
extern LodManager g_lodManager;
extern char g_areaChunkQueueEmpty;
namespace EC
{
namespace Cutscene
{
class Actor
{
  public:
    int pad0[0x64 / 4];
    float fov;
    int pad68[(0x1bc - 0x68) / 4];
    unsigned boundPlaceableId;
    int pad1C0[(0x4f4 - 0x1c0) / 4];
    CutscenePlayer::BindRecord *bindRecord;
    __forceinline CutscenePlayer::BindRecord *GetBindRecord()
    {
        return bindRecord;
    }
    bool Bind();
    void StopActions();
    void Reset();
    void *GetPosition(void *);
    void *GetOrientation(void *);
};
} // namespace Cutscene
} // namespace EC
// FUNCTION: 0x007E3D30
bool CutscenePlayer::Update(float dt)
{
    bool playAll = true;
    bool flag = false;
    if (EclipseGame::Get())
        flag = EclipseGame::Get()->unk259;
    if (!cameraActor && g_clientExoApp)
    {
        void *camera = g_clientExoApp->GetCamera();
        if (camera)
            SoundManager::Get()->SetListenerPosition((float *)((char *)camera + 0x70), 0);
    }
    switch (state)
    {
    case 0:
        if (!AreResourcesLoaded())
            break;
        MoveHenchmanActorsToEnd();
        MoveCrustActorsToEnd();
        state = 1;
    case 1: {
        if (area && area->chunkManager)
        {
            area->chunkManager->useViewers = false;
            area->GetChunkManager()->f580 = true;
        }
        for (unsigned i = 0; i < actors.size(); ++i)
        {
            if (!actors[i]->GetBindRecord() && actors[i]->Bind() && yieldWhileBinding && !flag)
            {
                if (showLoadingScene && g_clientExoApp)
                {
                    g_clientExoApp->guiSystem->Show(0x21);
                    _ReadWriteBarrier();
                }
                return true;
            }
        }
        UpdateLodPositions(0.0f);
        EC::ChunkManager *chunks = 0;
        if (area && (chunks = area->chunkManager) != 0)
            chunks->Update();
        g_lodManager.Update(1000.0f);
        int count = 0;
        for (;;)
        {
            char lodPending = g_lodManager.updatePending;
            bool roomPending = chunks && chunks->CountPendingRooms() != 0;
            if (!lodPending && !roomPending)
                break;
            if (roomPending)
                chunks->Update();
            if (lodPending)
                g_lodManager.Update(1000.0f);
            if ((yieldWhileBinding || count > 10000) && !flag)
            {
                if (showLoadingScene && g_clientExoApp)
                {
                    g_clientExoApp->guiSystem->Show(0x21);
                    _ReadWriteBarrier();
                }
                return true;
            }
            ++count;
        }
        SortActors();
        state = 2;
    }
    case 2:
        if ((flags & 2) && g_areaChunkQueueEmpty)
        {
            if (area)
                area->SuspendForCutscene(1);
            g_graphics->SetCutsceneRunning();
            if (scene && scene->umbraScene)
                static_cast<Renderer::EclipseUmbraScene *>(scene->umbraScene)->BuildSceneDatabase();
            if (flags & 4)
                state = 5;
            else
            {
                reinterpret_cast<Stub *>(g_clientExoApp->projectileManager)->TailCallVirtual_0x4();
                for (unsigned i = 0; i < bindRecords.size(); ++i)
                {
                    CCObject *object = g_clientExoApp->GetObjectById(GetBindRecord(i).objectId);
                    if (object)
                        object->SetShownInRoom(true);
                }
                for (unsigned i = 0; i < actors.size(); ++i)
                {
                    if (actors[i]->GetBindRecord())
                    {
                        actors[i]->Bind();
                        if (!conversation)
                        {
                            unsigned id = actors[i]->boundPlaceableId;
                            if (id != ~0u)
                            {
                                CCObject *object = g_clientExoApp->GetObjectById(id);
                                if (object)
                                    object->SetFade(0.0f);
                            }
                        }
                    }
                }
                if (conversation)
                    conversation->RemoveMarkedParticipants();
                if (cameraActor)
                {
                    __declspec(align(16)) Math::Vector4f position;
                    Quaternion orientation;
                    SetView(cameraActor->GetPosition(&position), cameraActor->GetOrientation(&orientation),
                            cameraActor->fov);
                }
                state = 3;
                if (ownsScene && scene && g_graphics->GetCurrentScene() != scene)
                {
                    savedScene = g_graphics->GetCurrentScene();
                    EclipseGame::Get()->SetCurrentScene(scene);
                }
                if (!animatic.empty() && EclipseGame::Get() && !flag)
                {
                    state = 7;
                    g_clientExoApp->GetGameModeController()->GetMovieMode()->PlayMovie(animatic + L".bik");
                }
            }
        }
        if (scene)
        {
            Renderer::LightManagerDefault *lights = static_cast<Renderer::LightManagerDefault *>(scene->GetManager(1));
            lights->useLightSubsets = lightOcclusion;
            lights->MarkLayoutChanged();
        }
        if (state != 3)
            break;
    case 3:
        if (g_areaChunkQueueEmpty)
        {
            switch (warmUp)
            {
            case 0:
                warmUp = 1;
                dt = 0.0f;
                if (g_clientExoApp)
                    g_clientExoApp->guiSystem->Hide(0x21);
                playAll = false;
                break;
            case 1:
                warmUp = 2;
                dt = 0.0f;
            case 2: {
                accumulator += dt;
                if (accumulator < jumpTarget)
                {
                    accumulator = jumpTarget;
                    for (unsigned i = 0; i < actors.size(); ++i)
                        actors[i]->StopActions();
                    speakingLines = 0;
                    playAll = false;
                }
                jumpTarget = 0.0f;
                int frame = (int)(accumulator * fps + 0.5);
                if (!ended && frame >= lastFrame)
                {
                    frame = lastFrame;
                    ended = true;
                }
                float time = (float)frame / fps;
                dt = time - clock;
                clock = time;
                break;
            }
            }
            Step(dt, playAll);
            if (ended && !holdAtEnd)
                Skip();
        }
        if (area)
            area->UpdateLayout();
        if (state == 7)
        {
            if (g_clientExoApp)
                g_clientExoApp->guiSystem->Hide(0x21);
            return false;
        }
        break;
    case 5: {
        accumulator = dt;
        float oldTime = clock;
        clock = (float)(int)(accumulator * fps + 0.5) / fps;
        if (seekMode || clock < oldTime)
        {
            oldTime = 0.0f;
            for (unsigned i = 0; i < actors.size(); ++i)
            {
                actors[i]->StopActions();
                actors[i]->Reset();
            }
        }
        Step(clock - oldTime, true);
        break;
    }
    case 6:
    case 7:
        if (g_clientExoApp)
            g_clientExoApp->guiSystem->Hide(0x21);
        return false;
    }
    if ((unsigned)state <= 2 && showLoadingScene && g_clientExoApp)
        g_clientExoApp->guiSystem->Show(0x21);
    return true;
}
