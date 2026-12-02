// The original translation unit of the object 0x00412E20..0x00413170 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "HashMapUIntToString.h"
#include "EclipseGame.h"
#include "Input/DeviceStates.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "TexManager/TextureManager.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/NullGUISystem.h"
#include "Eclipse/PlatformWin32.h"
#include "Eclipse/InitializeTask.h"
#include "Eclipse/ShutdownTask.h"
#include "ECFileAccess/FileAccess.h"
#include "ECStack.h"
#include "Graphics/IMoviePlayer.h"
#include "MusicController.h"
#include "AddInsManager.h"
#include "Animation/AnimationManager.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "CCModule.h"
#include "CNetLayer.h"
#include "Console/Console.h"
#include "EC/ChunkManager.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECLog.h"
#include "ECResMan/ResMan.h"
#include "EngineServices.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Graphics.h"
#include "GraphicsStructures/SceneCamera.h"
#include "InputMapper.h"
#include "ModuleResourceManager.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/ThreadManager.h"
#include "OnlineFeatures.h"
#include "Physics/PhysicsManager.h"
#include "SoundManager.h"
#include "Stub.h"
#include "WorldDatabase.h"
#include "UpdateSplashScreenTask.h"
#include "Resources.h"
#include "CTlkTable.h"
#include "LocString.h"
#include "ECResMan.h"

extern bool g_splashScreenActive;

#include <direct.h>
#include <shlobj.h>
#include <wctype.h>
#undef CreateDirectory

extern EclipseGame *g_eclipseGame;

extern Eclipse::IGraphicsInternal *g_graphics;

extern AddInsManager g_addInsManager;

extern OnlineFeatures g_onlineFeatures;

extern EngineServices *g_services;

extern CClientOptions *g_ClientOptions;

extern std::vector<ECBase::ECString> g_resourceSourceSkipNames;

extern const double DAT_00ADE210;

extern float g_cameraFarClipDistance;

extern float g_framesPerSecond;

extern float g_soundCpuUsage;

extern unsigned char g_areaChunkQueueEmpty;

extern unsigned char g_captureMovie;

extern float g_shadowRangeOverrideSq;

namespace SpeedTree
{
extern float s_lodNearDistanceSq;

extern float s_lodFarDistanceSq;

} // namespace SpeedTree

namespace Renderer
{
void __cdecl SetFlag_0xC1E8B7(unsigned char value);

}

namespace ECFileAccess
{
bool __cdecl CreateDirectory(const ECBase::ECString &path, bool recursive);

bool __cdecl FindAllFiles(const ECBase::ECString *path, ECBase::ECList<DirectoryEntry> *files, bool sort);

} // namespace ECFileAccess

void FUN_0042EBD0();

template <> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString &value);

template <> std::vector<ECBase::ECString>::~vector();

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(0)
{
}

static __forceinline const wchar_t &CharAtClamped(const ECBase::ECString &s, unsigned int idx)
{
    if (idx <= s.length())
        return s[idx];
    return s[s.length()];
}

namespace Eclipse
{
void __cdecl DestroyGraphics();

void *__cdecl CreateGraphics();

} // namespace Eclipse

template <> void std::list<void *>::push_back(void *const &value);

static __forceinline wchar_t CommandLineCharAt(const ECBase::ECString *s, unsigned p)
{
    if (p <= s->GetLength())
        return s->textref()[p];
    return 0;
}

static __forceinline void SetCameraViewport(Graphics::ICamera *camera, Eclipse::IGraphicsInternal *graphics)
{
    camera->SetViewport(0, 0, graphics->vf40(), graphics->GetFrequency());
}

static __forceinline void ReleaseSourceByName(const ECBase::ECString &name)
{
    ECResMan::Manager()->ReleaseSource(name);
}

static __forceinline void RemoveAliasByName(const ECBase::ECString &name)
{
    ECFileAccess::Aliases::Get()->Remove(const_cast<ECBase::ECString *>(&name));
}

static __forceinline void AddAlias(const ECBase::ECString &name, const ECBase::ECString &path)
{
    ECFileAccess::Aliases::Get()->Add(const_cast<ECBase::ECString *>(&name), const_cast<ECBase::ECString *>(&path));
}

static __forceinline void AddTextureSource(const ECBase::ECString &name, int priority, int flags)
{
    ECResMan::Manager()->AddSource(const_cast<ECBase::ECString *>(&name), 1, reinterpret_cast<void *>(priority),
                                   &g_resourceSourceSkipNames, 0, reinterpret_cast<void *>(flags), 0);
}

static __forceinline void ReleaseRimNamed(const ECBase::ECString &name)
{
    ECResMan::Manager()->ReleaseRim(name);
}

static __forceinline void LogShutdown(int line, unsigned short level, const wchar_t *message)
{
    if (!Stub::ReturnFalse() && EngineServices::Get())
        ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\ECWinApp.cpp", line, level, message);
}

