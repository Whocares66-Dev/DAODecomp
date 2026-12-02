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
bool g_splashScreenActive = true;

#include <direct.h>
#include <shlobj.h>
#include <wctype.h>

#undef CreateDirectory

EclipseGame *g_eclipseGame;
extern Eclipse::IGraphicsInternal *g_graphics;
AddInsManager g_addInsManager;
OnlineFeatures g_onlineFeatures;
extern EngineServices *g_services;
CClientOptions *g_ClientOptions;
extern std::vector<ECBase::ECString> g_resourceSourceSkipNames;
extern wchar_t DAT_00ADEE0C[];
extern const double DAT_00ADE210;
float g_cameraFarClipDistance = 4000.0f;
float g_framesPerSecond = 100.0f;
float g_soundCpuUsage = 100.0f;
extern unsigned char g_areaChunkQueueEmpty;
extern unsigned char g_captureMovie;
extern float g_shadowRangeOverrideSq;

namespace SpeedTree
{
float s_lodNearDistanceSq = 400.0f;
float s_lodFarDistanceSq = 3600.0f;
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
template <> GraphicsStructures::Object *ECBase::ECDynArray<GraphicsStructures::Object *>::s_default;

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
extern unsigned int DAT_00AF0444;
extern unsigned int DAT_00AF0458;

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
unsigned char g_removeQueuedSceneObjectsEnabled = 1;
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

// FUNCTION: 0x00401BD0
void EclipseGame::RequestExit(int exitCode)
{
    Multithreading::ScopedLock lock(&mutex90, false);
    lock.Lock(-1);
    exitCodeField = exitCode;
    exitRequested = 1;
}

// FUNCTION: 0x00401F30
EclipseGame *EclipseGame::Get()
{
    return g_eclipseGame;
}

// From src/App/0x00401FA0_EclipseGame_ShutdownStart.cpp
// FUNCTION: 0x00401FA0
bool EclipseGame::ShutdownStart()
{
    return g_graphics->DestroyRegisteredObjects();
}

// FUNCTION: 0x00401FB0
bool EclipseGame::InitializeWorldDatabase()
{
    WorldDatabase::CreateInstance();
    return true;
}

// FUNCTION: 0x00401FC0
bool EclipseGame::ShutdownWorldDatabase()
{
    WorldDatabase::DestroyInstance();
    return true;
}

// FUNCTION: 0x00401FD0
bool EclipseGame::InitializePhysics()
{
    return platform->InitializePhysics();
}

// FUNCTION: 0x00401FE0
bool EclipseGame::ShutdownPhysics()
{
    return Physics::PhysicsManager::Get()->Shutdown();
}

// FUNCTION: 0x00401FF0
bool EclipseGame::InitializeFacialAnimation()
{
    return FacialAnimation::FacialAnimationManager::Get()->Initialize();
}

// From src/App/0x00402000_EclipseGame_ShutdownFacialAnimation.cpp
// FUNCTION: 0x00402000
bool EclipseGame::ShutdownFacialAnimation()
{
    return FacialAnimation::FacialAnimationManager::Get()->Shutdown();
}

// From src/App/0x00402010_EclipseGame_ShutdownGraphics.cpp
// FUNCTION: 0x00402010
bool EclipseGame::ShutdownGraphics()
{
    g_graphics->DestroyScene(mainScene);
    mainScene = 0;
    g_graphics->SetCurrentScene(0);
    bool a = g_graphics->StopRenderer();
    bool b = platform->DestroyMainWindow();
    bool r = a & b;
    return r;
}

// FUNCTION: 0x00402060
bool EclipseGame::InitializeGUISounds()
{
    return g_clientExoApp->InitializeGUISounds();
}

// FUNCTION: 0x00402070
bool EclipseGame::ShutdownGUI()
{
    g_clientExoApp->DestroyGUISystem();
    return true;
}

// FUNCTION: 0x00402080
bool EclipseGame::ShutdownSound()
{
    SoundManager *sm = SoundManager::Get();
    sm->Shutdown();
    return true;
}

// FUNCTION: 0x00402090
bool EclipseGame::ShutdownGame()
{
    CNetLayer *net = g_clientExoApp->netLayer;
    if (net != 0)
    {
        net->DisconnectIfConnected();
    }
    g_clientExoApp->ShutdownGame();
    if (timerB4 != 0)
    {
        delete timerB4;
    }
    timerB4 = 0;
    if (timerB8 != 0)
    {
        delete timerB8;
    }
    timerB8 = 0;
    return true;
}

// FUNCTION: 0x004025B0
void EclipseGame::DispatchInput()
{
    InputMapper::Get()->Dispatch();
}

// FUNCTION: 0x004025C0
void EclipseGame::FrameStep()
{
    static volatile float s_smoothedFps;
    timerB4->Update(captureFrameRate);
    frameDeltaSeconds = timerB4->GetDeltaSeconds();
    Animation::AnimationManager::Get()->Update(timerB4->GetTotalSeconds());
    if (!(frameDeltaSeconds > 0.0f))
        return;
    float s = s_smoothedFps;
    s = s + frameDeltaSeconds * (1.0f / frameDeltaSeconds - s);
    if ((double)s < DAT_00ADE210)
    {
        s_smoothedFps = 0.0f;
        return;
    }
    s_smoothedFps = s;
}

// FUNCTION: 0x00402690
bool EclipseGame::UpdateRenderTimer()
{
    timerB8->Update(captureFrameRate);
    float tmp = timerB8->GetDeltaSeconds();
    renderDeltaSeconds = tmp;
    g_graphics->AdvanceApplicationTime(tmp);
    Eclipse::IGraphicsInternal *gfx = g_graphics;
    gfx->SetSceneTime(timerB8->GetTotalSeconds());
    if (renderDeltaSeconds != 0.0f)
    {
        tmp = g_framesPerSecond;
        tmp = tmp + renderDeltaSeconds * (1.0f / renderDeltaSeconds - tmp);
        if (tmp < DAT_00ADE210)
        {
            g_framesPerSecond = 0.0f;
        }
        else
        {
            g_framesPerSecond = tmp;
        }
        tmp = 0.0f;
        SoundManager::Get()->GetCPUUsage(0, 0, 0, &tmp);
        g_soundCpuUsage = tmp;
        return true;
    }
    return false;
}

// FUNCTION: 0x004027C0
void *EclipseGame::GetClientRect(void *out)
{
    platform->GetClientRect((int *)(out));
    return out;
}

// FUNCTION: 0x004027E0
void EclipseGame::SetDisplayMode(int width, int height, bool fullscreen)
{
    platform->SetPendingDisplayMode(width, height, fullscreen);
}

// From src/App/0x004028A0_EclipseGame_IsInputSuspended.cpp
// FUNCTION: 0x004028A0
bool EclipseGame::IsInputSuspended()
{
    if (EngineServices::Get() != 0)
    {
        return static_cast<EngineServices *>(EngineServices::Get())->GetByte_0xE4();
    }
    return false;
}

// FUNCTION: 0x004028C0
void EclipseGame::SetCurrentScene(void *scene)
{
    if (scene == 0)
    {
        g_graphics->SetCurrentScene((Graphics::ISceneInstance *)mainScene);
        return;
    }
    g_graphics->SetCurrentScene((Graphics::ISceneInstance *)scene);
}

// FUNCTION: 0x004028F0
AddInsManager *EclipseGame::GetAddInManager()
{
    return &g_addInsManager;
}

// FUNCTION: 0x00402900
OnlineFeatures *EclipseGame::GetOnlineFeatures()
{
    return &g_onlineFeatures;
}

// FUNCTION: 0x00402CB0
bool EclipseGame::ShutdownUtilities()
{
    if (g_services != 0)
    {
        delete g_services;
        g_services = 0;
    }
    return true;
}

// From src/App/0x00402E10_EclipseGame_InitializeInput.cpp
// FUNCTION: 0x00402CE0
void AddInsManager::LoadAddInsXml(bool skipRescan)
{
    ECBase::ECString path =
        ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"OPTIONS")) + L"AddIns.xml";
    ECFileAccess::FileAccess fa(path, DAT_00AF0444, DAT_00AF0458, 2);

    if (fa.handle == (void *)-1)
    {
        ((EclipseGame *)this)->GetAddInManager()->CreateDefaultAddInsXml();
    }
    else
    {
        ((EclipseGame *)this)->GetAddInManager()->LoadAddIns();
        if (!skipRescan)
            ((EclipseGame *)this)->GetAddInManager()->ApplyChanges();
    }
}

