// The original translation unit of the object 0x00407E00..0x00412E20 (tools/tu_map.py), functions in exe order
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

extern bool g_splashScreenActive;

#include <direct.h>
#include <shlobj.h>
#include <wctype.h>
#undef CreateDirectory

extern EclipseGame *g_eclipseGame;

extern double DAT_00c1d0a8;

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

extern AddInsManager g_addInsManager;

extern OnlineFeatures g_onlineFeatures;

extern EngineServices *g_services;

extern CClientOptions *g_ClientOptions;

extern std::vector<ECBase::ECString> g_resourceSourceSkipNames;

extern const double DAT_00ADE210;

extern const float g_cameraFarClipDistance = 4000.0f;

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

extern unsigned char g_eclipseStartupFlag;

extern unsigned char g_removeQueuedSceneObjectsEnabled;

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
#include "ECBase/ECString.h"
#include "ECBase/ECList.h"
#include <wchar.h>
#undef RemoveDirectory
#undef DeleteFile
#undef CopyFile

template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::push_back(
    const ECFileAccess::DirectoryEntry &);

namespace ECFileAccess
{
bool DeleteFile(const ECBase::ECString &path) throw();

bool RemoveDirectory(const ECBase::ECString *path);

bool CopyFile(const ECBase::ECString &source, const ECBase::ECString &destination, bool failIfExists);

bool CreateDirectory(const ECBase::ECString &path, bool recursive);

bool FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern, ECBase::ECList<DirectoryEntry> &files,
               bool sort);

bool FindAllFiles(const ECBase::ECString *path, ECBase::ECList<DirectoryEntry> *files, bool sort);

bool DeleteTree(const ECBase::ECString &path, bool a, bool b, bool c, bool d);

} // namespace ECFileAccess

static __forceinline const wchar_t &LastPathCharacter(const ECBase::ECString &path)
{
    unsigned int length = path.size();
    unsigned int index = length - 1;
    if (index <= length)
    {
        return path.c_str()[index];
    }
    return path.c_str()[length];
}

#include "Eclipse/UpdateTask.h"
#include "Graphics/ISceneInstance.h"
#include <vector>
#include "ECResMan/DirectorySource.h"
#include "ECResMan/ErfSource.h"
#include "ECResMan/RIMSource.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "OfferManager.h"
#include "GdaStore.h"
#include "CRules.h"
#include "CSAreaList.h"

extern CRules *g_rules;

static __forceinline void CopyOrientation(Quaternion &out, const Quaternion &orientation)
{
    out.x = orientation.x;
    out.y = orientation.y;
    out.z = orientation.z;
    out.w = orientation.w;
}

extern std::vector<ECBase::ECString> g_resourceSourceSkipNames;

extern CClientOptions *g_ClientOptions;

static __forceinline void AddNamedSource(const ECBase::ECString &name, unsigned flag, int priority, void *skip, int p6)
{
    ECResMan::Manager()->AddSource(&name, flag, priority, skip, 0, p6, 0);
}

#include "Eclipse/IPlatform.h"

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
                        __pragma(inline_depth(0)) value = value.Trim(L" \t");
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

