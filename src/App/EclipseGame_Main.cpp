// The original translation unit of the object 0x00401F30..0x00413660, functions in exe order (tools/tu_restore.py).
// tools/tu_map.py ends it at 0x00412E20, but operator<<(long) 0x00410F90 and operator>>(int &) 0x004110F0 sit inside
// it, and their first callers in the exe are IntToText 0x00413220 and TextToInt 0x00413170 (the next ones are at
// 0x004EAC33 and 0x0073B0A0): COMDATs are emitted with the first object that uses them.

#include <new>
#include "Diagnostics.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include <cstddef>
#include <cstring>
#include <algorithm>
#include <functional>
#include <utility>
#include <vector>
#include <map>
#include <list>
#include <hash_map>
#include <xstring>
#include <limits>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include "Core/ListQueue.h"
#include "Math/VectorUA4f.h"
#include "EclipseGame.h"
#include "Multithreading/ScopedLock.h"
#include "ECFileAccess/Directory.h"
#include "Multithreading/Task.h"
#define LOCSTRING_DTOR
#define LOCSTRING_ASSIGN
#include "LocString.h"
#include "Messages/IObservable.h"
#include "Messages/Observable.h"
#include "gfx/GThreads.h"
#include "gfx/GImage.h"
#include "gfx/GMatrix2D.h"
#include "SmartData/IAttribute.h"
#include "IGUISystem.h"
#include "GUI/NullGUISystem.h"
#include "UpdateSplashScreenTask.h"
#include "Eclipse/InitializeTask.h"
#include "Eclipse/UpdateTask.h"
#include "Eclipse/ShutdownTask.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "ECFileAccess/Aliases.h"
#include "Input/DeviceStates.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "TexManager/TextureManager.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Eclipse/PlatformWin32.h"
#include "ECFileAccess/FileAccess.h"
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
#include "Eclipse/IGraphicsInternal.h"
#include "ECResMan/ResMan.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Graphics.h"
#include "GraphicsStructures/SceneCamera.h"
#include "InputMapper.h"
#include "ModuleResourceManager.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/ThreadManager.h"
#include "OnlineFeatures.h"
#include "Physics/PhysicsManager.h"
#include "SoundManager.h"
#include "Messages/MessageReceiver.h"
#include "GUI/GUIScene.h"
#include "WorldDatabase.h"
#include "Resources.h"
#include "CTlkTable.h"
#include "MapWithDescriptor.h"
#include "ECBase/ECHashMap.h"
#include "Gff4/FlatFile.h"
#include <math.h>
#include "ECResMan.h"
#include "MessageRegistry.h"
#include <direct.h>
#include <shlobj.h>
#include <wctype.h>
#include <windows.h>
#include <string.h>
#include "Multithreading/Mutex.h"
#include "ECResMan/ResourceSource.h"
#include <stddef.h>
#include "Graphics/ISceneInstance.h"
#include "Eclipse/IPlatform.h"
#include "Graphics/GraphicsDriver.h"
#include "Messages/MessageObserver.h"
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/MapMemberIteratorImpl.h"
#include <wchar.h>
#include "ECResMan/DirectorySource.h"
#include "ECResMan/ErfSource.h"
#include "ECResMan/RIMSource.h"
#include "Renderer/ClearColor.h"
#include <sstream>

inline LocString::~LocString()
{
}

bool g_splashScreenActive = true;

unsigned char g_removeQueuedSceneObjectsEnabled = 1;

float g_framesPerSecond = 100.0f;

float g_soundCpuUsage = 100.0f;

const wchar_t *Resources::s_coreRimNames[4] = {L"global.rim", L"designerscripts.rim", L"guiglobal.rim",
                                               L"globalvfx.rim"};

int Resources::s_coreRimTags[4] = {5, 5, 2, 12};

unsigned Resources::s_coreRimCount = 4;

#undef CreateDirectory

EclipseGame *g_eclipseGame;

float EclipseGame::s_infinity = std::numeric_limits<float>::infinity();

double DAT_00c1d0a8 = std::numeric_limits<double>::infinity();

MapWithDescriptor DAT_00c1d0b0((LocString()));

MapWithDescriptor DAT_00c1d120((LocString()));

MapWithDescriptor DAT_00c1d158((LocString()));

MapWithDescriptor DAT_00c1d0e8((LocString()));

ECBase::ECDynArray<ECBase::ECString> g_resourceSourceSkipNames(0);

ECBase::ECDynArray<unsigned int> DAT_00c1d1a4(0);

extern Eclipse::IGraphicsInternal *g_graphics;

extern AddInsManager g_addInsManager;

extern EngineServices *g_services;

CClientOptions *g_ClientOptions;

extern const double DAT_00ADE210 = 0.0;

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

void FUN_0042EBD0();

static inline const wchar_t &CharAtClamped(const ECBase::ECString &s, unsigned int idx)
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

static inline wchar_t CommandLineCharAt(const ECBase::ECString *s, unsigned p)
{
    if (p <= s->GetLength())
        return s->textref()[p];
    return 0;
}

static inline void SetCameraViewport(Graphics::ICamera *camera, Eclipse::IGraphicsInternal *graphics)
{
    camera->SetViewport(0, 0, graphics->vf40(), graphics->GetFrequency());
}

static inline void AddTextureSource(const ECBase::ECString &name, int priority, int flags)
{
    ECResMan::Manager()->AddSource(&name, 1, priority, &g_resourceSourceSkipNames, 0, flags, 0);
}

static __forceinline void LogShutdown(int line, unsigned short level, const wchar_t *message)
{
    if (!IsLogSuppressed() && EngineServices::Get())
        ECLog::Log(EngineServices::GetLog(), L".\\ECWinApp.cpp", line, level, message);
}

extern ECBase::ECString g_emptyString;

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

static inline void SetLogDirectory(const ECBase::ECString &logs)
{
    const ECBase::ECString &path = ECFileAccess::Aliases::Get()->Find(logs);
    EngineServices::GetLog()->SetLogFolder(path);
}

static inline void SetGameLogFile(const ECBase::ECString &name)
{
    EngineServices::GetLog()->SetLogFile(&name, 4, 65000);
}

unsigned char g_eclipseStartupFlag;

int EclipseGame::s_exitCode;

namespace Console
{
const wchar_t *__cdecl ExecuteFile(const wchar_t *args);

}

static inline void AssignCommandText(ECBase::ECString &target, const ECBase::ECString &source)
{
    target = source;
}

namespace GUI
{
void InstallScaleformAllocators();

}

void SetGraphicsDetailLevel(int level);

void __cdecl SetTextureQuality(int level);

using ECBase::ECString;

void operator delete(void *p) throw();

extern CClientExoApp *g_clientExoApp;

extern CTlkTable *g_tlkTable;

extern const bool DAT_00AF1110;

static void GetText(CTlkTable *table, int id, ECBase::ECString *out)
{
    table->tlkFlag = DAT_00AF1110;
    table->GetString(id, out, 0);
}