// FUNCTION: 0x00402E10
bool EclipseGame::InitializeInput()
{
    Input::DeviceStates::Get();
    return true;
}

// FUNCTION: 0x00402E20
bool EclipseGame::InitializeConsole()
{
    Console::Console::Get();
    return OnInitializeConsole();
}

// FUNCTION: 0x00402E30
void EclipseGame::SetTextureQuality(int level)
{
    int old = this->level;
    if (old != level)
    {
        if (!str4.empty())
        {
            ReleaseSourceByName(L"PATCH_TEXTURES:");
            ReleaseSourceByName(L"TEXTURES:");
            RemoveAliasByName(L"PATCH_TEXTURES");
            RemoveAliasByName(L"TEXTURES");
        }
        this->level = level;
        switch (level)
        {
        case 2:
            str4.Assign(L"high");
            break;
        default:
            str4.Assign(L"medium");
            break;
        }
        AddAlias(L"PATCH_TEXTURES", str20 + L"packages\\core\\textures\\patch_" + str4 + L"\\");
        AddAlias(L"TEXTURES", str20 + L"packages\\core\\textures\\" + str4 + L"\\");
        AddTextureSource(L"TEXTURES:", 0x186a3, 0);
        AddTextureSource(L"PATCH_TEXTURES:", 0xc351, 1);
        CClientExoApp *app = g_clientExoApp;
        if (app != 0)
        {
            ModuleResourceManager *mrm = app->moduleResourceManager;
            if (mrm != 0)
                mrm->SwitchTextureQuality(old, level);
        }
        GetAddInManager()->SetTextureQualitySources(level);
    }
}

// FUNCTION: 0x004031F0
void EclipseGame::Shutdown()
{
    OnlineFeatures *f = GetOnlineFeatures();
    f->LoadOrCreateProfile();
    RequestExit(s_exitCode);
    Multithreading::ThreadManager::Get()->RequestShutdown();
}

// FUNCTION: 0x00403220
bool EclipseGame::InitializeOnlineFeatures()
{
    return GetOnlineFeatures()->Initialize(const_cast<char *>(OnlineFeatures::GetLocaleLanguageCode()));
}

// FUNCTION: 0x00403E30
void EclipseGame::Restart(bool restart)
{
    this->autosavingForRestart = 1;
    g_clientExoApp->AutosaveAndWaitForLoading();
    this->autosavingForRestart = 0;
    this->restartRequested = restart;
    s_exitCode = 999;
    Shutdown();
}

// FUNCTION: 0x00403E70
bool EclipseGame::ShutdownResourceManager()
{
    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(true);

    ReleaseSourceByName(L"OVERRIDE:");
    ReleaseSourceByName(L"PATCH:");
    ReleaseSourceByName(L"PATCH_TEXTURES:");
    ReleaseSourceByName(L"ENV:");
    ReleaseSourceByName(L"TEXTURES:");
    ReleaseSourceByName(L"DATA:");
    ReleaseSourceByName(L"AUDIO_SOUND:");
    ReleaseSourceByName(L"AUDIO_VO:");
    ReleaseSourceByName(L"WRITE_OVERRIDE:");
    ReleaseSourceByName(L"WRITE_PATCH:");
    ReleaseSourceByName(L"WRITE_DATA:");

    ECBase::ECString locale(*g_ClientOptions->attr118.GetValueAddress());
    ReleaseSourceByName(L"LOCALE:" + locale + L"\\");
    ReleaseSourceByName(L"WRITE_LOCALE:" + locale + L"\\");

    return true;
}