extern ECBase::ECString g_emptyString;

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

inline Eclipse::InitializeTask::InitializeTask() : Multithreading::Task(1)
{
}

static __forceinline void SetLogDirectory(const ECBase::ECString &logs)
{
    const ECBase::ECString &path = ECFileAccess::Aliases::Get()->Find(logs);
    static_cast<ECLog *>(EngineServices::GetLog())->SetLogFolder(path);
}

static __forceinline void SetGameLogFile(const ECBase::ECString &name)
{
    static_cast<ECLog *>(EngineServices::GetLog())->SetLogFile(&name, 4, 65000);
}

extern unsigned char DAT_00C1D078;

extern unsigned char g_removeQueuedSceneObjectsEnabled;

template <> std::pair<std::list<void *>::iterator, bool>::pair();

namespace Console
{
const wchar_t *__cdecl ExecuteFile(const wchar_t *args);

}

static __forceinline void AssignCommandText(ECBase::ECString &target, const ECBase::ECString &source)
{
    target = source;
}

namespace GUI
{
void InstallScaleformAllocators();

}

void SetGraphicsDetailLevel(int level);

void __cdecl SetTextureQuality(int level);

static __forceinline bool GetGraphicsOption(SmartData::Attribute<bool> &option)
{
    unsigned char value = reinterpret_cast<Stub *>(&option)->GetByte_0xC();
    return reinterpret_cast<const bool &>(value);
}

// FUNCTION: 0x00412E20
unsigned char HashMapUIntToString::TryInsert(unsigned int *key, const ECBase::ECString &text)
{
    return insert(value_type(*key, text)).second;
}

// The frame timers as the constructor resets them, before the exit code
// (0x0040DD6A..0x0040DD81).
static __forceinline int ResetTimers(EclipseGame &game, double gameTime, double renderTime)
{
    game.frameDeltaSeconds = static_cast<float>(gameTime);
    game.renderDeltaSeconds = static_cast<float>(renderTime);
    game.timerB4 = 0;
    game.timerB8 = 0;
    return -1;
}

// FUNCTION: 0x00412EB0
bool EclipseGame::Update()
{
    if (exitRequested == 1)
    {
        return false;
    }
    OnlineFeatures *p = GetOnlineFeatures();
    OnlineFeatures *volatile of = p;
    p->Update();
    GetAddInManager()->WriteAddInsXmlIfDirty();
    if (applyGammaPending != 0)
    {
        D3DDriver::D3DGraphicsDriverManager *m = D3DDriver::D3DGraphicsDriverManager::Get();
        m->GetCurrentDriver()->ApplyBrightnessContrastGamma(0.0f, 0.0f, g_ClientOptions->GetGamma());
        applyGammaPending = 0;
    }
    bool pumped = platform->PumpMessages(&exitCodeField);
    if (!IsInputSuspended())
    {
        DispatchInput();
    }
    ECResMan::Manager()->SweepClosedSources(1);
    if (rendererReloadPending == 1)
    {
        rendererReloadPending = 0;
        g_graphics->RequestRendererReload();
    }
    platform->ApplyPendingDisplayMode();
    bool bl = UpdateRenderTimer();
    if (g_removeQueuedSceneObjectsEnabled == 1)
    {
        RemoveQueuedSceneObjects();
    }
    if (bl)
    {
        if (g_clientExoApp->FrameUpdate())
            goto quit;
        bool shutdown = Multithreading::ThreadManager::Get()->IsShuttingDown();
        if (!shutdown)
            pumped = shutdown;
        else
            goto quit;
    }
    FrameStep();
    if (bl)
    {
        g_graphics->UpdateFrame(true);
    }
    PauseWhileChunksPending();
    if (!platform->IsWindowActive())
    {
        if (g_graphics->IsFullScreen())
        {
            goto skip;
        }
    }
    if (!IsInputSuspended())
    {
        g_graphics->RenderFrame(true);
    }
skip:
    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(0);
    if (pendingStartupAction == 1)
    {
        pendingStartupAction = 0;
        g_clientExoApp->SendResumeGame();
        f1E8 = 1;
    }
    else if (pendingStartupAction == 2)
    {
        pendingStartupAction = 0;
        g_clientExoApp->SendLoadExternalSave(&str1A0);
        f1E8 = 1;
    }
    else if (pendingStartupAction == 3)
    {
        pendingStartupAction = 0;
        if (of->prcRebootFlag != 0 && g_clientExoApp != 0)
        {
            IGUISystem *gui = g_clientExoApp->guiSystem;
            if (gui)
                gui->ShowScene(0x31);
        }
    }
    pending.list260.ExecuteAndDeleteAll();
    frameCount = frameCount + 1;
    return pumped == false;
quit:
    exitRequested = 1;
    return false;
}
