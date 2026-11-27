#include "EclipseGame.h"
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

#include <direct.h>
#include <shlobj.h>
#include <wctype.h>

#undef CreateDirectory

extern EclipseGame* g_eclipseGame;
extern Eclipse::IGraphicsInternal* g_graphics;
extern AddInsManager g_addInsManager;
extern OnlineFeatures g_onlineFeatures;
extern EngineServices* g_services;
extern CClientOptions* g_ClientOptions;
extern std::vector<ECBase::ECString> g_resourceSourceSkipNames;
extern wchar_t DAT_00ADEE0C[];
extern const double DAT_00ADE210;
extern float g_cameraFarClipDistance;
extern float g_framesPerSecond;
extern float g_soundCpuUsage;
extern unsigned char g_areaChunkQueueEmpty;
extern unsigned char g_captureMovie;
extern float g_shadowRangeOverrideSq;

namespace SpeedTree { extern float s_lodNearDistanceSq, s_lodFarDistanceSq; }
namespace Renderer { void __cdecl SetFlag_0xC1E8B7(unsigned char value); }

namespace ECFileAccess {
bool __cdecl CreateDirectory(const ECBase::ECString& path, bool recursive);
bool __cdecl FindAllFiles(const ECBase::ECString* path, ECBase::ECList<DirectoryEntry>* files, bool sort);
}

void FUN_0042EBD0();

template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString& value);
template<> std::vector<ECBase::ECString>::~vector();

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(0) {}

static __forceinline const wchar_t& CharAtClamped(const ECBase::ECString& s, unsigned int idx)
{
    if (idx <= s.length())
        return s[idx];
    return s[s.length()];
}

namespace Eclipse {
void __cdecl DestroyGraphics();
}

template<> void std::list<void*>::push_back(void* const& value);
template<> GraphicsStructures::Object* ECBase::ECDynArray<GraphicsStructures::Object*>::s_default;

static __forceinline wchar_t CommandLineCharAt(const ECBase::ECString* s, unsigned p)
{
    if (p <= s->GetLength())
        return s->textref()[p];
    return 0;
}

static __forceinline void SetCameraViewport(Graphics::ICamera* camera, Eclipse::IGraphicsInternal* graphics)
{
    camera->SetViewport(0, 0, graphics->vf40(), graphics->GetFrequency());
}

static __forceinline void ReleaseSourceByName(const ECBase::ECString& name)
{
    ECResMan::Manager()->ReleaseSource(name);
}

static __forceinline void RemoveAliasByName(const ECBase::ECString& name)
{
    ECFileAccess::Aliases::Get()->Remove(const_cast<ECBase::ECString*>(&name));
}

static __forceinline void AddAlias(const ECBase::ECString& name, const ECBase::ECString& path)
{
    ECFileAccess::Aliases::Get()->Add(const_cast<ECBase::ECString*>(&name), const_cast<ECBase::ECString*>(&path));
}

static __forceinline void AddTextureSource(const ECBase::ECString& name, int priority, int flags)
{
    ECResMan::Manager()->AddSource(const_cast<ECBase::ECString*>(&name), 1, reinterpret_cast<void*>(priority),
                                  &g_resourceSourceSkipNames, 0, reinterpret_cast<void*>(flags), 0);
}

static __forceinline void ReleaseRimNamed(const ECBase::ECString& name)
{
    ECResMan::Manager()->ReleaseRim(name);
}

static __forceinline void LogShutdown(int line, unsigned short level, const wchar_t* message)
{
    if (!Stub::ReturnFalse() && EngineServices::Get())
        ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\ECWinApp.cpp", line, level, message);
}

// FUNCTION: 0x00401BD0
void EclipseGame::RequestExit(int exitCode)
{
    Multithreading::ScopedLock lock(&mutex90, false);
    lock.Lock(-1);
    exitCodeField = exitCode;
    unkCD = 1;
}