// FUNCTION: 0x00404260
bool EclipseGame::InitializeSound()
{
    if (!reinterpret_cast<Stub *>(&g_ClientOptions->soundDisabled)->GetByte_0xC())
    {
        unsigned int h = reinterpret_cast<unsigned int>(platform->vf10());
        unsigned int b;
        *(unsigned char *)&b = reinterpret_cast<Stub *>(&g_ClientOptions->useStereoSound)->GetByte_0xC();
        if (SoundManager::Get()->Initialize(0, b, h))
        {
            SoundManager::Get()->SyncProjects();
            unsigned int musicDisabled;
            reinterpret_cast<unsigned char &>(musicDisabled) =
                reinterpret_cast<Stub *>(&g_ClientOptions->musicSystemDisabled)->GetByte_0xC();
            SoundManager *sound = SoundManager::Get();
            sound->music->Initialize(reinterpret_cast<const bool &>(musicDisabled));
            bool noAudio =
                !reinterpret_cast<Stub *>(&g_ClientOptions->debugOptions.disableSoundOcclusion)->GetByte_0xC();
            SoundManager::Get()->occlusionEnabled = noAudio;
            g_ClientOptions->ApplyAudioOptions();
            Graphics::IMoviePlayer *moviePlayer = static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer());
            if (moviePlayer != 0)
            {
                void *output = SoundManager::Get()->GetOutputHandle();
                moviePlayer->SetDirectSound(output);
            }
        }
    }
    return true;
}

// From src/App/0x00404350_EclipseGame_InitializeGame.cpp
// FUNCTION: 0x00404350
bool EclipseGame::InitializeGame()
{
    timerB4 = new EC::ITimer();
    timerB4->Update(0.0f);
    timerB8 = new EC::ITimer();
    timerB8->Update(0.0f);
    if (!Stub::ReturnFalse())
    {
        if (EngineServices::Get() != 0)
        {
            ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\ECWinApp.cpp", 0x58f, 0x16,
                       L"Initialize - ClientApp Start Services");
        }
    }
    if (!g_clientExoApp->Initialize())
    {
        return false;
    }
    CClientOptions *opts = g_ClientOptions;
    f208 = reinterpret_cast<Stub *>(&opts->debugOptions.disableCutscenes)->GetByte_0xC();
    if (f20a == 0)
    {
        f20a = reinterpret_cast<Stub *>(&opts->debugOptions.stfu)->GetByte_0xC();
    }
    if (f209 == 0)
    {
        f209 = reinterpret_cast<Stub *>(&opts->disableIntroMovies)->GetByte_0xC();
    }
    if (reinterpret_cast<Stub *>(&opts->debugOptions.suppressWarningPopups)->GetByte_0xC() != 0)
    {
        static_cast<ECLog *>(EngineServices::GetLog())->unk87A = 1;
    }
    DAT_00C1D078 = 0;
    Console::ExecuteFile(L"Startup");
    g_clientExoApp->PlayStartupMoviesOrReturnToStartMenu();
    return true;
}

// FUNCTION: 0x004044F0
bool EclipseGame::ShutdownSystems()
{
    g_clientExoApp->SendShutdownTelemetry();
    LogShutdown(0x766, 0x16, L"Shutdown - Start");
    shutdownStarted = 1;
    Graphics::SetMultiProcessorMode(false);
    if (unk1EC == 1)
        return false;

    unsigned char failed = 0;
    if (!ShutdownStart())
        failed = true;

    LogShutdown(0x781, 0x16, L"Shutdown - Game");
    if (!ShutdownGame())
        failed = true;

    LogShutdown(0x78a, 0x16, L"Shutdown - World Database");
    if (!ShutdownWorldDatabase())
    {
        LogShutdown(0x78e, 0, L"Shutdown of world database system failed");
        failed = true;
    }

    LogShutdown(0x793, 0x16, L"Shutdown - GUI");
    if (!ShutdownGUI())
    {
        LogShutdown(0x797, 0, L"Shutdown of GUI system failed");
        failed = true;
    }

    LogShutdown(0x79c, 0x16, L"Shutdown - Console");
    if (!ShutdownConsole())
    {
        LogShutdown(0x7a0, 0, L"Shutdown of graphics system failed");
        failed = true;
    }

    LogShutdown(0x7a5, 0x16, L"Shutdown - Input");
    if (!ShutdownInput())
    {
        LogShutdown(0x7a9, 0, L"Shutdown of input system failed");
        failed = true;
    }

    ReleaseRimNamed(L"globalvfx.rim");
    ReleaseRimNamed(L"guiglobal.rim");
    ReleaseRimNamed(L"designerscripts.rim");
    ReleaseRimNamed(L"global.rim");

    LogShutdown(0x7b6, 0x16, L"Shutdown - Graphics");
    if (!ShutdownGraphics())
    {
        LogShutdown(0x7ba, 0, L"Shutdown of graphics system failed");
        failed = true;
    }

    LogShutdown(0x7bf, 0x16, L"Shutdown - Sound");
    if (!ShutdownSound())
    {
        LogShutdown(0x7c3, 0, L"Shutdown of sound system failed");
        failed = true;
    }
    if (!ShutdownFacialAnimation())
        failed = true;

    LogShutdown(0x7d0, 0x16, L"Shutdown - Physics");
    if (!ShutdownPhysics())
    {
        LogShutdown(0x7d4, 0, L"Shutdown of Physics systems failed");
        failed = true;
    }

    GetAddInManager()->ReleaseAllResources();
    FUN_0042EBD0();
    LogShutdown(0x7e1, 0x16, L"Shutdown - Online Features");
    GetOnlineFeatures()->Shutdown();
    LogShutdown(0x7e6, 0x16, L"Shutdown - Resource Manager");
    if (!ShutdownResourceManager())
    {
        LogShutdown(0x7ea, 0, L"Shutdown of resource manager failed");
        failed = true;
    }

    CClientOptions::DestroyGlobals();
    LogShutdown(0x7f2, 0x16, L"Shutdown - Utilities");
    ShutdownUtilities();
    LogShutdown(0x802, 0x16, L"Shutdown - Shutdown complete");
    return failed != 1;
}

