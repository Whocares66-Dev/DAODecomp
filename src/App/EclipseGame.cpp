// The original translation unit of the object 0x00401F30..0x00402910 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <limits>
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
#include "Language.h"
#include "ModuleResourceManager.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/ThreadManager.h"
#include "OnlineFeatures.h"
#include "Physics/PhysicsManager.h"
#include "SoundManager.h"

bool IsLogSuppressed();

#include "WorldDatabase.h"
#include "UpdateSplashScreenTask.h"
#include "Resources.h"
#include "CTlkTable.h"
#include "LocString.h"
#include "MapWithDescriptor.h"
#include "ECBase/ECDynArray.h"
#include <math.h>
#include "ECResMan.h"

bool g_splashScreenActive = true;

#include <direct.h>
#include <shlobj.h>
#include <wctype.h>
#undef CreateDirectory

EclipseGame *g_eclipseGame;

double DAT_00c1d0a8 = HUGE_VAL;

MapWithDescriptor DAT_00c1d0b0((LocString()));

MapWithDescriptor DAT_00c1d0e8((LocString()));

MapWithDescriptor DAT_00c1d120((LocString()));

MapWithDescriptor DAT_00c1d158((LocString()));

#pragma bss_seg(push, ".bss$eg0")

static ECBase::ECDynArray<unsigned int> s_eclipseGameUnusedIds(0);

#pragma bss_seg(pop)

MapWithDescriptor DAT_00c1d2b8((LocString()));

MapWithDescriptor DAT_00c1d2f0((LocString()));

MapWithDescriptor DAT_00c1d328((LocString()));

MapWithDescriptor DAT_00c1d360((LocString()));

extern Eclipse::IGraphicsInternal *g_graphics;

AddInsManager g_addInsManager;

OnlineFeatures g_onlineFeatures;

extern EngineServices *g_services;

CClientOptions *g_ClientOptions;

extern std::vector<ECBase::ECString> g_resourceSourceSkipNames;

extern const double DAT_00ADE210;

extern const float g_cameraFarClipDistance = 4000.0f;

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

bool __stdcall FindLanguageEntry(const ECBase::ECString *path, void *unused, ECBase::ECString *wanted,
                                 ECBase::ECDynArray<ECBase::ECString> *fallbacks, ECBase::ECString *out);

} // namespace ECFileAccess

template <class MemFn, class FreeFn> static __forceinline MemFn AsEclipseGameMethod(FreeFn fn)
{
    union {
        FreeFn f;
        MemFn m;
    } u;
    u.f = fn;
    return u.m;
}

void FUN_0042EBD0();

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(0)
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
    ECResMan::Manager()->AddSource(&name, 1, priority, &g_resourceSourceSkipNames, 0, flags, 0);
}

static __forceinline void ReleaseRimNamed(const ECBase::ECString &name)
{
    ECResMan::Manager()->ReleaseRim(name);
}

static __forceinline void LogShutdown(int line, unsigned short level, const wchar_t *message)
{
    if (!IsLogSuppressed() && EngineServices::Get())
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

unsigned char g_eclipseStartupFlag;

unsigned char g_removeQueuedSceneObjectsEnabled = 1;

template __declspec(noinline) std::pair<std::list<void *>::iterator, bool>::pair();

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
    return option.Get();
}

#include <windows.h>
#include <new>
#include <string.h>
#include "NameSlot.h"
#include "Multithreading/Mutex.h"
#include "BuildVersion.h"
#include "RandomGenerator.h"

extern EngineServices *g_services;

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

// From src/App/0x00401F40_EngineServices_CreateServices.cpp
// FUNCTION: 0x00401F40
bool EngineServices::CreateServices()
{
    g_services = new EngineServices();
    return true;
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

// the character at offset, the terminator past the end (CAppearance::VariationModelName
// and CharGenMorphConfig::HandleElement call it)
// FUNCTION: 0x00403E00
wchar_t &ECBase::ECString::_Ptr_at_clamped(unsigned int offset)
{
    if (offset <= size())
        return BaseString::operator[](offset);
    return BaseString::operator[](size());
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
    if (!g_ClientOptions->soundDisabled.Get())
    {
        unsigned int h = reinterpret_cast<unsigned int>(platform->vf10());
        unsigned int b;
        *(unsigned char *)&b = g_ClientOptions->useStereoSound.Get();
        if (SoundManager::Get()->Initialize(0, b, h))
        {
            SoundManager::Get()->SyncProjects();
            bool musicDisabled = g_ClientOptions->musicSystemDisabled.Get();
            SoundManager *sound = SoundManager::Get();
            sound->music->Initialize(musicDisabled);
            bool noAudio = !g_ClientOptions->debugOptions.disableSoundOcclusion.Get();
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
    if (!IsLogSuppressed())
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
    f208 = opts->debugOptions.disableCutscenes.Get();
    if (f20a == 0)
    {
        f20a = opts->debugOptions.stfu.Get();
    }
    if (f209 == 0)
    {
        f209 = opts->disableIntroMovies.Get();
    }
    if (opts->debugOptions.suppressWarningPopups.Get() != 0)
    {
        static_cast<ECLog *>(EngineServices::GetLog())->suppressWarningPopups = 1;
    }
    g_eclipseStartupFlag = 0;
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
        const_cast<ECBase::ECString &>(static_cast<const ECBase::ECString &>(L".\\command.ini")), DAT_00AF0444,
        DAT_00AF0458, 2);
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
                    void **top = static_cast<ECStack<void *> &>(static_cast<ECBase::ECList<void *> &>(scenes)).Top(&it);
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

int EclipseGame::s_exitCode;

float EclipseGame::s_infinity = std::numeric_limits<float>::infinity();

// FUNCTION: 0x0054F810
bool EclipseGame::IsConsoleEnabled()
{
    return f270;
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

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EclipseGame::OnInitializeConsole()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EclipseGame::ShutdownConsole()
{
    return 1;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool EclipseGame::ShutdownInput()
{
    return 1;
}