ECBase::ECString LookupText(int id)
{
    ECBase::ECString text;
    g_tlkTable->tlkFlag = DAT_00AF1110;
    g_tlkTable->GetString(id, &text, 0);
    return text;
}

extern bool g_splashScreenActive;

extern EclipseGame *g_eclipseGame;

extern double DAT_00c1d0a8;

extern MapWithDescriptor DAT_00c1d0b0;

extern MapWithDescriptor DAT_00c1d0e8;

extern MapWithDescriptor DAT_00c1d120;

extern MapWithDescriptor DAT_00c1d158;

extern AddInsManager g_addInsManager;

extern OnlineFeatures g_onlineFeatures;

extern CClientOptions *g_ClientOptions;

#undef RemoveDirectory
#undef DeleteFile
#undef CopyFile

namespace ECFileAccess
{
bool DeleteFile(const ECBase::ECString &path) throw();

bool RemoveDirectory(const ECBase::ECString *path);

bool CopyFile(const ECBase::ECString &source, const ECBase::ECString &destination, bool failIfExists);

} // namespace ECFileAccess

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) std::pair<std::list<Graphics::ISceneInstance *>::iterator, bool>::pair();
template __declspec(noinline) void std::list<Graphics::ISceneInstance *>::push_back(Graphics::ISceneInstance *const &);

static inline void AddNamedSource(const ECBase::ECString &name, unsigned key, int priority,
                                  ECBase::ECDynArray<ECBase::ECString> *skip, int flags)
{
    ECResMan::Manager()->AddSource(&name, key, priority, skip, 0, flags, 0);
}

// IGUISystem's inline members and LocString's implicit assignment: COMDATs this object emits ahead of its own
// functions (0x00401DB0..0x00401ED0). IGUISystem::Clone (0x00402B90) and the NullGUISystem of InitializeGUI
// construct the interface inline and so emit its vftable, whose slots and deleting destructor bring the rest;
// the GUI units' copies (GUISystem's constructors unwind through ~IGUISystem) come later in the link.
// EclipseGame::RequestExit inline COMDAT emitted immediately before DirectoryEntry::DirectoryEntry (0x00401C50).
// FUNCTION: 0x00401BD0 EclipseGame::RequestExit

// DirectoryEntry's inline constructor, out of line (DirectorySource::Empty calls this copy).
// FUNCTION: 0x00401C50 ECFileAccess::DirectoryEntry::DirectoryEntry

// FUNCTION: 0x00401C70 Multithreading::Task::RunInline

// FUNCTION: 0x00401C90 LocString::~LocString

// FUNCTION: 0x00401CA0 Messages::IObservable::~IObservable

// GThreads.h's exported inline members (GEXPORT is dllexport outside the Scaleform library build).
// FUNCTION: 0x00401CE0 GAcquireInterface::`vector deleting destructor'

// FUNCTION: 0x00401D50 GEvent::`default constructor closure'

// FUNCTION: 0x00401D70 GThread::`default constructor closure'

// FUNCTION: 0x00401D80 SmartData::IAttribute::~IAttribute

// FUNCTION: 0x00401DB0 IGUISystem::StaticClassIdPtr

// FUNCTION: 0x00401E10 IGUISystem::GetClassInfo

// FUNCTION: 0x00401E20 IGUISystem::~IGUISystem

// FUNCTION: 0x00401E40 IGUISystem::SceneIdByName

// FUNCTION: 0x00401E50 IGUISystem::`scalar deleting destructor'

// FUNCTION: 0x00401E90 LocString::operator=
inline LocString &LocString::operator=(const LocString &o)
{
    resolved = o.resolved;
    stringId = o.stringId;
    text = o.text;
    tlkFlag = o.tlkFlag;
    hasText = o.hasText;
    isLiteral = o.isLiteral;
    return *this;
}

// The splash task InitializeGraphics starts (0x0040E8CE).
// FUNCTION: 0x00401ED0
int UpdateSplashScreenTask::Execute(float dt)
{
    platform->CreateSplashScreen();
    while (g_splashScreenActive != 0)
    {
        Multithreading::ThreadManager *tm = Multithreading::ThreadManager::Get();
        if (tm->IsShuttingDown())
        {
            break;
        }
        platform->PumpSplashScreenMessages();
    }
    platform->DestroySplashScreen();
    delete this;
    return 3;
}

// Placed before Pass 1 bodies so VC8 emits 0x00402C30..0x00403220 in Pass 2
// and 0x00403DD0..0x00403E30 in Pass 3, matching GOG COFF order.
// From src/Input/0x00402C30_Input_DeviceStates_Get.cpp
// FUNCTION: 0x00402C30
Input::DeviceStates *Input::DeviceStates::Get()
{
    static Input::DeviceStates s_instance;
    return &s_instance;
}