// FUNCTION: 0x00404B10
void EclipseGame::ProcessCommandLineOption(ECBase::ECString *key, ECBase::ECString *value, bool applyDirs)
{
    if (key->EqualsNoCase(L"cwd") == 1)
    {
        if (applyDirs)
            SetCurrentDirectoryW(value->c_str());
    }
    else if (key->EqualsNoCase(L"writedir") == 1)
    {
        if (applyDirs)
            strD4 = *value;
    }
    else if (key->EqualsNoCase(L"autologin") == 1)
    {
        strF0 = *value;
        f1E8 = 0;
    }
    else if (key->EqualsNoCase(L"width") == 1)
    {
        screenWidth = ((ECBase::ECString *)value)->WideToLong();
    }
    else if (key->EqualsNoCase(L"height") == 1)
    {
        screenHeight = ((ECBase::ECString *)value)->WideToLong();
    }
    else if (key->EqualsNoCase(L"singlecore") == 1)
    {
        singleCore = 1;
    }
    else if (key->EqualsNoCase(L"autoload") == 1)
    {
        f1E8 = 0;
        g_clientExoApp->playStartupMovies = 0;
        pendingStartupAction = 1;
    }
    else if (key->EqualsNoCase(L"prcreboot"))
    {
        if (g_clientExoApp != 0)
        {
            g_clientExoApp->playStartupMovies = 0;
            pendingStartupAction = 3;
            GetOnlineFeatures()->SetPrcRebootFlag(1);
        }
    }
    else if (key->EqualsNoCase(L"capturemovie") == 1)
    {
        f259 = 1;
        ECBase::ECString path;
        path = (ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"LOGS")) + *value) +
               static_cast<const ECBase::ECString &>("\\");
        ECFileAccess::CreateDirectory(path, true);
        Renderer::SetFlag_0xC1E8B7(1);
        g_graphics->SetScreenshotSequence(path);
        f250 = 1;
        static_cast<Console::Console *>(Console::Console::Get())->SetDisabled(true);
        captureFrameRate = 30.0f;
        f20a = 1;
        FacialAnimation::FacialAnimationManager *fam = FacialAnimation::FacialAnimationManager::Get();
        fam->SetIgnoreVoicePosition(1);
        f258 = 1;
        g_shadowRangeOverrideSq = 1500.0f;
        g_captureMovie = 1;
        SpeedTree::s_lodNearDistanceSq = 4.611686018427388e18f;
        SpeedTree::s_lodFarDistanceSq = 4.611686018427388e18f;
        f209 = 1;
    }
    else if (key->EqualsNoCase(L"greenscreen") == 1)
    {
        f199 = 1;
    }
    else if (key->EqualsNoCase(L"runcutscene") == 1)
    {
        ECBase::ECString copy(*value);
        if (copy.Find(L".cut", 0) == -1)
            copy.append(L".cut");
        str144 = copy;
        f251 = 1;
    }
    else if (key->EqualsNoCase(L"cutscenestage") == 1)
    {
        ECBase::ECString copy(*value);
        str160 = copy;
    }
    else if (key->EqualsNoCase(L"enabledeveloperconsole") == 1)
    {
        f270 = 1;
    }
}

// FUNCTION: 0x00405000
void EclipseGame::PauseWhileChunksPending()
{
    bool bVar1 = false;
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        CCArea *area = module->CurrentArea();
        if (area != 0 && area->chunkManager_658 != 0)
        {
            bVar1 = area->chunkManager_658->HasPendingRooms();
        }
    }
    g_areaChunkQueueEmpty = !bVar1;
    if (bVar1)
    {
        CClientExoApp *app = g_clientExoApp;
        if (app->pausedFlag.Get() == 0)
        {
            app->SetPaused(1, 0);
            this->pausedForPendingChunks = true;
        }
    }
    else
    {
        bool wasPaused = this->pausedForPendingChunks;
        if (wasPaused == true)
        {
            g_clientExoApp->SetPaused(0, 0);
            this->pausedForPendingChunks = !wasPaused;
        }
    }
}

// From src/App/0x00405A40_EclipseGame_ProcessCommandIni.cpp
// FUNCTION: 0x00405A40
void EclipseGame::ProcessCommandIni()
{
    ECFileAccess::FileAccess *f = new ECFileAccess::FileAccess(
        (void *)&static_cast<const ECBase::ECString &>(L".\\command.ini"), DAT_00AF0444, DAT_00AF0458, 2);
    ECBase::ECString text;
    ECBase::ECString key;
    ECBase::ECString value;
    unsigned nl = 0;
    unsigned pos = 0;
    if (f)
    {
        char *buf = (char *)::operator new(f->Size() + 1);
        if (buf)
        {
            unsigned n = f->Read(buf, 1, f->Size());
            if (n > 0)
            {
                AssignCommandText(text, buf);
                while (pos < n)
                {
                    if (nl > n)
                        break;
                    nl = text.find(10, pos);
                    if (nl <= n)
                    {
                        unsigned eq = (unsigned)text.find_first_of(L" =", pos);
                        if (eq < nl)
                        {
                            key = text.CheckedSubstring(pos, eq - pos).Trim(L"\n\r \t=");
                            value = text.CheckedSubstring(eq + 1, nl - eq).Trim(L"\n\r \t=");
                        }
                        else
                        {
                            key = text.CheckedSubstring(pos, nl - pos).Trim(L"\n\r \t=");
                            value = g_emptyString;
                        }
                        ProcessCommandLineOption(&key, &value, false);
                        pos = nl + 1;
                    }
                }
            }
            ::operator delete(buf);
        }
        delete f;
    }
}

// FUNCTION: 0x004063B0
bool EclipseGame::CreateGUISystem()
{
    if (!IsInputSuspended())
    {
        GUI::DragonAgeGUISystem *sys = new GUI::DragonAgeGUISystem();
        sys->attr238 = g_ClientOptions->debugOptions.showRawFormattingTags;
        bool r = g_clientExoApp->SetGUISystem(sys);
        if (f250 != 0)
        {
            sys->SetGuiVisible(false);
        }
        return r;
    }
    GUI::NullGUISystem *n = new GUI::NullGUISystem();
    return g_clientExoApp->SetGUISystem(n);
}