// FUNCTION: 0x00409EA0
bool __stdcall ECFileAccess::FindLanguageEntry(const ECBase::ECString *path, void *unused, ECBase::ECString *wanted,
                                               ECBase::ECDynArray<ECBase::ECString> *fallbacks, ECBase::ECString *out)
{
    ECBase::ECList<DirectoryEntry> files((DirectoryEntry()));
    if (FindAllFiles(path, &files, false))
    {
        ECBase::ECList<DirectoryEntry>::Cursor it;
        DirectoryEntry current;
        current = *files.front(&it);
        while (it.second)
        {
            if (current.name.EqualsNoCase(*wanted))
            {
                *out = current.name;
                return true;
            }
            current = *files.GetNext(&it);
        }

        for (unsigned i = 0; i < fallbacks->size(); ++i)
        {
            current = *files.front(&it);
            while (it.second)
            {
                if (current.name.EqualsNoCase((*fallbacks)[i]))
                {
                    *out = current.name;
                    return false;
                }
                current = *files.GetNext(&it);
            }
        }

        current = *files.front(&it);
        *out = current.name;
        return false;
    }

    *out = g_emptyString;
    return false;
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

Eclipse::UpdateTask *CreateUpdateTaskForVtable();

// FUNCTION: 0x0040AFE0
void EclipseGame::CreateScenes()
{
    Graphics::ISceneInstance *s = CreateScene(true, true);
    mainScene = s;
    s->SetName(L"MainScene");
    Graphics::ICamera *g = static_cast<Graphics::ICamera *>(mainScene->GetCamera());
    guiScene = g->GetScene();
    static_cast<Graphics::ISceneInstance *>(guiScene)->SetName(L"GUIScene");
    g_graphics->SetCurrentScene(mainScene);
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
      exitCodeField(ResetTimers(*this, s_infinity, s_infinity)), platform(platform), exitRequested(0),
      applyGammaPending(1), strD4(), strF0(), str10C(), startupScript(), str144(), str160(), str17C(), unk198(0),
      f199(0), pendingStartupAction(0), str1A0(), restartRequested(0), str1C4(), autosavingForRestart(0), unk1E4(0),
      f1E8(1), unk1EC(0), rendererReloadPending(0), consoleActive(0), isInitialized(0), unk1F1(0), singleCore(0),
      vec1F8(0), f208(0), f20a(0), pausedForPendingChunks(0), unk20C(0), unk20E(0), unk20F(0), screenWidth(0),
      screenHeight(0), voLanguage(L""), locale(L""), f250(0), f251(0), captureFrameRate(0.0f), f258(0), f259(0),
      unk25A(0), shutdownStarted(0), frameCount(0), f270(0)
{
    reinterpret_cast<bool(__fastcall *)(EclipseGame *)>(
        static_cast<bool(__cdecl *)()>(&EngineServices::CreateServices))(this);
    InitDebugHooks();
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

// FUNCTION: 0x0040DFF0
bool __fastcall ECResMan::SetUpSources(EclipseGame *game)
{
    g_resourceSourceSkipNames.push_back(L"toolset");
    g_resourceSourceSkipNames.push_back(L"resmetrics");
    ECResMan::Manager()->RegisterSourceMaker(0, (void *)DirectorySource::CreateLoose);
    ECResMan::Manager()->RegisterSourceMaker(3, (void *)ErfSource::Create);
    ECResMan::Manager()->RegisterSourceMaker(1, (void *)DirectorySource::CreateTree);
    ECResMan::Manager()->RegisterSourceMaker(2, (void *)RIMSource::Create);
    void *skip = &g_resourceSourceSkipNames;
    AddNamedSource(L"AUDIO_SOUND:", 1, 0x186a8, skip, 0);
    AddNamedSource(L"AUDIO_VO:", 1, 0x186a6, skip, 0);
    AddNamedSource(L"DATA:", 1, 0x186a5, skip, 0);
    AddNamedSource(L"WRITE_DATA:", 1, 0x4e27, skip, 1);
    AddNamedSource(L"ENV:", 0, 0x186a2, 0, 0);
    if (g_ClientOptions)
        game->SetTextureQuality(g_ClientOptions->texturePack.Get());
    else
        game->SetTextureQuality(1);
    AddNamedSource(L"PATCH:", 1, 100000, skip, 1);
    AddNamedSource(L"WRITE_PATCH:", 1, 0x4e25, skip, 1);
    AddNamedSource(L"OVERRIDE:", 1, 1, 0, 1);
    AddNamedSource(L"WRITE_OVERRIDE:", 1, 0, 0, 1);
    ECBase::ECString loc(*g_ClientOptions->attr118.GetValueAddress());
    AddNamedSource(ECBase::operator+(L"LOCALE:", loc) + L"\\", 1, 0x186a1, 0, 0);
    AddNamedSource(ECBase::operator+(L"WRITE_LOCALE:", loc) + L"\\", 1, 0x4e26, 0, 0);
    return true;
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
        static_cast<Eclipse::IGraphicsInternal *const volatile &>(g_graphics)->SetIgnoreVoicePosition(uVar3);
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
            static_cast<Eclipse::IGraphicsInternal *const volatile &>(g_graphics)->SetFlag_BF7B74(d410);
            d410 = GetGraphicsOption(opts->debugOptions.enableFullPixelShaders);
            static_cast<Eclipse::IGraphicsInternal *const volatile &>(g_graphics)->SetSimplePixelShaders(!d410);
            if (GetGraphicsOption(opts->debugOptions.enableAdaptiveLod))
            {
                EC::ChunkManager::SetGlobalFlags(1);
            }
            else
            {
                EC::ChunkManager::ClearGlobalFlags(1);
            }
            d410 = GetGraphicsOption(opts->enableFrameBufferEffects);
            static_cast<Eclipse::IGraphicsInternal *const volatile &>(g_graphics)->SetFrameEffectsEnabled(d410);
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

    typedef bool (EclipseGame::*FindLanguageEntryMemFn)(const ECBase::ECString &, const ECBase::ECString &,
                                                        ECBase::ECString &, ECBase::ECDynArray<ECBase::ECString> &,
                                                        ECBase::ECString &);

    ECBase::ECString installedCode = reinterpret_cast<Language *>(this)->ReadInstalledCode();
    ECBase::ECString localeName = reinterpret_cast<Language *>(this)->CodeToLocaleName(installedCode);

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
        if (!(this->*AsEclipseGameMethod<FindLanguageEntryMemFn>(&ECFileAccess::FindLanguageEntry))(
                voDir, L"VO Language", wantedVo, voFallbacks, voLang))
        {
            if (voLang.size() != 0)
            {
                g_ClientOptions->attr140.Set(voLang);
                g_ClientOptions->SaveToDragonAgeIni();
            }
            else if (!IsLogSuppressed() && EngineServices::Get() != 0)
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
    if (!(this->*AsEclipseGameMethod<FindLanguageEntryMemFn>(&ECFileAccess::FindLanguageEntry))(
            tlkDir, L"Locale Language (Talk Tables)", wantedTlk, tlkFallbacks, foundTlk))
    {
        if (foundTlk.size() != 0)
        {
            foundTlk = foundTlk.CheckedSubstring(5, -1);
            foundTlk = foundTlk.CheckedSubstring(0, foundTlk.find_first_of(L"_.", 0));
            g_ClientOptions->attr118.Set(foundTlk);
            g_ClientOptions->SaveToDragonAgeIni();
        }
        else if (!IsLogSuppressed() && EngineServices::Get() != 0)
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

// From src/App/0x00410BF0_Eclipse_InitializeTask_Execute.cpp
// FUNCTION: 0x00410BF0
int Eclipse::InitializeTask::Execute(float dt)
{
    int result;
    if (EclipseGame::Get()->Initialize() == true)
    {
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\ECWinApp.cpp", 0xc69, 0x16,
                       L"Initialize - Initialization Complete");
        Multithreading::Task *task = new Eclipse::UpdateTask();
        reinterpret_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->QueueTask(task, 0);
        EclipseGame *game = EclipseGame::Get();
        game->platform->ShowMainWindow();
        EclipseGame::Get()->isInitialized = 1;
        result = 3;
    }
    else
    {
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log((ECLog *)EngineServices::GetLog(), L".\\ECWinApp.cpp", 0xc75, 0,
                       L"Failed to Initialize Eclipse");
        reinterpret_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->RequestShutdown();
        result = 5;
    }
    delete (Multithreading::Task *)this;
    return result;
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

// FUNCTION: 0x00411280
MapWithDescriptor::MapWithDescriptor(LocString d)
{
    descriptor = d;
}

// FUNCTION: 0x00411340
MapWithDescriptor::~MapWithDescriptor()
{
}