// FUNCTION: 0x00402CA0
EclipseGame *GetEclipseGame()
{
    return EclipseGame::Get();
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
void EclipseGame::LoadAddInsXml(bool skipRescan)
{
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Find(L"OPTIONS") + L"AddIns.xml";
    ECFileAccess::FileAccess fa(path, DAT_00AF0444, DAT_00AF0458, 2);

    if (fa.handle == INVALID_HANDLE_VALUE)
    {
        GetAddInManager()->CreateDefaultAddInsXml();
    }
    else
    {
        GetAddInManager()->LoadAddIns();
        if (!skipRescan)
            GetAddInManager()->ApplyChanges();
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
            ECFileAccess::Aliases::Get()->Remove(L"PATCH_TEXTURES");
            ECFileAccess::Aliases::Get()->Remove(L"TEXTURES");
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
        ECFileAccess::Aliases::Get()->Add(L"PATCH_TEXTURES",
                                          str20 + L"packages\\core\\textures\\patch_" + str4 + L"\\");
        ECFileAccess::Aliases::Get()->Add(L"TEXTURES", str20 + L"packages\\core\\textures\\" + str4 + L"\\");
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

// FUNCTION: 0x00403C70 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetValueAddress

// FUNCTION: 0x00403DD0
wchar_t ECBase::ECString::GetAt(unsigned index) const
{
    if (index <= size())
        return BaseString::operator[](index);
    return 0;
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
    return GetOnlineFeatures()->Initialize(OnlineFeatures::GetLocaleLanguageCode());
}

// FUNCTION: 0x00401F30
EclipseGame *EclipseGame::Get()
{
    return g_eclipseGame;
}

// From src/App/0x00401F40_EngineServices_CreateServices.cpp
// FUNCTION: 0x00401F40
bool __fastcall EngineServices::CreateServices(EclipseGame *)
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

// FUNCTION: 0x00402100
void EclipseGame::LoadCoreRimFiles()
{
    unsigned i = 0;
    if (Resources::s_coreRimCount > i)
    {
        do
        {
            ProfileLoadTag(Resources::s_coreRimTags[i]);
            ECResMan::Manager()->LoadRim(Resources::s_coreRimNames[i], true, 0, 0, 0x186a4, -1, -1);
            ProfileLoadTag(Resources::s_coreRimTags[i]);
            i++;
        } while (i < Resources::s_coreRimCount);
    }
}

// From src/Resources/0x004021C0_Resources_AreCoreRimFilesLoaded.cpp
// FUNCTION: 0x004021C0
bool EclipseGame::AreCoreRimFilesLoaded()
{
    int state;
    bool result = true;
    unsigned i;
    for (i = 0; i < Resources::s_coreRimCount; i++)
    {
        const wchar_t *nm = Resources::s_coreRimNames[i];
        state = ECResMan::Manager()->GetRimLoadState(nm);
        if (state == 1)
        {
            result = false;
            break;
        }
    }
    return result;
}

// FUNCTION: 0x00402270
ECBase::ECString EclipseGame::ReadInstalledCode()
{
    ECBase::ECString result;
    HKEY key;
    DWORD len = 0x100;
    DWORD type = REG_SZ;
    wchar_t value[256];
    if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, L"SOFTWARE\\BioWare\\Dragon Age", 0, KEY_QUERY_VALUE, &key) == ERROR_SUCCESS)
    {
        LONG status = RegQueryValueExW(key, L"Language", 0, &type, (LPBYTE)value, &len);
        RegCloseKey(key);
        if (status == ERROR_SUCCESS && len - 1 <= 0xff)
        {
            result.Assign(value);
        }
    }
    return result;
}

// FUNCTION: 0x00402390
ECString EclipseGame::CodeToLocaleName(const ECString &languageCode)
{
    ECString result;
    if (languageCode.EqualsNoCase(L"en"))
        result = "en-us";
    else if (languageCode.EqualsNoCase(L"fr"))
        result = "fr-fr";
    else if (languageCode.EqualsNoCase(L"de"))
        result = "de-de";
    else if (languageCode.EqualsNoCase(L"it"))
        result = "it-it";
    else if (languageCode.EqualsNoCase(L"es"))
        result = "es-es";
    else if (languageCode.EqualsNoCase(L"cz"))
        result = "cs-cz";
    else if (languageCode.EqualsNoCase(L"hu"))
        result = "hu-hu";
    else if (languageCode.EqualsNoCase(L"pl"))
        result = "pl-pl";
    else if (languageCode.EqualsNoCase(L"ru"))
        result = "ru-ru";
    return result;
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
    float fps = s_smoothedFps;
    fps = fps + frameDeltaSeconds * (1.0f / frameDeltaSeconds - fps);
    if (0.0 > fps)
    {
        s_smoothedFps = 0.0f;
        return;
    }
    s_smoothedFps = fps;
}

// FUNCTION: 0x00402690
bool EclipseGame::UpdateRenderTimer()
{
    timerB8->Update(captureFrameRate);
    float deltaSeconds = timerB8->GetDeltaSeconds();
    renderDeltaSeconds = deltaSeconds;
    g_graphics->AdvanceApplicationTime(deltaSeconds);
    Eclipse::IGraphicsInternal *gfx = g_graphics;
    gfx->SetSceneTime(timerB8->GetTotalSeconds());
    if (renderDeltaSeconds != 0.0f)
    {
        float fps = g_framesPerSecond;
        fps = fps + renderDeltaSeconds * (1.0f / renderDeltaSeconds - fps);
        if (0.0 > fps)
        {
            g_framesPerSecond = 0.0f;
        }
        else
        {
            g_framesPerSecond = fps;
        }
        float soundCpuUsage = 0.0f;
        SoundManager::Get()->GetCPUUsage(0, 0, 0, &soundCpuUsage);
        g_soundCpuUsage = soundCpuUsage;
        return true;
    }
    return false;
}

// From src/App/0x00402790_Eclipse_UpdateTask_GetName.cpp
// FUNCTION: 0x00402790
const wchar_t *Eclipse::UpdateTask::GetName()
{
    return L"RenderTask";
}

// From src/App/0x004027A0_Eclipse_InitializeTask_GetName.cpp
// FUNCTION: 0x004027A0
const wchar_t *Eclipse::InitializeTask::GetName()
{
    return L"InitializeTask";
}

// From src/App/0x004027B0_Eclipse_ShutdownTask_GetName.cpp
// FUNCTION: 0x004027B0
const wchar_t *Eclipse::ShutdownTask::GetName()
{
    return L"ShutdownTask";
}

// FUNCTION: 0x004027C0
Rect *EclipseGame::GetClientRect(Rect *out)
{
    platform->GetClientRect(out);
    return out;
}

// FUNCTION: 0x004027E0
void EclipseGame::SetDisplayMode(int width, int height, bool fullscreen)
{
    platform->SetPendingDisplayMode(width, height, fullscreen);
}

// FUNCTION: 0x004027F0
bool EclipseGame::LaunchDebugServer()
{
    ECBase::ECString args;
    ECBase::ECString path(L"utils/DebugServer.exe");
    EngineServices::Get()->LaunchProcess(path, args, false);
    return true;
}

// From src/App/0x004028A0_EclipseGame_IsInputSuspended.cpp
// FUNCTION: 0x004028A0
bool EclipseGame::IsInputSuspended()
{
    if (EngineServices::Get() != 0)
    {
        return EngineServices::Get()->GetByte_0xE4();
    }
    return false;
}

// FUNCTION: 0x004028C0
void EclipseGame::SetCurrentScene(Graphics::ISceneInstance *scene)
{
    if (scene == 0)
    {
        g_graphics->SetCurrentScene(mainScene);
        return;
    }
    g_graphics->SetCurrentScene(scene);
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

// From src/Messaging/0x00402A90_Messages_MessageObserver_RegisterClass.cpp
// FUNCTION: 0x00402A90 Messages::MessageObserver::RegisterClass

// FUNCTION: 0x00402AB0 GMatrix2D::Swap

// From src/Data/0x00402B30_SmartData_SmartObject_RegisterClass.cpp
// Inlines StaticClassInfo() and the guarded link in
// MessageObserver::RegisterClass (0x00402A90).
// FUNCTION: 0x00402B30 SmartData::SmartObject::RegisterClass

// FUNCTION: 0x00402B90
SmartData::SmartObject *IGUISystem::Clone()
{
    return new IGUISystem();
}

// FUNCTION: 0x00402C10
void IGUISystem::RegisterClass()
{
    Messages::ClassInfo *p = StaticClassIdPtr();
    if (p->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x00403260 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>,SmartData::NamedMemberLookup>::GetText

// FUNCTION: 0x00403280 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00403310 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x00403380 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x004033C0 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x00403460 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto

// FUNCTION: 0x00403480 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetText

// FUNCTION: 0x00403500 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x00403510 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004039F0 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x00403A50 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetNumber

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

    ECBase::ECString locale(*g_ClientOptions->locale.GetValueAddress());
    ReleaseSourceByName(L"LOCALE:" + locale + L"\\");
    ReleaseSourceByName(L"WRITE_LOCALE:" + locale + L"\\");

    return true;
}

// FUNCTION: 0x00404260
bool EclipseGame::InitializeSound()
{
    if (!g_ClientOptions->soundDisabled.Get())
    {
        HWND window = platform->vf10();
        bool stereo = g_ClientOptions->useStereoSound.Get();
        if (SoundManager::Get()->Initialize(false, stereo, window))
        {
            SoundManager::Get()->SyncProjects();
            bool musicDisabled = g_ClientOptions->musicSystemDisabled.Get();
            SoundManager *sound = SoundManager::Get();
            sound->music->Initialize(musicDisabled);
            bool occlusionEnabled = !g_ClientOptions->debugOptions.disableSoundOcclusion.Get();
            SoundManager::Get()->occlusionEnabled = occlusionEnabled;
            g_ClientOptions->ApplyAudioOptions();
            Graphics::IMoviePlayer *moviePlayer = g_graphics->GetMoviePlayer();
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
            ECLog::Log(EngineServices::GetLog(), L".\\ECWinApp.cpp", 0x58f, 0x16,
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
        EngineServices::GetLog()->suppressWarningPopups = 1;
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

    ReleaseRimByName(L"globalvfx.rim");
    ReleaseRimByName(L"guiglobal.rim");
    ReleaseRimByName(L"designerscripts.rim");
    ReleaseRimByName(L"global.rim");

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
        autoLoginModule = *value;
        f1E8 = 0;
    }
    else if (key->EqualsNoCase(L"width") == 1)
    {
        screenWidth = (value)->WideToLong();
    }
    else if (key->EqualsNoCase(L"height") == 1)
    {
        screenHeight = (value)->WideToLong();
    }
    else if (key->EqualsNoCase(L"singlecore") == 1)
    {
        singleCore = true;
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
        path = (ECFileAccess::Aliases::Get()->Find(L"LOGS") + *value) + "\\";
        ECFileAccess::CreateDirectory(path, true);
        Renderer::SetFlag_0xC1E8B7(1);
        g_graphics->SetScreenshotSequence(path);
        f250 = 1;
        Console::Console::Get()->SetDisabled(true);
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

// From src/App/0x00404F90_Eclipse_ShutdownTask_Execute.cpp
// FUNCTION: 0x00404F90
int Eclipse::ShutdownTask::Execute(float dt)
{
    if (D3DDriver::D3DGraphicsDriverManager::Get() != 0)
    {
        if (D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver() != 0)
        {
            D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->vfunction8();
        }
    }
    EclipseGame::Get()->ShutdownSystems();
    Multithreading::ThreadManager::Get()->RequestShutdown();
    delete this;
    return 3;
}

// FUNCTION: 0x00405000
void EclipseGame::PauseWhileChunksPending()
{
    bool hasPendingRooms = false;
    CCModule *module = g_clientExoApp->GetModule();
    if (module != 0)
    {
        CCArea *area = module->CurrentArea();
        if (area != 0 && area->chunkManager_658 != 0)
        {
            hasPendingRooms = area->chunkManager_658->HasPendingRooms();
        }
    }
    g_areaChunkQueueEmpty = !hasPendingRooms;
    if (hasPendingRooms)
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
    ECFileAccess::FileAccess *f = new ECFileAccess::FileAccess(L".\\command.ini", DAT_00AF0444, DAT_00AF0458, 2);
    ECBase::ECString text;
    ECBase::ECString key;
    ECBase::ECString value;
    unsigned nl = 0;
    unsigned pos = 0;
    if (f)
    {
        char *buf = static_cast<char *>(::operator new(f->Size() + 1));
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
                        unsigned eq = text.find_first_of(L" =", pos);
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

// FUNCTION: 0x00406000 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::GetMemberId

// FUNCTION: 0x00406030 ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext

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

// The directory listing's cursor step (FindLanguageEntry 0x00409EA0 below).
// FUNCTION: 0x004067F0 SmartData::MapMemberIteratorImpl<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>>::MoveNext
// FUNCTION: 0x00406800 SmartData::MapMemberIteratorImpl<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>>::GetKey
// FUNCTION: 0x00406840 SmartData::MapMemberIteratorImpl<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>>::GetValue

// FUNCTION: 0x004068C0
void EclipseGame::DestroyScene(Graphics::ISceneInstance *scene)
{
    bool wasCurrent = false;
    Core::ListQueue<Graphics::ISceneInstance *>::Cursor it;
    if (scene != 0)
    {
        Graphics::ISceneInstance *candidate = *scenes.GetFirst(&it);
        while (it.second)
        {
            if (candidate == scene)
            {
                Graphics::ISceneInstance *current = g_graphics->GetCurrentScene();
                if (current == candidate)
                {
                    wasCurrent = true;
                }
                scenes.erase(&it);
                if (wasCurrent)
                {
                    Graphics::ISceneInstance *top = *scenes.Top(&it);
                    g_graphics->SetCurrentScene(top);
                }
                break;
            }
            candidate = *scenes.GetNext_0xC(&it);
        }
        g_graphics->DestroyScene(scene);
    }
}

// The frame timers as the constructor resets them, before the exit code
// (0x0040DD6A..0x0040DD81).
static inline int ResetTimers(EclipseGame &game, double gameTime, double renderTime)
{
    game.frameDeltaSeconds = static_cast<float>(gameTime);
    game.renderDeltaSeconds = static_cast<float>(renderTime);
    game.timerB4 = 0;
    game.timerB8 = 0;
    return -1;
}

// Constructs game state and creates the engine, graphics, and client services.
// Placed before ~EclipseGame so Destroyer::~Destroyer is instantiated first,
// allowing ~EclipseGame (0x00406E10) and Destroy (0x00407E00) to emit in GOG order.
// FUNCTION: 0x0040DCB0
EclipseGame::EclipseGame(Eclipse::PlatformWin32 *platform)
    : level(-1), str4(), str20(), scenes(0), vec54(true), unk70(0.0f), unk74(4.0f), unk78(1.0f), unk7C(1.0f),
      unk80(0.0f), unk84(0.0f), unk88(0.0f), unk8C(1.0f), mutex90(true, 0), unkB0(60.0f),
      exitCodeField(ResetTimers(*this, s_infinity, s_infinity)), platform(platform), exitRequested(0),
      applyGammaPending(1), strD4(), autoLoginModule(), str10C(), startupScript(), str144(), str160(), str17C(),
      unk198(0), f199(0), pendingStartupAction(0), str1A0(), restartRequested(0), str1C4(), autosavingForRestart(0),
      unk1E4(0), f1E8(1), unk1EC(0), rendererReloadPending(0), consoleActive(0), isInitialized(0), unk1F1(0),
      singleCore(0), vec1F8(0), f208(0), f20a(0), pausedForPendingChunks(0), unk20C(0), unk20E(0), unk20F(0),
      screenWidth(0), screenHeight(0), voLanguage(L""), locale(L""), f250(0), f251(0), captureFrameRate(0.0f), f258(0),
      f259(0), unk25A(0), shutdownStarted(0), frameCount(0), f270(0)
{
    EngineServices::CreateServices(this);
    InitDebugHooks();
    tickCount = GetTickCount();
    Eclipse::CreateGraphics();
    CClientExoApp::CreateInstance();
}

// FUNCTION: 0x00406E10
EclipseGame::~EclipseGame()
{
    CClientExoApp::DestroyInstance();
    Eclipse::DestroyGraphics();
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

// FUNCTION: 0x00407230 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::HasMember

// FUNCTION: 0x00407290
inline void *SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup>::CreateMemberIterator()
{
    typedef ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > Map;
    typedef MapMemberIteratorImpl<Map> Iter;
    return new Iter(&this->value);
}

// FUNCTION: 0x004072F0
template <>
void *__cdecl SmartData::NamedMemberLookup<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > >::
    FindMember(ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > *members,
               unsigned int id)
{
    if (members->size() != 0 && members->find(id) != members->end())
    {
        return *members->Find(id);
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x00407350
template <>
ECBase::ECString *SmartData::NamedMemberLookup<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > >::
    GetMemberName(
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > *members,
        unsigned int id)
{
    if (s_memberNames.size() != 0 && s_memberNames.find(id) != s_memberNames.end())
    {
        return s_memberNames.Find(id);
    }
    return &g_emptyString;
}

// Copies of the GImage copy constructors and vector deleting destructor emitted
// in this Bucket B /EHsc unit (linked before libgfx.lib's non-/EHsc GImage.cpp).
// Placed with GImage(const GImage&) first so GImage(const GImageBase&) (0x00407CD0)
// emits before GImage(const GImage&) (0x00407D90) in COFF order.
// FUNCTION: 0x00407D90
GImage::GImage(const GImage &other) : GImageBase(other)
{
}

// FUNCTION: 0x00407CD0
GImage::GImage(const GImageBase &other) : GImageBase(other)
{
}

// FUNCTION: 0x00407D40 GImage::`vector deleting destructor'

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

// FUNCTION: 0x00408240
void *SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup>::FindMember(unsigned int id)
{
    return NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > >::
        FindMember(GetValueAddress(), id);
}

// FUNCTION: 0x00408260
ECBase::ECString *SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup>::GetMemberName(unsigned int key)
{
    return NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > >::
        GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00408280
template <>
ECBase::ECList<ECFileAccess::DirectoryEntry>::ECList(ECFileAccess::DirectoryEntry fallback) : defaultValue(fallback)
{
}

// FUNCTION: 0x00408320 ECBase::ECList<ECFileAccess::DirectoryEntry>::~ECList

// FUNCTION: 0x00409EA0
bool EclipseGame::FindLanguageEntry(const ECBase::ECString &path, const ECBase::ECString &label,
                                    ECBase::ECString &wanted, ECBase::ECDynArray<ECBase::ECString> &fallbacks,
                                    ECBase::ECString &out)
{
    using ECFileAccess::DirectoryEntry;
    ECBase::ECList<DirectoryEntry> files((DirectoryEntry()));
    if (ECFileAccess::FindAllFiles(&path, &files, false))
    {
        ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
        ECFileAccess::DirectoryEntry current;
        current = *files.front(&it);
        while (it.second)
        {
            if (current.name.EqualsNoCase(wanted))
            {
                out = current.name;
                return true;
            }
            current = *files.GetNext(&it);
        }

        for (unsigned i = 0; i < fallbacks.size(); ++i)
        {
            current = *files.front(&it);
            while (it.second)
            {
                if (current.name.EqualsNoCase(fallbacks[i]))
                {
                    out = current.name;
                    return false;
                }
                current = *files.GetNext(&it);
            }
        }

        current = *files.front(&it);
        out = current.name;
        return false;
    }

    out = g_emptyString;
    return false;
}

// The table's copy routine, out of line under the _Hash copy constructor (SetFromText 0x00413590 below).
// FUNCTION: 0x0040ABF0 stdext::_Hash<stdext::_Hmap_traits<unsigned int,SmartData::IAttribute*>>::_Copy

// FUNCTION: 0x0040AE60
Graphics::ISceneInstance *EclipseGame::CreateScene(bool createCamera, bool createGuiScene)
{
    Graphics::ISceneInstance *scene = g_graphics->CreateScene();
    if (createCamera || !mainScene)
    {
        Graphics::ICamera *camera = new GraphicsStructures::SceneCamera(L"SceneCamera", true, 0);
        scene->SetCamera(camera, true, true);
        if (createGuiScene)
            camera->CreateGuiScene();
        else
            camera->SetScene(guiScene);
        camera->SetFieldOfView(1.25f);
        camera->SetNearFar(0.15000000596046448f, 4000.0f);
        SetCameraViewport(camera, g_graphics);
    }
    else
    {
        scene->SetCamera(mainScene->GetCamera(), false, true);
    }
    scenes.push_back(scene);
    return scene;
}

// From src/App/0x0040DF70_EclipseGame_Create.cpp
// FUNCTION: 0x0040DF70
EclipseGame *EclipseGame::Create(Eclipse::PlatformWin32 *platform)
{
    EclipseGame *p = new EclipseGame(platform);
    g_eclipseGame = p;
    return p;
}

// FUNCTION: 0x0040DFF0
bool __fastcall ECResMan::SetUpSources(EclipseGame *game)
{
    g_resourceSourceSkipNames.push_back(L"toolset");
    g_resourceSourceSkipNames.push_back(L"resmetrics");
    ECResMan::Manager()->RegisterSourceMaker(0, DirectorySource::CreateLoose);
    ECResMan::Manager()->RegisterSourceMaker(3, ErfSource::Create);
    ECResMan::Manager()->RegisterSourceMaker(1, DirectorySource::CreateTree);
    ECResMan::Manager()->RegisterSourceMaker(2, RIMSource::Create);
    ECBase::ECDynArray<ECBase::ECString> *skip = &g_resourceSourceSkipNames;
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
    ECBase::ECString loc(*g_ClientOptions->locale.GetValueAddress());
    AddNamedSource(ECBase::operator+(L"LOCALE:", loc) + L"\\", 1, 0x186a1, 0, 0);
    AddNamedSource(ECBase::operator+(L"WRITE_LOCALE:", loc) + L"\\", 1, 0x4e26, 0, 0);
    return true;
}

// FUNCTION: 0x0040E4F0
bool EclipseGame::InitializeGraphics()
{
    GUI::InstallScaleformAllocators();
    if (platform->CreateMainWindow() == true)
    {
        g_graphics->EnableGameRendering();
        g_graphics->GetFrequency();
        g_graphics->vf40();
        g_graphics->IsFullScreen();
        bool useHAL = !EngineServices::Get()->GetByte_0xE4();
        CClientOptions *opts = g_ClientOptions;
        bool fullscreen = opts->fullScreen.Get();
        unsigned width = opts->resolutionWidth.Get();
        unsigned height = opts->resolutionHeight.Get();
        unsigned overrideWidth = screenWidth;
        if (overrideWidth > 0)
        {
            width = overrideWidth;
        }
        unsigned overrideHeight = screenHeight;
        if (overrideHeight > 0)
        {
            height = overrideHeight;
        }
        g_graphicsThreadId = Multithreading::GetCurrentThreadId();
        int detailLevel = opts->graphicsDetailLevel.Get();
        if (detailLevel < 0)
        {
            detailLevel = 0;
        }
        else if (detailLevel > 3)
        {
            detailLevel = 3;
        }
        SetGraphicsDetailLevel(detailLevel);
        ::SetTextureQuality(opts->texturePack.Get());
        bool defaultPoolTextures = opts->debugOptions.enableDefaultPoolTextures.Get();
        g_graphics->SetIgnoreVoicePosition(defaultPoolTextures);
        bool characterLightRig = opts->debugOptions.enableCharacterLightRig.Get();
        g_graphics->SetFlag_0xC7(characterLightRig);
        ECBase::ECString submissionQueue(*opts->debugOptions.defaultSubmissionQueue.GetValueAddress());
        g_graphics->SetString_0xD0(submissionQueue);
        Eclipse::IGraphicsInternal *gfx = g_graphics;
        HWND window = platform->vf10();
        bool started = gfx->StartRenderer(window, width, height, fullscreen, useHAL, 0);
        Renderer::ClearColor clearColor;
        if (unk198 != 0)
        {
            clearColor.r = 0.0f;
            clearColor.g = 0.0f;
            clearColor.b = 1.0f;
            clearColor.a = 1.0f;
            g_graphics->SetClearColor(&clearColor);
        }
        else if (f199 != 0)
        {
            clearColor.r = 0.0f;
            clearColor.g = 1.0f;
            clearColor.a = 1.0f;
            clearColor.b = 0.0f;
            g_graphics->SetClearColor(&clearColor);
        }
        if (started)
        {
            GetEclipseGame()->CreateScenes();
            D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver()->vfunction8();
            bool animationEnabled = opts->debugOptions.enableAnimation.Get();
            g_graphics->SetAnimationEnabled(animationEnabled);
            bool fullPixelShaders = opts->debugOptions.enableFullPixelShaders.Get();
            g_graphics->SetSimplePixelShaders(!fullPixelShaders);
            if (opts->debugOptions.enableAdaptiveLod.Get())
            {
                EC::ChunkManager::SetGlobalFlags(1);
            }
            else
            {
                EC::ChunkManager::ClearGlobalFlags(1);
            }
            bool frameEffectsEnabled = opts->enableFrameBufferEffects.Get();
            g_graphics->SetFrameEffectsEnabled(frameEffectsEnabled);
            bool forceTextureLimit = opts->debugOptions.forceTextureMemoryLimit.Get();
            TexManager::TextureManager::Get()->SetFlag_0xA9(forceTextureLimit, 0);
            return true;
        }
    }
    return false;
}

// Placed after InitializeGraphics so CreateScenes (0x0040AFE0) emits before
// EclipseGame::EclipseGame..SetUpSources and InitializeGraphics (0x0040E4F0) emits after.
// FUNCTION: 0x0040AFE0
void EclipseGame::CreateScenes()
{
    mainScene = CreateScene(true, true);
    mainScene->SetName(L"MainScene");
    guiScene = mainScene->GetCamera()->GetScene();
    guiScene->SetName(L"GUIScene");
    g_graphics->SetCurrentScene(mainScene);
}

// FUNCTION: 0x0040E850
bool EclipseGame::Initialize()
{
    if (unk1EC == 1)
        return false;

    UpdateSplashScreenTask *task = new UpdateSplashScreenTask(platform);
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
            int lastSeparator = cwdStr.rfind(L'\\');
            if (lastSeparator >= 0)
            {
                cwdStr = cwdStr.Left(lastSeparator + 1);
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
    if (*g_ClientOptions->locale.GetValueAddress() == L"" && *g_ClientOptions->voLanguage.GetValueAddress() == L"")
    {
        bothEmpty = true;
    }

    userDir = userDir + L"BioWare\\Dragon Age\\";

    if (voLanguage == "")
    {
        ECBase::ECString voDir = str20 + L"packages\\core\\audio\\vo";
        ECBase::ECString wantedVo(*g_ClientOptions->voLanguage.GetValueAddress());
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
                g_ClientOptions->voLanguage.Set(voLang);
                g_ClientOptions->SaveToDragonAgeIni();
            }
            else if (!IsLogSuppressed() && EngineServices::Get() != 0)
            {
                ECLog::Log(EngineServices::GetLog(), L".\\ECWinApp.cpp", 0x88d, 0,
                           L"Could not find a valid folder for the VO language setting %s (as "
                           L"specified in DragonAge.ini) in path %s",
                           g_ClientOptions->voLanguage.GetValueAddress()->c_str(), voDir.c_str());
            }
        }
    }
    else
    {
        voLang = voLanguage;
    }

    ECBase::ECString foundTlk;
    ECBase::ECString tlkDir = str20 + L"packages\\core\\data\\talktables";
    ECBase::ECString wantedTlk = (L"core_" + *g_ClientOptions->locale.GetValueAddress()) + L".tlk";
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
            g_ClientOptions->locale.Set(foundTlk);
            g_ClientOptions->SaveToDragonAgeIni();
        }
        else if (!IsLogSuppressed() && EngineServices::Get() != 0)
        {
            ECLog::Log(EngineServices::GetLog(), L".\\ECWinApp.cpp", 0x8b3, 0,
                       L"Could not find a valid file for the Locale language (Talk Tables) "
                       L"setting %s (as specified in DragonAge.ini) in path %s",
                       g_ClientOptions->locale.GetValueAddress()->c_str(), tlkDir.c_str());
        }
    }

    if (bothEmpty)
    {
        CClientOptions *opts = g_ClientOptions;
        if (*opts->locale.GetValueAddress() != opts->voLanguage.GetValueAddress())
        {
            g_ClientOptions->subtitlesLevel.Set(1);
        }
    }

    ECFileAccess::CreateDirectory(userDir + L"packages\\core\\override", true);
    ECFileAccess::CreateDirectory(userDir + L"packages\\core\\data", true);
    ECFileAccess::CreateDirectory(userDir + L"AddIns", true);
    ECFileAccess::CreateDirectory(userDir + L"Offers", true);

    ECFileAccess::Aliases::Get()->Add(L"OPTIONS", userDir + L"Settings\\");
    ECFileAccess::Aliases::Get()->Add(L"PLAYERS", userDir + L"Characters\\");
    ECFileAccess::Aliases::Get()->Add(L"LOGS", userDir + L"Logs\\");
    ECFileAccess::Aliases::Get()->Add(L"SCREENSHOTS_USER", userDir + L"Screenshots\\User\\");
    ECFileAccess::Aliases::Get()->Add(L"SCREENSHOTS_ACHIEVEMENT", userDir + L"Screenshots\\Achievements\\");
    ECFileAccess::Aliases::Get()->Add(L"SCREENSHOTS_STORY", userDir + L"Screenshots\\Story\\");
    ECFileAccess::Aliases::Get()->Add(L"SEEDEDCHARACTERS", userDir + L"Pre-release Characters\\");
    ECFileAccess::Aliases::Get()->Add(L"BUILD_ADDINS", str20 + L"AddIns\\");
    ECFileAccess::Aliases::Get()->Add(L"ADDINS", userDir + L"AddIns\\");
    ECFileAccess::Aliases::Get()->Add(L"BUILD_OFFERS", str20 + L"Offers\\");
    ECFileAccess::Aliases::Get()->Add(L"OFFERS", userDir + L"Offers\\");
    ECFileAccess::Aliases::Get()->Add(L"WRITE_OVERRIDE", userDir + L"packages\\core\\override\\");
    ECFileAccess::Aliases::Get()->Add(L"WRITE_PATCH", userDir + L"packages\\core\\patch\\");
    ECFileAccess::Aliases::Get()->Add(L"WRITE_LOCALE", userDir + L"packages\\core\\locale\\");
    ECFileAccess::Aliases::Get()->Add(L"WRITE_DATA", userDir + L"packages\\core\\data\\");
    ECFileAccess::Aliases::Get()->Add(L"WRITE_MODULES", userDir + L"modules\\");
    ECFileAccess::Aliases::Get()->Add(L"PACKAGES", str20 + L"packages\\");
    ECFileAccess::Aliases::Get()->Add(L"OVERRIDE", str20 + L"packages\\core\\override\\");
    ECFileAccess::Aliases::Get()->Add(L"PATCH", str20 + L"packages\\core\\patch\\");
    ECFileAccess::Aliases::Get()->Add(L"LOCALE", str20 + L"packages\\core\\locale\\");
    ECFileAccess::Aliases::Get()->Add(L"DATA", str20 + L"packages\\core\\data\\");
    ECFileAccess::Aliases::Get()->Add(L"TOOLSET", str20 + L"packages\\core\\toolset\\");
    ECFileAccess::Aliases::Get()->Add(L"MODULES", str20 + L"modules\\");
    ECFileAccess::Aliases::Get()->Add(L"CURSORS", str20 + L"packages\\core\\data\\cursors\\");
    ECFileAccess::Aliases::Get()->Add(L"ENV", str20 + L"packages\\core\\env\\");
    ECFileAccess::Aliases::Get()->Add(L"AUDIO_SOUND", str20 + L"packages\\core\\audio\\sound\\");
    ECFileAccess::Aliases::Get()->Add(L"AUDIO_VO", ((str20 + L"packages\\core\\audio\\vo\\") + voLang) + L"\\");
    ECFileAccess::Aliases::Get()->Add(L"CAMP_OVERRIDE", L"\\override\\");
    ECFileAccess::Aliases::Get()->Add(L"CAMP_TOOLSET", L"\\toolset\\");
    ECFileAccess::Aliases::Get()->Add(L"CAMP_DATA", L"\\data\\");
    ECFileAccess::Aliases::Get()->Add(L"CAMP_LOCALE", L"\\locale\\");
    ECFileAccess::Aliases::Get()->Add(L"CAMP_PATCH", L"\\patch\\");
    ECFileAccess::Aliases::Get()->Add(L"CAMP_AUDIO_SOUND", L"\\audio\\sound\\");
    ECFileAccess::Aliases::Get()->Add(L"CAMP_AUDIO_VO", (L"\\audio\\vo\\" + voLang) + L"\\");
    ECFileAccess::Aliases::Get()->Add(L"CHARACTERS", L"\\override\\");
    ECFileAccess::Aliases::Get()->Add(L"CAMP_ENV", L"\\env\\");
    ECFileAccess::Aliases::Get()->Add(L"ADDINS_ENV", L"\\core\\env\\");
}

// From src/App/0x00410BF0_Eclipse_InitializeTask_Execute.cpp
// FUNCTION: 0x00410BF0
int Eclipse::InitializeTask::Execute(float dt)
{
    int result;
    if (EclipseGame::Get()->Initialize() == true)
    {
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L".\\ECWinApp.cpp", 0xc69, 0x16,
                       L"Initialize - Initialization Complete");
        Multithreading::Task *task = new Eclipse::UpdateTask();
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
        EclipseGame *game = EclipseGame::Get();
        game->platform->ShowMainWindow();
        EclipseGame::Get()->isInitialized = 1;
        result = 3;
    }
    else
    {
        if (!IsLogSuppressed() && EngineServices::Get())
            ECLog::Log(EngineServices::GetLog(), L".\\ECWinApp.cpp", 0xc75, 0, L"Failed to Initialize Eclipse");
        Multithreading::ThreadManager::Get()->RequestShutdown();
        result = 5;
    }
    delete this;
    return result;
}

// FUNCTION: 0x00410D30
int EclipseGame::Run(ECBase::ECString *commandLine)
{
    ProcessCommandLine(commandLine, true);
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
    ProcessCommandLine(commandLine, false);
    ProcessCommandIni();
    Multithreading::ThreadManager *tm = Multithreading::ThreadManager::Get();
    bool useSingleCore = singleCore;
    tm->Initialize(useSingleCore);
    tm->QueueTask(new Eclipse::InitializeTask(), 0);
    tm->StartAndWait();
    tm->DrainWorkerQueues();
    tm->ResetEvent();
    tm->QueueTask(new Eclipse::ShutdownTask(), 0);
    tm->WaitEvent();
    tm->StopWorkerThreads();
    if (EngineServices::Get() != 0)
    {
        EngineServices::GetLog()->CloseLogFile();
    }
    return exitCodeField;
}

// FUNCTION: 0x00410F00
void EclipseGame::RemoveQueuedSceneObjects()
{
    int count = vec1F8.size();
    for (int i = 0; i < count; ++i)
    {
        Graphics::IBaseObject *&slot = vec1F8[i];
        Eclipse::IGraphicsInternal *graphics = g_graphics;
        Graphics::IBaseObject *object = slot;
        graphics->GetCurrentScene()->RemoveObject(object, false);
        delete object;
    }
    vec1F8.Clear(false);
}

// FUNCTION: 0x00411280 Map<int, LocString>::Map
// FUNCTION: 0x00411340 Map<int, LocString>::~Map

// FUNCTION: 0x00412E20 ECBase::ECHashMap<unsigned int,ECBase::ECString>::Insert

// FUNCTION: 0x00412EB0
bool EclipseGame::Update()
{
    if (exitRequested == 1)
    {
        return false;
    }
    OnlineFeatures *onlineFeatures = GetOnlineFeatures();
    onlineFeatures->Update();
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
    bool renderTimerAdvanced = UpdateRenderTimer();
    if (g_removeQueuedSceneObjectsEnabled == 1)
    {
        RemoveQueuedSceneObjects();
    }
    if (renderTimerAdvanced)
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
    if (renderTimerAdvanced)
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
        if (onlineFeatures->prcRebootFlag != 0 && g_clientExoApp != 0)
        {
            IGUISystem *gui = g_clientExoApp->guiSystem;
            if (gui)
                gui->ShowScene(0x31);
        }
    }
    pending.helpers.ExecuteAndDeleteAll();
    frameCount = frameCount + 1;
    return pumped == false;
quit:
    exitRequested = 1;
    return false;
}

// The member table's insert: its one caller is AddMember 0x00413370 below.
// FUNCTION: 0x00413100 ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>::InsertIfAbsent
template <class K, class V, class P> void __cdecl ECBase::ECHashMap<K, V, P>::InsertIfAbsent(K key, V value)
{
    if (!this->empty())
    {
        if (this->find(key) != this->end())
            return;
    }
    this->insert(std::pair<K, V>(key, value));
}

namespace String
{
// FUNCTION: 0x00413170
void __cdecl TextToInt(const ECBase::ECString &text, int *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// FUNCTION: 0x00413220
void __cdecl IntToText(int *value, ECBase::ECString *out)
{
    std::wstringstream stream(std::ios_base::in | std::ios_base::out);
    stream.operator<<(static_cast<long>(*value));
    out->Assign(stream.str().c_str());
}
} // namespace String

// FUNCTION: 0x00413310
int Eclipse::UpdateTask::Execute(float step)
{
    if (Multithreading::ThreadManager::Get()->IsShuttingDown())
    {
        return 4;
    }
    int result;
    if (this->flag18 == 1)
    {
        result = 4;
        delete this;
    }
    else
    {
        result = 2;
        bool updated = EclipseGame::Get()->Update();
        this->flag18 = updated ? 0 : 1;
    }
    return result;
}

// FUNCTION: 0x00413370
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                          SmartData::NamedMemberLookup>::AddMember(unsigned int key, SmartData::IAttribute *member)
{
    GetValueAddress()->InsertIfAbsent(key, member);
    NotifyObservers();
}

// FUNCTION: 0x004133A0
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                          SmartData::NamedMemberLookup>::SetMemberName(const ECBase::ECString *name, unsigned int key)
{
    unsigned int k = key;
    NamedMemberLookup::s_memberNames.Insert(k, *name);
}

// String::TextToInt, String::IntToText and Attribute<int>'s text sit in this object after
// EclipseGame::Update (the wstringstream members they call, 0x00405E10..0x00412D80, are
// emitted with this object's code). GetText's register allocation needs IntToText's body
// in the same unit.
// The member table attribute's out-of-line members and Attribute<int>'s text, in the order the exe has them at the end
// of this object (the vftables of NullGUISystem 0x00ADDF3C and Attribute<int> 0x00ADE4D0 are emitted here).
// FUNCTION: 0x004133C0 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x00413400 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto

// FUNCTION: 0x00413430
template <> ECBase::ECString SmartData::Attribute<int, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString text;
    int value = Get();
    String::IntToText(&value, &text);
    return text;
}

// FUNCTION: 0x004134C0
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                          SmartData::NamedMemberLookup>::
    MembersFromString(const ECBase::ECString *,
                      ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > *out)
{
    ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > members;
    // Copy the table contents and preserve the destination map's defaults.
    out->Base::operator=(members);
}

// FUNCTION: 0x00413550
SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                     SmartData::NamedMemberLookup> *
SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                     SmartData::NamedMemberLookup>::
    Set(const ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > &members)
{
    if (value != members)
    {
        value.Base::operator=(members);
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x00413590
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                          SmartData::NamedMemberLookup>::SetFromText(const ECBase::ECString *text)
{
    ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > members(*GetValueAddress());
    MembersFromString(text, &members);
    Set(members);
}

// FUNCTION: 0x00413630
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                          SmartData::NamedMemberLookup>::RemoveMember(unsigned int key)
{
    unsigned int memberId = key;
    GetValueAddress()->erase(memberId);
    NotifyObservers();
}

// Folded in the exe with GraphicsStructures::Object vftable slot 32 (Stub::GetByte_0x270, 0x0054F810).
// FUNCTION: 0x0054F810
bool EclipseGame::IsConsoleEnabled()
{
    return f270;
}

// FUNCTION: 0x00ACE0E0 `dynamic initializer for 'EclipseGame::s_infinity''
// FUNCTION: 0x00ACE0F0 `dynamic initializer for 'DAT_00c1d0a8''
// FUNCTION: 0x00ACE100 `dynamic initializer for 'DAT_00c1d0b0''
// FUNCTION: 0x00AD5220 `dynamic atexit destructor for 'DAT_00c1d0b0''
// FUNCTION: 0x00ACE130 `dynamic initializer for 'DAT_00c1d120''
// FUNCTION: 0x00AD5230 `dynamic atexit destructor for 'DAT_00c1d120''
// FUNCTION: 0x00ACE160 `dynamic initializer for 'DAT_00c1d158''
// FUNCTION: 0x00AD5240 `dynamic atexit destructor for 'DAT_00c1d158''
// FUNCTION: 0x00ACE190 `dynamic initializer for 'DAT_00c1d0e8''
// FUNCTION: 0x00AD5250 `dynamic atexit destructor for 'DAT_00c1d0e8''
// FUNCTION: 0x00ACE1C0 `dynamic initializer for 'g_resourceSourceSkipNames''
// FUNCTION: 0x00AD5210 `dynamic atexit destructor for 'g_resourceSourceSkipNames''
// FUNCTION: 0x00ACE1E0 `dynamic initializer for 'DAT_00c1d1a4''
// FUNCTION: 0x00AD5200 `dynamic atexit destructor for 'DAT_00c1d1a4''
// FUNCTION: 0x00ACE200 `dynamic initializer for 'ECBase::ECDynArray<ECBase::ECString>::s_default''
// FUNCTION: 0x00AD51D0 `dynamic atexit destructor for 'ECBase::ECDynArray<ECBase::ECString>::s_default''
// FUNCTION: 0x00ACE220 `dynamic initializer for 'ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::s_default''
// FUNCTION: 0x00AD51E0 `dynamic atexit destructor for 'ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::s_default''
// FUNCTION: 0x00ACE290 `dynamic initializer for 'ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::s_default''
// FUNCTION: 0x00AD51F0 `dynamic atexit destructor for 'ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::s_default''
// FUNCTION: 0x00AD51C0 `Input::DeviceStates::Get'::`2'::`dynamic atexit destructor for 's_instance''