// FUNCTION: 0x004068C0
void EclipseGame::DestroyScene(Graphics::ISceneInstance *scene)
{
    bool bl = false;
    ECBase::ECList<void *>::Cursor it;
    if (scene != 0)
    {
        void *front = scenes.GetFirst(&it);
        Graphics::ISceneInstance *cur = *(Graphics::ISceneInstance **)front;
        while (it.second)
        {
            if (cur == scene)
            {
                Graphics::ISceneInstance *pv = g_graphics->GetCurrentScene();
                if (pv == cur)
                {
                    bl = true;
                }
                scenes.erase(&it);
                if (bl)
                {
                    void **top = reinterpret_cast<ECStack<void *> &>(scenes).Top(&it);
                    Graphics::ISceneInstance *v = *(Graphics::ISceneInstance *volatile *)top;
                    g_graphics->SetCurrentScene(v);
                }
                break;
            }
            cur = *(Graphics::ISceneInstance **)scenes.GetNext_0xC(&it);
        }
        g_graphics->DestroyScene(scene);
    }
}

// FUNCTION: 0x00406E10
EclipseGame::~EclipseGame()
{
    CClientExoApp::DestroyInstance();
    Eclipse::DestroyGraphics();
}

// From src/App/0x00407E00_EclipseGame_Destroy.cpp
// FUNCTION: 0x00407E00
void __cdecl EclipseGame::Destroy(void)
{
    if (g_eclipseGame != 0)
    {
        delete g_eclipseGame;
        g_eclipseGame = 0;
    }
}

// FUNCTION: 0x00407E30
void EclipseGame::ProcessCommandLine(ECBase::ECString *commandLine, bool applyDirs)
{
    unsigned end = commandLine->size();
    unsigned p = 0;
    do
    {
        __pragma(inline_depth(0)) p = commandLine->find(L'-', p);
        __pragma(inline_depth(255)) if (p == 0xffffffff) return;
        {
            ECBase::ECString key;
            ECBase::ECString value;
            ++p;
            while (p != end)
            {
                if (!iswalnum(CommandLineCharAt(commandLine, p)))
                {
                    if (p != end && CommandLineCharAt(commandLine, p) == L'=')
                    {
                        ++p;
                        while (p != end && !(CommandLineCharAt(commandLine, p) == L'-'))
                        {
                            value.append(1, CommandLineCharAt(commandLine, p));
                            ++p;
                        }
                        __pragma(inline_depth(0)) value = value.Trim(DAT_00ADEE0C);
                        __pragma(inline_depth(255))
                    }
                    break;
                }
                key.append(1, CommandLineCharAt(commandLine, p));
                ++p;
            }
            ProcessCommandLineOption(&key, &value, applyDirs);
        }
    } while (p != 0xffffffff && p != end);
}