// FUNCTION: 0x00401F30
EclipseGame* EclipseGame::Get()
{
    return g_eclipseGame;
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
void EclipseGame::InitializePhysics()
{
    platform->InitializePhysics();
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
    SoundManager* sm = SoundManager::Get();
    sm->Shutdown();
    return true;
}

// FUNCTION: 0x00402090
bool EclipseGame::ShutdownGame()
{
    CNetLayer* net = g_clientExoApp->netLayer;
    if (net != 0) {
        net->DisconnectIfConnected();
    }
    g_clientExoApp->ShutdownGame();
    if (timerB4 != 0) {
        delete timerB4;
    }
    timerB4 = 0;
    if (timerB8 != 0) {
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
    timerB4->Update(unk254);
    unkBC = timerB4->GetDeltaSeconds();
    Animation::AnimationManager::Get()->Update(timerB4->GetTotalSeconds());
    if (!(unkBC > 0.0f))
        return;
    float s = s_smoothedFps;
    s = s + unkBC * (1.0f / unkBC - s);
    if ((double)s < DAT_00ADE210) {
        s_smoothedFps = 0.0f;
        return;
    }
    s_smoothedFps = s;
}

// FUNCTION: 0x00402690
bool EclipseGame::UpdateRenderTimer()
{
    timerB8->Update(unk254);
    float tmp = timerB8->GetDeltaSeconds();
    unkC0 = tmp;
    g_graphics->AdvanceApplicationTime(tmp);
    Eclipse::IGraphicsInternal* gfx = g_graphics;
    gfx->SetSceneTime(timerB8->GetTotalSeconds());
    if (unkC0 != 0.0f) {
        tmp = g_framesPerSecond;
        tmp = tmp + unkC0 * (1.0f / unkC0 - tmp);
        if (tmp < DAT_00ADE210) {
            g_framesPerSecond = 0.0f;
        } else {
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
void* EclipseGame::GetClientRect(void* out)
{
    platform->GetClientRect((int*)(out));
    return out;
}

// FUNCTION: 0x004027E0
void EclipseGame::SetDisplayMode(int width, int height, bool fullscreen)
{
    platform->SetPendingDisplayMode(width, height, fullscreen);
}

// FUNCTION: 0x004028C0
void EclipseGame::SetCurrentScene(void* scene)
{
    if (scene == 0) {
        g_graphics->SetCurrentScene((Graphics::ISceneInstance*)mainScene);
        return;
    }
    g_graphics->SetCurrentScene((Graphics::ISceneInstance*)scene);
}

// FUNCTION: 0x004028F0
AddInsManager* EclipseGame::GetAddInManager()
{
    return &g_addInsManager;
}

// FUNCTION: 0x00402900
OnlineFeatures* EclipseGame::GetOnlineFeatures()
{
    return &g_onlineFeatures;
}

// FUNCTION: 0x00402CB0
bool EclipseGame::ShutdownUtilities()
{
    if (g_services != 0) {
        delete g_services;
        g_services = 0;
    }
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
    if (old != level) {
        if (!str4.empty()) {
            ReleaseSourceByName(L"PATCH_TEXTURES:");
            ReleaseSourceByName(L"TEXTURES:");
            RemoveAliasByName(L"PATCH_TEXTURES");
            RemoveAliasByName(L"TEXTURES");
        }
        this->level = level;
        switch (level) {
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
        CClientExoApp* app = g_clientExoApp;
        if (app != 0) {
            ModuleResourceManager* mrm = app->moduleResourceManager;
            if (mrm != 0)
                mrm->SwitchTextureQuality(old, level);
        }
        GetAddInManager()->SetTextureQualitySources(level);
    }
}

// FUNCTION: 0x004031F0
void EclipseGame::Shutdown()
{
    OnlineFeatures* f = GetOnlineFeatures();
    f->LoadOrCreateProfile();
    RequestExit(s_exitCode);
    Multithreading::ThreadManager::Get()->RequestShutdown();
}

// FUNCTION: 0x00403220
bool EclipseGame::InitializeOnlineFeatures()
{
    return GetOnlineFeatures()->Initialize(const_cast<char*>(OnlineFeatures::GetLocaleLanguageCode()));
}

// FUNCTION: 0x00403E30
void EclipseGame::Restart(bool restart)
{
    this->unk1E0 = 1;
    g_clientExoApp->AutosaveAndWaitForLoading();
    this->unk1E0 = 0;
    this->unk1BC = restart;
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

// FUNCTION: 0x004044F0
bool EclipseGame::ShutdownSystems()
{
    g_clientExoApp->SendShutdownTelemetry();
    LogShutdown(0x766, 0x16, L"Shutdown - Start");
    field25b = 1;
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
    if (!ShutdownWorldDatabase()) {
        LogShutdown(0x78e, 0, L"Shutdown of world database system failed");
        failed = true;
    }

    LogShutdown(0x793, 0x16, L"Shutdown - GUI");
    if (!ShutdownGUI()) {
        LogShutdown(0x797, 0, L"Shutdown of GUI system failed");
        failed = true;
    }

    LogShutdown(0x79c, 0x16, L"Shutdown - Console");
    if (!ShutdownConsole()) {
        LogShutdown(0x7a0, 0, L"Shutdown of graphics system failed");
        failed = true;
    }

    LogShutdown(0x7a5, 0x16, L"Shutdown - Input");
    if (!ShutdownInput()) {
        LogShutdown(0x7a9, 0, L"Shutdown of input system failed");
        failed = true;
    }

    ReleaseRimNamed(L"globalvfx.rim");
    ReleaseRimNamed(L"guiglobal.rim");
    ReleaseRimNamed(L"designerscripts.rim");
    ReleaseRimNamed(L"global.rim");

    LogShutdown(0x7b6, 0x16, L"Shutdown - Graphics");
    if (!ShutdownGraphics()) {
        LogShutdown(0x7ba, 0, L"Shutdown of graphics system failed");
        failed = true;
    }

    LogShutdown(0x7bf, 0x16, L"Shutdown - Sound");
    if (!ShutdownSound()) {
        LogShutdown(0x7c3, 0, L"Shutdown of sound system failed");
        failed = true;
    }
    if (!ShutdownFacialAnimation())
        failed = true;

    LogShutdown(0x7d0, 0x16, L"Shutdown - Physics");
    if (!ShutdownPhysics()) {
        LogShutdown(0x7d4, 0, L"Shutdown of Physics systems failed");
        failed = true;
    }

    GetAddInManager()->ReleaseAllResources();
    FUN_0042EBD0();
    LogShutdown(0x7e1, 0x16, L"Shutdown - Online Features");
    GetOnlineFeatures()->Shutdown();
    LogShutdown(0x7e6, 0x16, L"Shutdown - Resource Manager");
    if (!ShutdownResourceManager()) {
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
void EclipseGame::ProcessCommandLineOption(ECBase::ECString* key, ECBase::ECString* value, bool applyDirs)
{
    if (key->EqualsNoCase(L"cwd") == 1) {
        if (applyDirs) SetCurrentDirectoryW(value->c_str());
    } else if (key->EqualsNoCase(L"writedir") == 1) {
        if (applyDirs) strD4 = *value;
    } else if (key->EqualsNoCase(L"autologin") == 1) {
        strF0 = *value;
        f1E8 = 0;
    } else if (key->EqualsNoCase(L"width") == 1) {
        unk210 = ((ECBase::ECString*)value)->WideToLong();
    } else if (key->EqualsNoCase(L"height") == 1) {
        unk214 = ((ECBase::ECString*)value)->WideToLong();
    } else if (key->EqualsNoCase(L"singlecore") == 1) {
        field1F4 = 1;
    } else if (key->EqualsNoCase(L"autoload") == 1) {
        f1E8 = 0;
        g_clientExoApp->unk204 = 0;
        unk19C = 1;
    } else if (key->EqualsNoCase(L"prcreboot")) {
        if (g_clientExoApp != 0) {
            g_clientExoApp->unk204 = 0;
            unk19C = 3;
            GetOnlineFeatures()->SetPrcRebootFlag(1);
        }
    } else if (key->EqualsNoCase(L"capturemovie") == 1) {
        f259 = 1;
        ECBase::ECString path;
        path = (ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(L"LOGS")) + *value) + static_cast<const ECBase::ECString&>("\\");
        ECFileAccess::CreateDirectory(path, true);
        Renderer::SetFlag_0xC1E8B7(1);
        g_graphics->SetScreenshotSequence(path);
        f250 = 1;
        static_cast<Console::Console*>(Console::Console::Get())->SetDisabled(true);
        unk254 = 30.0f;
        f20a = 1;
        FacialAnimation::FacialAnimationManager* fam = FacialAnimation::FacialAnimationManager::Get();
        fam->SetIgnoreVoicePosition(1);
        f258 = 1;
        g_shadowRangeOverrideSq = 1500.0f;
        g_captureMovie = 1;
        SpeedTree::s_lodNearDistanceSq = 4.611686018427388e18f;
        SpeedTree::s_lodFarDistanceSq = 4.611686018427388e18f;
        f209 = 1;
    } else if (key->EqualsNoCase(L"greenscreen") == 1) {
        f199 = 1;
    } else if (key->EqualsNoCase(L"runcutscene") == 1) {
        ECBase::ECString copy(*value);
        if (copy.Find(L".cut", 0) == -1) copy.append(L".cut");
        str144 = copy;
        f251 = 1;
    } else if (key->EqualsNoCase(L"cutscenestage") == 1) {
        ECBase::ECString copy(*value);
        str160 = copy;
    } else if (key->EqualsNoCase(L"enabledeveloperconsole") == 1) {
        f270 = 1;
    }
}

// FUNCTION: 0x00405000
void EclipseGame::PauseWhileChunksPending()
{
    bool bVar1 = false;
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        CCArea* area = module->CurrentArea();
        if (area != 0 && area->chunkManager_658 != 0) {
            bVar1 = area->chunkManager_658->HasPendingRooms();
        }
    }
    g_areaChunkQueueEmpty = !bVar1;
    if (bVar1) {
        CClientExoApp* app = g_clientExoApp;
        if (app->pausedFlag.Get() == 0) {
            app->SetPaused(1, 0);
            this->unk20b = true;
        }
    } else {
        bool wasPaused = this->unk20b;
        if (wasPaused == true) {
            g_clientExoApp->SetPaused(0, 0);
            this->unk20b = !wasPaused;
        }
    }
}

// FUNCTION: 0x00406E10
EclipseGame::~EclipseGame()
{
    CClientExoApp::DestroyInstance();
    Eclipse::DestroyGraphics();
}

// FUNCTION: 0x00407E30
void EclipseGame::ProcessCommandLine(ECBase::ECString* commandLine, bool applyDirs)
{
    unsigned end = commandLine->size();
    unsigned p = 0;
    do {
        __pragma(inline_depth(0)) p = commandLine->find(L'-', p);
        __pragma(inline_depth(255)) if (p == 0xffffffff) return;
        {
            ECBase::ECString key;
            ECBase::ECString value;
            ++p;
            while (p != end) {
                if (!iswalnum(CommandLineCharAt(commandLine, p))) {
                    if (p != end && CommandLineCharAt(commandLine, p) == L'=') {
                        ++p;
                        while (p != end && !(CommandLineCharAt(commandLine, p) == L'-')) {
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
Graphics::ISceneInstance* EclipseGame::CreateScene(bool createGuiScene, bool arg2)
{
    Graphics::ISceneInstance* scene = g_graphics->CreateScene();
    void* sceneValue = scene;
    if (createGuiScene || !mainScene) {
        Graphics::ICamera* camera = new GraphicsStructures::SceneCamera(
            &static_cast<const ECBase::ECString&>(L"SceneCamera"), true, 0);
        scene->SetCamera(camera, true, true);
        if (arg2)
            camera->CreateGuiScene();
        else
            camera->SetScene(static_cast<Graphics::ISceneInstance*>(guiScene));
        camera->SetFieldOfView(1.25f);
        camera->SetNearFar(0.15000000596046448f, g_cameraFarClipDistance);
        SetCameraViewport(camera, g_graphics);
    } else {
        scene->SetCamera(mainScene->GetCamera(), false, true);
    }
    scenes.push_back(sceneValue);
    return scene;
}

// FUNCTION: 0x0040F000
void EclipseGame::SetUpFileAliases()
{
    ECBase::ECString userDir;
    ECBase::ECString voLang;
    ECBase::ECString unusedStr;

    userDir.Assign(L".\\");
    if (strD4.size() == 0) {
        wchar_t folderPath[MAX_PATH];
        if (SHGetFolderPathW(0, CSIDL_PERSONAL, 0, 0, folderPath) == S_OK) {
            userDir.Assign(folderPath);
            if (CharAtClamped(userDir, userDir.size() - 1) != L'\\') {
                userDir.append(L"\\");
            }
        }
    } else {
        if (CharAtClamped(strD4, strD4.size() - 1) != L'\\') {
            strD4.append(L"\\");
        }
        if (ECFileAccess::CreateDirectory(strD4, true)) {
            userDir = strD4;
        }
    }

    str20.Assign(L".\\");
    wchar_t cwdBuf[MAX_PATH];
    if (_wgetcwd(cwdBuf, MAX_PATH) != 0) {
        ECBase::ECString cwdStr(cwdBuf);
        ECBase::ECString modPath = cwdStr + L"\\modules";
        ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
        if (!ECFileAccess::FindAllFiles(&modPath, &files, false)) {
            int pos = (int)cwdStr.rfind(L'\\');
            if (pos >= 0) {
                cwdStr = cwdStr.Left(pos + 1);
                modPath = cwdStr + L"modules";
                if (ECFileAccess::FindAllFiles(&modPath, &files, false)) {
                    str20 = cwdStr;
                }
            }
        }
    }

    ECBase::ECString installedCode = ReadInstalledCode();
    ECBase::ECString localeName = CodeToLocaleName(installedCode);

    bool bothEmpty = false;
    if (*g_ClientOptions->attr118.GetValueAddress() == L"" &&
        *g_ClientOptions->attr140.GetValueAddress() == L"") {
        bothEmpty = true;
    }

    userDir = userDir + L"BioWare\\Dragon Age\\";

    if (voLanguage == "") {
        ECBase::ECString voDir = str20 + L"packages\\core\\audio\\vo";
        ECBase::ECString wantedVo(*g_ClientOptions->attr140.GetValueAddress());
        ECBase::ECDynArray<ECBase::ECString> voFallbacks(0);
        if (localeName.size() != 0) {
            voFallbacks.push_back(localeName);
        }
        voFallbacks.push_back(L"en-us");
        if (!FindLanguageEntry(voDir, L"VO Language", wantedVo, voFallbacks, voLang)) {
            if (voLang.size() != 0) {
                g_ClientOptions->attr140.Set(voLang);
                g_ClientOptions->SaveToDragonAgeIni();
            } else if (!Stub::ReturnFalse() && EngineServices::Get() != 0) {
                ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\ECWinApp.cpp", 0x88d, 0,
                           L"Could not find a valid folder for the VO language setting %s (as specified in DragonAge.ini) in path %s",
                           g_ClientOptions->attr140.GetValueAddress()->c_str(), voDir.c_str());
            }
        }
    } else {
        voLang = voLanguage;
    }

    ECBase::ECString foundTlk;
    ECBase::ECString tlkDir = str20 + L"packages\\core\\data\\talktables";
    ECBase::ECString wantedTlk = (L"core_" + *g_ClientOptions->attr118.GetValueAddress()) + L".tlk";
    ECBase::ECDynArray<ECBase::ECString> tlkFallbacks(0);
    if (localeName.size() != 0) {
        tlkFallbacks.push_back((L"core_" + localeName) + L".tlk");
    }
    tlkFallbacks.push_back(L"core_en-us.tlk");
    if (!FindLanguageEntry(tlkDir, L"Locale Language (Talk Tables)", wantedTlk, tlkFallbacks, foundTlk)) {
        if (foundTlk.size() != 0) {
            foundTlk = foundTlk.CheckedSubstring(5, -1);
            foundTlk = foundTlk.CheckedSubstring(0, foundTlk.find_first_of(L"_.", 0));
            g_ClientOptions->attr118.Set(foundTlk);
            g_ClientOptions->SaveToDragonAgeIni();
        } else if (!Stub::ReturnFalse() && EngineServices::Get() != 0) {
            ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\ECWinApp.cpp", 0x8b3, 0,
                       L"Could not find a valid file for the Locale language (Talk Tables) setting %s (as specified in DragonAge.ini) in path %s",
                       g_ClientOptions->attr118.GetValueAddress()->c_str(), tlkDir.c_str());
        }
    }

    if (bothEmpty) {
        CClientOptions* opts = g_ClientOptions;
        if (*opts->attr118.GetValueAddress() != opts->attr140.GetValueAddress()) {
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

// FUNCTION: 0x00410F00
void EclipseGame::RemoveQueuedSceneObjects()
{
    int count = vec1F8.size();
    for (int i = 0; i < count; ++i) {
        GraphicsStructures::Object*& slot = vec1F8[i];
        Eclipse::IGraphicsInternal* graphics = g_graphics;
        GraphicsStructures::Object* object = slot;
        graphics->GetCurrentScene()->RemoveObject(object, false);
        delete object;
    }
    vec1F8.Clear(false);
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
    if (unk254 != 0.0f) {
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