// FUNCTION: 0x0040AE60
Graphics::ISceneInstance *EclipseGame::CreateScene(bool createGuiScene, bool arg2)
{
    Graphics::ISceneInstance *scene = g_graphics->CreateScene();
    void *sceneValue = scene;
    if (createGuiScene || !mainScene)
    {
        Graphics::ICamera *camera =
            new GraphicsStructures::SceneCamera(&static_cast<const ECBase::ECString &>(L"SceneCamera"), true, 0);
        scene->SetCamera(camera, true, true);
        if (arg2)
            camera->CreateGuiScene();
        else
            camera->SetScene(static_cast<Graphics::ISceneInstance *>(guiScene));
        camera->SetFieldOfView(1.25f);
        camera->SetNearFar(0.15000000596046448f, g_cameraFarClipDistance);
        SetCameraViewport(camera, g_graphics);
    }
    else
    {
        scene->SetCamera(mainScene->GetCamera(), false, true);
    }
    scenes.push_back(sceneValue);
    return scene;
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

// Constructs game state and creates the engine, graphics, and client services.
// FUNCTION: 0x0040DCB0
EclipseGame::EclipseGame(Eclipse::PlatformWin32 *platform)
    : level(-1), str4(), str20(), scenes(0), vec54(true), unk70(0.0f), unk74(4.0f), unk78(1.0f), unk7C(1.0f),
      unk80(0.0f), unk84(0.0f), unk88(0.0f), unk8C(1.0f), mutex90(true, 0), unkB0(60.0f),
      exitCodeField(ResetTimers(*this, s_infinity, s_infinity)),
      platform(reinterpret_cast<Eclipse::IPlatform *>(platform)), exitRequested(0), applyGammaPending(1), strD4(),
      strF0(), str10C(), startupScript(), str144(), str160(), str17C(), unk198(0), f199(0), pendingStartupAction(0),
      str1A0(), restartRequested(0), str1C4(), autosavingForRestart(0), unk1E4(0), f1E8(1), unk1EC(0),
      rendererReloadPending(0), unk1EE(0), unk1F0(0), unk1F1(0), singleCore(0), vec1F8(0), f208(0), f20a(0),
      pausedForPendingChunks(0), unk20C(0), unk20E(0), unk20F(0), screenWidth(0), screenHeight(0), voLanguage(L""),
      locale(L""), f250(0), f251(0), captureFrameRate(0.0f), f258(0), f259(0), unk25A(0), shutdownStarted(0),
      frameCount(0), f270(0)
{
    EngineServices::CreateServices(this);
    reinterpret_cast<Stub *>(this)->NoOp();
    tickCount = GetTickCount();
    Eclipse::CreateGraphics();
    CClientExoApp::CreateInstance();
}

// From src/App/0x0040DF70_EclipseGame_Create.cpp
// FUNCTION: 0x0040DF70
void *EclipseGame::Create(void *platform)
{
    EclipseGame *p = new EclipseGame((Eclipse::PlatformWin32 *)(platform));
    g_eclipseGame = p;
    return p;
}

// FUNCTION: 0x0040E4F0
bool EclipseGame::InitializeGraphics()
{
    bool d410;
    bool uVar3;
    int iStack44;
    int iVar6;
    int iVar7;
    unsigned int uVar5;
    char cVar2;
    CClientOptions *opts;
    bool b30;
    float v[4];

    GUI::InstallScaleformAllocators();
    cVar2 = platform->CreateMainWindow();
    if (cVar2 == 1)
    {
        g_graphics->EnableGameRendering();
        g_graphics->GetFrequency();
        g_graphics->vf40();
        g_graphics->IsFullScreen();
        b30 = (static_cast<EngineServices *>(EngineServices::Get())->GetByte_0xE4() == 0);
        opts = g_ClientOptions;
        d410 = GetGraphicsOption(opts->fullScreen);
        iStack44 = opts->resolutionWidth.Get();
        iVar6 = opts->resolutionHeight.Get();
        if (static_cast<unsigned int>(screenWidth) > 0)
        {
            iStack44 = screenWidth;
        }
        if (static_cast<unsigned int>(screenHeight) > 0)
        {
            iVar6 = screenHeight;
        }
        g_graphicsThreadId = Multithreading::GetCurrentThreadId();
        iVar7 = opts->graphicsDetailLevel.Get();
        if (iVar7 < 0)
        {
            iVar7 = 0;
        }
        else if (iVar7 > 3)
        {
            iVar7 = 3;
        }
        SetGraphicsDetailLevel(iVar7);
        iVar7 = opts->texturePack.Get();
        ::SetTextureQuality(iVar7);
        uVar3 = GetGraphicsOption(opts->debugOptions.enableDefaultPoolTextures);
        g_graphics->SetIgnoreVoicePosition(uVar3);
        uVar3 = GetGraphicsOption(opts->debugOptions.enableCharacterLightRig);
        g_graphics->SetFlag_0xC7(uVar3);
        ECBase::ECString name(*opts->debugOptions.defaultSubmissionQueue.GetValueAddress());
        g_graphics->SetString_0xD0(name);
        Eclipse::IGraphicsInternal *gfx = g_graphics;
        uVar5 = reinterpret_cast<unsigned int>(platform->vf10());
        cVar2 = gfx->StartRenderer(uVar5, iStack44, iVar6, d410, b30, 0);
        if (unk198 != 0)
        {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 1.0f;
            v[3] = 1.0f;
            g_graphics->SetClearColor(v);
        }
        else if (f199 != 0)
        {
            v[0] = 0.0f;
            v[1] = 1.0f;
            v[3] = 1.0f;
            v[2] = 0.0f;
            g_graphics->SetClearColor(v);
        }
        if (cVar2 != 0)
        {
            EclipseGame::Get()->CreateScenes();
            D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->vfunction8();
            d410 = GetGraphicsOption(opts->debugOptions.enableAnimation);
            g_graphics->SetFlag_BF7B74(d410);
            d410 = GetGraphicsOption(opts->debugOptions.enableFullPixelShaders);
            g_graphics->SetSimplePixelShaders(!d410);
            if (GetGraphicsOption(opts->debugOptions.enableAdaptiveLod))
            {
                EC::ChunkManager::SetGlobalFlags(1);
            }
            else
            {
                EC::ChunkManager::ClearGlobalFlags(1);
            }
            d410 = GetGraphicsOption(opts->enableFrameBufferEffects);
            g_graphics->SetFrameEffectsEnabled(d410);
            d410 = GetGraphicsOption(opts->debugOptions.forceTextureMemoryLimit);
            TexManager::TextureManager::Get()->SetFlag_0xA9(d410, 0);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x0040E850
bool EclipseGame::Initialize()
{
    if (unk1EC == 1)
        return false;

    UpdateSplashScreenTask *task = new UpdateSplashScreenTask(reinterpret_cast<SplashSubobject *>(platform));
    Multithreading::ThreadManager::Get()->QueueTask(task, 0);
    int show = !IsInputSuspended();
    Eclipse::PlatformWin32 *pw = static_cast<Eclipse::PlatformWin32 *>(platform);
    pw->showCommand = show;

    LogShutdown(1589, 0x16, L"Initialize - Verify Platform capabilities");
    if (!platform->IsSSESupported())
    {
        LogShutdown(1594, 0, L"Failed to ValidateCapabilities");
        return false;
    }

    LogShutdown(1600, 0x16, L"Initialize - Resource Manager");
    if (!ECResMan::SetUpSources(this))
    {
        LogShutdown(1604, 0, L"Failed to initialize ResourceManager");
        return false;
    }

    LogShutdown(1630, 0x16, L"Initialize - World Database");
    if (!InitializeWorldDatabase())
    {
        LogShutdown(1636, 0, L"Failed to initialize WorldDatabase");
        return false;
    }

    LogShutdown(1643, 0x16, L"Initialize - Physics");
    if (!InitializePhysics())
    {
        LogShutdown(1650, 0, L"Failed to initialize Physics");
        CTlkTable::CreateGlobal(g_clientExoApp);
        LocString message(408344u);
        LocString caption(0x295d2u);
        MessageBoxW(0, message.GetText()->c_str(), caption.GetText()->c_str(), MB_SYSTEMMODAL | MB_ICONWARNING);
        return false;
    }

    LogShutdown(1667, 0x16, L"Initialize - Facial Animation");
    if (!InitializeFacialAnimation())
    {
        LogShutdown(1672, 0, L"Failed to initialize facial animation");
        return false;
    }

    LogShutdown(1676, 0x16, L"Initialize - Graphics");
    if (!InitializeGraphics())
    {
        LogShutdown(1681, 0, L"Failed to initialize GraphicsSystems");
        CTlkTable::CreateGlobal(g_clientExoApp);
        LocString message(399578u);
        LocString caption(0x295d2u);
        MessageBoxW(0, message.GetText()->c_str(), caption.GetText()->c_str(), MB_SYSTEMMODAL | MB_ICONWARNING);
        return false;
    }

    LogShutdown(1697, 0x16, L"Initialize - Input");
    if (!InitializeInput())
    {
        LogShutdown(1702, 0, L"Failed to initialize InputSystem");
        return false;
    }

    LogShutdown(1706, 0x16, L"Initialize - Console");
    if (!InitializeConsole())
    {
        LogShutdown(1711, 0, L"Failed to initialize Console");
        return false;
    }

    LogShutdown(1715, 0x16, L"Initialize - GUI");
    if (!CreateGUISystem())
    {
        LogShutdown(1720, 0, L"Failed to initialize GUI");
        return false;
    }

    LogShutdown(1724, 0x16, L"Initialize - Game");
    if (!InitializeGame())
    {
        LogShutdown(1729, 0, L"Failed to initialize Game");
        return false;
    }

    LogShutdown(1733, 0x16, L"Initialize - Sound");
    if (!InitializeSound())
    {
        LogShutdown(1738, 0, L"Failed to initialize SoundSystem");
        return false;
    }

    LogShutdown(1742, 0x16, L"Initialize - GUISounds");
    if (!InitializeGUISounds())
    {
        LogShutdown(1747, 0, L"Failed to initialize GUI sounds");
        return false;
    }

    LogShutdown(1751, 0x16, L"Initialize - Online Features");
    if (!InitializeOnlineFeatures())
    {
        LogShutdown(1755, 0, L"Failed to initialize online component");
    }

    LoadCoreRimFiles();
    Eclipse::IPlatform *__restrict window = platform;
    g_splashScreenActive = false;
    window->SetForegroundWindow();
    return true;
}

// FUNCTION: 0x0040F000
void EclipseGame::SetUpFileAliases()
{
    ECBase::ECString userDir;
    ECBase::ECString voLang;
    ECBase::ECString unusedStr;

    userDir.Assign(L".\\");
    if (strD4.size() == 0)
    {
        wchar_t folderPath[MAX_PATH];
        if (SHGetFolderPathW(0, CSIDL_PERSONAL, 0, 0, folderPath) == S_OK)
        {
            userDir.Assign(folderPath);
            if (CharAtClamped(userDir, userDir.size() - 1) != L'\\')
            {
                userDir.append(L"\\");
            }
        }
    }
    else
    {
        if (CharAtClamped(strD4, strD4.size() - 1) != L'\\')
        {
            strD4.append(L"\\");
        }
        if (ECFileAccess::CreateDirectory(strD4, true))
        {
            userDir = strD4;
        }
    }

    str20.Assign(L".\\");
    wchar_t cwdBuf[MAX_PATH];
    if (_wgetcwd(cwdBuf, MAX_PATH) != 0)
    {
        ECBase::ECString cwdStr(cwdBuf);
        ECBase::ECString modPath = cwdStr + L"\\modules";
        ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
        if (!ECFileAccess::FindAllFiles(&modPath, &files, false))
        {
            int pos = (int)cwdStr.rfind(L'\\');
            if (pos >= 0)
            {
                cwdStr = cwdStr.Left(pos + 1);
                modPath = cwdStr + L"modules";
                if (ECFileAccess::FindAllFiles(&modPath, &files, false))
                {
                    str20 = cwdStr;
                }
            }
        }
    }

    ECBase::ECString installedCode = ReadInstalledCode();
    ECBase::ECString localeName = CodeToLocaleName(installedCode);

    bool bothEmpty = false;
    if (*g_ClientOptions->attr118.GetValueAddress() == L"" && *g_ClientOptions->attr140.GetValueAddress() == L"")
    {
        bothEmpty = true;
    }

    userDir = userDir + L"BioWare\\Dragon Age\\";

    if (voLanguage == "")
    {
        ECBase::ECString voDir = str20 + L"packages\\core\\audio\\vo";
        ECBase::ECString wantedVo(*g_ClientOptions->attr140.GetValueAddress());
        ECBase::ECDynArray<ECBase::ECString> voFallbacks(0);
        if (localeName.size() != 0)
        {
            voFallbacks.push_back(localeName);
        }
        voFallbacks.push_back(L"en-us");
        if (!FindLanguageEntry(voDir, L"VO Language", wantedVo, voFallbacks, voLang))
        {
            if (voLang.size() != 0)
            {
                g_ClientOptions->attr140.Set(voLang);
                g_ClientOptions->SaveToDragonAgeIni();
            }
            else if (!Stub::ReturnFalse() && EngineServices::Get() != 0)
            {
                ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\ECWinApp.cpp", 0x88d, 0,
                           L"Could not find a valid folder for the VO language setting %s (as "
                           L"specified in DragonAge.ini) in path %s",
                           g_ClientOptions->attr140.GetValueAddress()->c_str(), voDir.c_str());
            }
        }
    }
    else
    {
        voLang = voLanguage;
    }

    ECBase::ECString foundTlk;
    ECBase::ECString tlkDir = str20 + L"packages\\core\\data\\talktables";
    ECBase::ECString wantedTlk = (L"core_" + *g_ClientOptions->attr118.GetValueAddress()) + L".tlk";
    ECBase::ECDynArray<ECBase::ECString> tlkFallbacks(0);
    if (localeName.size() != 0)
    {
        tlkFallbacks.push_back((L"core_" + localeName) + L".tlk");
    }
    tlkFallbacks.push_back(L"core_en-us.tlk");
    if (!FindLanguageEntry(tlkDir, L"Locale Language (Talk Tables)", wantedTlk, tlkFallbacks, foundTlk))
    {
        if (foundTlk.size() != 0)
        {
            foundTlk = foundTlk.CheckedSubstring(5, -1);
            foundTlk = foundTlk.CheckedSubstring(0, foundTlk.find_first_of(L"_.", 0));
            g_ClientOptions->attr118.Set(foundTlk);
            g_ClientOptions->SaveToDragonAgeIni();
        }
        else if (!Stub::ReturnFalse() && EngineServices::Get() != 0)
        {
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\ECWinApp.cpp", 0x8b3, 0,
                       L"Could not find a valid file for the Locale language (Talk Tables) "
                       L"setting %s (as specified in DragonAge.ini) in path %s",
                       g_ClientOptions->attr118.GetValueAddress()->c_str(), tlkDir.c_str());
        }
    }

    if (bothEmpty)
    {
        CClientOptions *opts = g_ClientOptions;
        if (*opts->attr118.GetValueAddress() != opts->attr140.GetValueAddress())
        {
            g_ClientOptions->attr78.Set(1);
        }
    }

    ECFileAccess::CreateDirectory(userDir + L"packages\\core\\override", true);
    ECFileAccess::CreateDirectory(userDir + L"packages\\core\\data", true);
    ECFileAccess::CreateDirectory(userDir + L"AddIns", true);
    ECFileAccess::CreateDirectory(userDir + L"Offers", true);

    AddAlias(L"OPTIONS", userDir + L"Settings\\");
    AddAlias(L"PLAYERS", userDir + L"Characters\\");
    AddAlias(L"LOGS", userDir + L"Logs\\");
    AddAlias(L"SCREENSHOTS_USER", userDir + L"Screenshots\\User\\");
    AddAlias(L"SCREENSHOTS_ACHIEVEMENT", userDir + L"Screenshots\\Achievements\\");
    AddAlias(L"SCREENSHOTS_STORY", userDir + L"Screenshots\\Story\\");
    AddAlias(L"SEEDEDCHARACTERS", userDir + L"Pre-release Characters\\");
    AddAlias(L"BUILD_ADDINS", str20 + L"AddIns\\");
    AddAlias(L"ADDINS", userDir + L"AddIns\\");
    AddAlias(L"BUILD_OFFERS", str20 + L"Offers\\");
    AddAlias(L"OFFERS", userDir + L"Offers\\");
    AddAlias(L"WRITE_OVERRIDE", userDir + L"packages\\core\\override\\");
    AddAlias(L"WRITE_PATCH", userDir + L"packages\\core\\patch\\");
    AddAlias(L"WRITE_LOCALE", userDir + L"packages\\core\\locale\\");
    AddAlias(L"WRITE_DATA", userDir + L"packages\\core\\data\\");
    AddAlias(L"WRITE_MODULES", userDir + L"modules\\");
    AddAlias(L"PACKAGES", str20 + L"packages\\");
    AddAlias(L"OVERRIDE", str20 + L"packages\\core\\override\\");
    AddAlias(L"PATCH", str20 + L"packages\\core\\patch\\");
    AddAlias(L"LOCALE", str20 + L"packages\\core\\locale\\");
    AddAlias(L"DATA", str20 + L"packages\\core\\data\\");
    AddAlias(L"TOOLSET", str20 + L"packages\\core\\toolset\\");
    AddAlias(L"MODULES", str20 + L"modules\\");
    AddAlias(L"CURSORS", str20 + L"packages\\core\\data\\cursors\\");
    AddAlias(L"ENV", str20 + L"packages\\core\\env\\");
    AddAlias(L"AUDIO_SOUND", str20 + L"packages\\core\\audio\\sound\\");
    AddAlias(L"AUDIO_VO", ((str20 + L"packages\\core\\audio\\vo\\") + voLang) + L"\\");
    AddAlias(L"CAMP_OVERRIDE", L"\\override\\");
    AddAlias(L"CAMP_TOOLSET", L"\\toolset\\");
    AddAlias(L"CAMP_DATA", L"\\data\\");
    AddAlias(L"CAMP_LOCALE", L"\\locale\\");
    AddAlias(L"CAMP_PATCH", L"\\patch\\");
    AddAlias(L"CAMP_AUDIO_SOUND", L"\\audio\\sound\\");
    AddAlias(L"CAMP_AUDIO_VO", (L"\\audio\\vo\\" + voLang) + L"\\");
    AddAlias(L"CHARACTERS", L"\\override\\");
    AddAlias(L"CAMP_ENV", L"\\env\\");
    AddAlias(L"ADDINS_ENV", L"\\core\\env\\");
}

// FUNCTION: 0x00410D30
int EclipseGame::Run(void *commandLine)
{
    ProcessCommandLine(static_cast<ECBase::ECString *>(commandLine), true);
    CClientOptions::CreateGlobals();
    SetUpFileAliases();
    if (EngineServices::Get() != 0)
    {
        SetLogDirectory(L"LOGS");
    }
    if (EngineServices::Get() != 0)
    {
        SetGameLogFile(L"DragonAge");
    }
    ProcessCommandLine(static_cast<ECBase::ECString *>(commandLine), false);
    ProcessCommandIni();
    Multithreading::ThreadManager *tm = (Multithreading::ThreadManager *)Multithreading::ThreadManager::Get();
    unsigned char mode = singleCore;
    tm->Initialize(reinterpret_cast<bool &>(mode));
    Multithreading::Task *t1 = (Multithreading::Task *)new Eclipse::InitializeTask();
    tm->QueueTask(t1, 0);
    tm->StartAndWait();
    tm->DrainWorkerQueues();
    tm->ResetEvent();
    Multithreading::Task *t2 = (Multithreading::Task *)new Eclipse::ShutdownTask();
    tm->QueueTask(t2, 0);
    tm->WaitEvent();
    tm->StopWorkerThreads();
    if (EngineServices::Get() != 0)
    {
        static_cast<ECLog *>(EngineServices::GetLog())->CloseLogFile();
    }
    return exitCodeField;
}

// FUNCTION: 0x00410F00
void EclipseGame::RemoveQueuedSceneObjects()
{
    int count = vec1F8.size();
    for (int i = 0; i < count; ++i)
    {
        GraphicsStructures::Object *&slot = vec1F8[i];
        Eclipse::IGraphicsInternal *graphics = g_graphics;
        GraphicsStructures::Object *object = slot;
        graphics->GetCurrentScene()->RemoveObject(object, false);
        delete object;
    }
    vec1F8.Clear(false);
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

// FUNCTION: 0x005DD7D0
ECBase::ECString EclipseGame::GetVOLanguageOverride()
{
    return voLanguage;
}

// FUNCTION: 0x005DD800
ECBase::ECString EclipseGame::GetLocaleOverride()
{
    return locale;
}

// FUNCTION: 0x0068CD60
int EclipseGame::IsCapturingMovie()
{
    if (captureFrameRate != 0.0f)
    {
        return 1;
    }
    return 0;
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

int EclipseGame::s_exitCode;

float EclipseGame::s_infinity;
