// The original translation unit of the object 0x00401F30..0x00413660, functions in exe order (tools/tu_restore.py).
// tools/tu_map.py ends it at 0x00412E20, but operator<<(long) 0x00410F90 and operator>>(int &) 0x004110F0 sit inside
// it, and their first callers in the exe are IntToText 0x00413220 and TextToInt 0x00413170 (the next ones are at
// 0x004EAC33 and 0x0073B0A0): COMDATs are emitted with the first object that uses them.

#include <new>
#include <cstddef>
#include <cstring>
#include <algorithm>
#include <functional>
#include <utility>
#include <vector>
#include <map>
#include <list>
#include <hash_map>
#include "Multithreading/Task.h"
#include "Messages/IObservable.h"
#include "gfx/GThreads.h"
#include "gfx/GImage.h"
#include "SmartData/IAttribute.h"
#include <string>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include "Core/ListQueue.h"
#include "Math/VectorUA4f.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "ECFileAccess/Aliases.h"
#include <limits>
#include "EclipseGame.h"
#include "Multithreading/ScopedLock.h"
#include "ECFileAccess/DirectoryEntry.h"
__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(0)
{
}
#include "LocString.h"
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
#include "Eclipse/IGraphicsInternal.h"
#include "ECResMan/ResMan.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Graphics.h"
#include "GraphicsStructures/SceneCamera.h"
#include "InputMapper.h"
#include "Language.h"
#include "ModuleResourceManager.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/ThreadManager.h"
#include "OnlineFeatures.h"
#include "Physics/PhysicsManager.h"
#include "SoundManager.h"
#include "IGUISystem.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "GUI/GUIScene.h"
#include "ECInput/RawInputWin32.h"

bool IsLogSuppressed();

#include "WorldDatabase.h"
#include "UpdateSplashScreenTask.h"
#include "Resources.h"
#include "CTlkTable.h"
#include "MapWithDescriptor.h"
#include "HashMapUIntToString.h"
#include <math.h>
#include "ECResMan.h"
#include <sstream>

bool g_splashScreenActive = true;

unsigned char g_removeQueuedSceneObjectsEnabled = 1;

float g_framesPerSecond = 100.0f;

float g_soundCpuUsage = 100.0f;

const wchar_t *Resources::s_coreRimNames[4] = {L"global.rim", L"designerscripts.rim", L"guiglobal.rim",
                                               L"globalvfx.rim"};

int Resources::s_coreRimTags[4] = {5, 5, 2, 12};

unsigned Resources::s_coreRimCount = 4;

#include <direct.h>
#include <shlobj.h>
#include <wctype.h>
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

AddInsManager g_addInsManager;

OnlineFeatures g_onlineFeatures;

extern EngineServices *g_services;

CClientOptions *g_ClientOptions;

extern const double DAT_00ADE210;

extern const float g_cameraFarClipDistance = 4000.0f;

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

int EclipseGame::s_exitCode;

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

template <> inline __declspec(noinline) int SmartData::Attribute<int, SmartData::NoMemberLookup>::Get() const throw()
{
    return value;
}

static __forceinline bool GetGraphicsOption(SmartData::Attribute<bool> &option)
{
    return option.Get();
}

#include <windows.h>
#include <string.h>
#include "NameSlot.h"
#include "Multithreading/Mutex.h"
#include "BuildVersion.h"
#include "RandomGenerator.h"
#include "ECResMan/ResourceSource.h"

void ProfileLoadTag(int);

#include <stddef.h>

namespace
{
typedef Resources StdLayoutClass0;

typedef char StdOffset0_resource[offsetof(StdLayoutClass0, resource) == 0x0 ? 1 : -1];

} // namespace

using ECBase::ECString;

#include "Eclipse/UpdateTask.h"
#include "Graphics/ISceneInstance.h"
#include "Eclipse/IPlatform.h"
#include "Graphics/GraphicsDriver.h"
#include "CVirtualMachineCommands.h"
#include "ScriptCommand.h"
#include "CVirtualMachineCmdImplementer.h"
#include "CScriptEvent.h"
#include "CScriptLocation.h"
#include "Command.h"
#include "CResGFF.h"
#include "CGameEffect.h"
#include "CommandPool.h"
#include "CSCommandHandler.h"
#include "AIMaster.h"
#include "CGameObject.h"
#include "CCObject.h"

void operator delete(void *p) throw();

class CNetLayer;

extern CClientExoApp *g_clientExoApp;

#include "VMCommandHandler.h"
#include "CDataArrays.h"

extern CTlkTable *g_tlkTable;

extern const bool DAT_00AF1110;

static __forceinline void GetText(CTlkTable *table, int id, ECBase::ECString *out)
{
    table->tlkFlag = DAT_00AF1110;
    table->GetString(id, out, 0);
}

__forceinline ECBase::ECString LookupText(int id)
{
    ECBase::ECString tmp;
    g_tlkTable->tlkFlag = DAT_00AF1110;
    g_tlkTable->GetString(id, static_cast<ECBase::ECString *>(&tmp), 0);
    return tmp;
}

#include "Messages/MessageObserver.h"
#include "SmartData/SmartObject.h"

namespace Messages
{
class Message;

class MessageReceiver;

bool Send(Message *message, MessageReceiver *receiver);

} // namespace Messages

#include "SmartData/TokenManager.h"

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

extern const float g_cameraFarClipDistance;

#include "SmartData/Attribute.h"
#include "SmartData/MapMemberIteratorImpl.h"

unsigned int __cdecl Crc32Wide(const void *data, int length);

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *> AttrMap;

typedef SmartData::Attribute<AttrMap, SmartData::NamedMemberLookup> NamedAttribute;

namespace SmartData
{
class NullAttribute;

extern NullAttribute g_nullAttribute;

} // namespace SmartData

#include <wchar.h>
#undef RemoveDirectory
#undef DeleteFile
#undef CopyFile

template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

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

#include "ECResMan/DirectorySource.h"
#include "ECResMan/ErfSource.h"
#include "ECResMan/RIMSource.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "OfferManager.h"
#include "GdaStore.h"
#include "CRules.h"
#include "CSAreaList.h"

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) void std::list<void *>::push_back(void *const &);

extern CRules *g_rules;

static __forceinline void CopyOrientation(Quaternion &out, const Quaternion &orientation)
{
    out.x = orientation.x;
    out.y = orientation.y;
    out.z = orientation.z;
    out.w = orientation.w;
}

static __forceinline void AddNamedSource(const ECBase::ECString &name, unsigned flag, int priority, void *skip, int p6)
{
    ECResMan::Manager()->AddSource(&name, flag, priority, skip, 0, p6, 0);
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

// FUNCTION: 0x00401DB0 IGUISystem::StaticClassIdPtr

// FUNCTION: 0x00401E10 IGUISystem::GetClassInfo

// FUNCTION: 0x00401E20 IGUISystem::~IGUISystem

// FUNCTION: 0x00401E40 IGUISystem::SceneIdByName

// FUNCTION: 0x00401E50 IGUISystem::`scalar deleting destructor'

// FUNCTION: 0x00401E90 LocString::operator=

// The splash task InitializeGraphics starts (0x0040E8CE).
// FUNCTION: 0x00401ED0
int UpdateSplashScreenTask::Execute(float dt)
{
    this->splash->Slot5();
    while (g_splashScreenActive != 0)
    {
        Multithreading::ThreadManager *tm = (Multithreading::ThreadManager *)Multithreading::ThreadManager::Get();
        if (tm->IsShuttingDown())
        {
            break;
        }
        this->splash->Slot6();
    }
    this->splash->Slot7();
    delete (Multithreading::Task *)this;
    return 3;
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

// From src/Input/0x00402C30_Input_DeviceStates_Get.cpp
// FUNCTION: 0x00402C30
void *Input::DeviceStates::Get()
{
    static Input::DeviceStates s_instance;
    return &s_instance;
}

// the device passed by value into an inline helper: the new expression's result
// and the value InsertAt takes by address share one stack slot (0x0087DC50; a
// named local or a converted temporary gets a second slot)

// The game accessor of this unit: a source function of its own (/O2 makes the call a jmp; no linker thunk under
// /INCREMENTAL:NO). The address library still names it after its target (EclipseGame::Get), so its 85 callers call
// EclipseGame::Get until it has a name of its own.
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

static __forceinline void LoadCoreRimByRef(const ECBase::ECString &name)
{
    ECResMan::Manager()->LoadRim(const_cast<ECBase::ECString *>(&name), true, 0, 0, 0x186a4, -1, -1);
}

static __forceinline int GetCoreRimLoadStateByRef(const ECBase::ECString &name)
{
    return ECResMan::Manager()->GetRimLoadState(const_cast<ECBase::ECString *>(&name));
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
            LoadCoreRimByRef(Resources::s_coreRimNames[i]);
            ProfileLoadTag(Resources::s_coreRimTags[i]);
            i++;
        } while (i < Resources::s_coreRimCount);
    }
}

// From src/Resources/0x004021C0_Resources_AreCoreRimFilesLoaded.cpp
// FUNCTION: 0x004021C0
bool Resources::AreCoreRimFilesLoaded()
{
    int state;
    bool result = true;
    unsigned i;
    for (i = 0; i < s_coreRimCount; i++)
    {
        const wchar_t *nm = s_coreRimNames[i];
        state = GetCoreRimLoadStateByRef(nm);
        if (state == 1)
        {
            result = false;
            break;
        }
    }
    return result;
}

// FUNCTION: 0x00402270
ECBase::ECString Language::ReadInstalledCode()
{
    ECBase::ECString result;
    HKEY key;
    DWORD len = 0x100;
    DWORD type = 1;
    wchar_t value[256];
    if (RegOpenKeyExW((HKEY)0x80000002, L"SOFTWARE\\BioWare\\Dragon Age", 0, 1, &key) == 0)
    {
        LONG q = RegQueryValueExW(key, L"Language", 0, &type, (LPBYTE)value, &len);
        RegCloseKey(key);
        if (q == 0 && len - 1 <= 0xff)
        {
            result.Assign(value);
        }
    }
    return result;
}

// FUNCTION: 0x00402390
ECString Language::CodeToLocaleName(const ECString &languageCode)
{
    ECString result;
    ECString &code = const_cast<ECString &>(languageCode);
    if (code.EqualsNoCase(L"en"))
        result = "en-us";
    else if (code.EqualsNoCase(L"fr"))
        result = "fr-fr";
    else if (code.EqualsNoCase(L"de"))
        result = "de-de";
    else if (code.EqualsNoCase(L"it"))
        result = "it-it";
    else if (code.EqualsNoCase(L"es"))
        result = "es-es";
    else if (code.EqualsNoCase(L"cz"))
        result = "cs-cz";
    else if (code.EqualsNoCase(L"hu"))
        result = "hu-hu";
    else if (code.EqualsNoCase(L"pl"))
        result = "pl-pl";
    else if (code.EqualsNoCase(L"ru"))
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

// From src/App/0x00402790_Eclipse_UpdateTask_GetName.cpp
// FUNCTION: 0x00402790
const wchar_t *Eclipse::UpdateTask::GetName()
{
    return L"RenderTask";
}

Eclipse::UpdateTask *CreateUpdateTaskForVtable()
{
    return new Eclipse::UpdateTask;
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

// FUNCTION: 0x004027F0
bool EclipseGame::LaunchDebugServer()
{
    ECBase::ECString args;
    ECBase::ECString path(L"utils/DebugServer.exe");
    static_cast<EngineServices *>(EngineServices::Get())->LaunchProcess(path, args, false);
    return true;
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

// From src/Messaging/0x00402A90_Messages_MessageObserver_RegisterClass.cpp
// FUNCTION: 0x00402A90
void Messages::MessageObserver::RegisterClass()
{
    SmartData::MessageObserverClassInfo();
}

// From src/Data/0x00402B30_SmartData_SmartObject_RegisterClass.cpp
// Inlines StaticClassInfo() and the guarded link in
// MessageObserver::RegisterClass (0x00402A90).
// FUNCTION: 0x00402B30
void SmartData::SmartObject::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        MessageObserverClassInfo();
    }
}

Messages::ClassInfo IGUISystem::s_classInfo = {-1, 0};

// From src/GUI/0x00402B90_IGUISystem_Clone.cpp
// FUNCTION: 0x00402B90
SmartData::SmartObject *IGUISystem::Clone()
{
    return new IGUISystem();
}

// FUNCTION: 0x00402C10
void IGUISystem::RegisterClass()
{
    int *p = (int *)StaticClassIdPtr();
    if (*p == -1)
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

// From src/Data/0x00403500_SmartData_IAttribute_GetMemberName.cpp
// FUNCTION: 0x00403500
void *SmartData::IAttribute::GetMemberName(unsigned int key)
{
    return &g_emptyString;
}

// FUNCTION: 0x00403510 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x004039F0 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x00403A50 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetNumber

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

// FUNCTION: 0x00404260
bool EclipseGame::InitializeSound()
{
    if (!g_ClientOptions->soundDisabled.Get())
    {
        void *h = platform->vf10();
        bool b = g_ClientOptions->useStereoSound.Get();
        if (SoundManager::Get()->Initialize(false, b, h))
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
    delete (Multithreading::Task *)this;
    return 3;
}

Eclipse::ShutdownTask *CreateShutdownTaskForVerification()
{
    return new Eclipse::ShutdownTask();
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

// FUNCTION: 0x00406000 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::GetMemberId

// The directory listing's cursor step (FindLanguageEntry 0x00409EA0 below).
// FUNCTION: 0x00406030
template <>
inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext(
    Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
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

// The table's member iterator (CreateMemberIterator 0x00407290 below constructs it).
// FUNCTION: 0x004067F0 SmartData::MapMemberIteratorImpl<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>>::MoveNext
// FUNCTION: 0x00406800 SmartData::MapMemberIteratorImpl<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>>::GetKey
// FUNCTION: 0x00406840 SmartData::MapMemberIteratorImpl<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>>::GetValue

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
void *SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup>::CreateMemberIterator()
{
    typedef ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > Map;
    typedef MapMemberIteratorImpl<Map> Iter;
    Iter *it = (Iter *)::operator new(0x14);
    if (it != 0)
    {
        it->MapMemberIteratorImpl<Map>::MapMemberIteratorImpl();
        _ReadWriteBarrier();
        it->map = (Map *)((char *)this + 0xc);
        it->it.owner = 0;
        it->it.node = 0;
        it->valid = false;
        _ReadWriteBarrier();
        char *m = *(char *volatile *)&it->map;
        if (*(int *)(m + 0xc) == 0)
        {
            it->valid = false;
            return it;
        }
        MapMemberNode *first = **(MapMemberNode ***)(m + 8);
        it->it.owner = (MapMemberTable *)(m + 4);
        it->it.node = first;
        it->valid = true;
        return it;
    }
    return 0;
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
void *SmartData::NamedMemberLookup<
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

// FUNCTION: 0x00407D90
GImage::GImage(const GImage &other) : GImageBase(other)
{
}

// Copies of the GImage copy constructors and vector deleting destructor emitted
// in this Bucket B /EHsc unit (linked before libgfx.lib's non-/EHsc GImage.cpp).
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

// FUNCTION: 0x00408240
void *SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup>::FindMember(unsigned int id)
{
    return NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > >::
        FindMember(GetValueAddress(), id);
}

// FUNCTION: 0x00408260
void *SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup>::GetMemberName(unsigned int key)
{
    return NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > >::
        GetMemberName(GetValueAddress(), key);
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

// The table's copy routine, out of line under the _Hash copy constructor (SetFromText 0x00413590 below).
// FUNCTION: 0x0040ABF0 stdext::_Hash<stdext::_Hmap_traits<unsigned int,SmartData::IAttribute*>>::_Copy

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
    EngineServices::CreateServices(this);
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

    Language *language = reinterpret_cast<Language *>(this);
    ECBase::ECString installedCode = language->ReadInstalledCode();
    ECBase::ECString localeName = language->CodeToLocaleName(installedCode);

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
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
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
        Multithreading::ThreadManager::Get()->RequestShutdown();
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

// FUNCTION: 0x00412E20
unsigned char HashMapUIntToString::TryInsert(unsigned int *key, const ECBase::ECString &text)
{
    return insert(value_type(*key, text)).second;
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
    if (reinterpret_cast<Multithreading::ThreadManager *>(Multithreading::ThreadManager::Get())->IsShuttingDown())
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

// The member table's insert: its one caller is AddMember 0x00413370 below.
// FUNCTION: 0x00413100 ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>::Insert
template <class K, class V, class P> void __cdecl ECBase::ECHashMap<K, V, P>::Insert(K key, V value)
{
    if (!this->empty())
    {
        if (this->find(key) != this->end())
            return;
    }
    this->insert(std::pair<K, V>(key, value));
}

// String::TextToInt, String::IntToText and Attribute<int>'s text sit in this object after
// EclipseGame::Update (the wstringstream members they call, 0x00405E10..0x00412D80, are
// emitted with this object's code). GetText's register allocation needs IntToText's body
// in the same unit.
// The member table attribute's out-of-line members and Attribute<int>'s text, in the order the exe has them at the end
// of this object (the vftables of NullGUISystem 0x00ADDF3C and Attribute<int> 0x00ADE4D0 are emitted here).
// FUNCTION: 0x00413370
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                          SmartData::NamedMemberLookup>::AddMember(unsigned int key, void *member)
{
    GetValueAddress()->Insert(key, static_cast<IAttribute *>(member));
    NotifyObservers();
}

// FUNCTION: 0x004133A0
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                          SmartData::NamedMemberLookup>::SetMemberName(void *name, unsigned int key)
{
    unsigned int k = key;
    static_cast<HashMapUIntToString &>(NamedMemberLookup::s_memberNames)
        .TryInsert(&k, *static_cast<ECBase::ECString *>(name));
}

// FUNCTION: 0x004133C0
template <>
inline __declspec(noinline) void SmartData::Attribute<int, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    int value = Get();
    String::TextToInt(*static_cast<const ECBase::ECString *>(text), &value);
    Set(value);
}

// FUNCTION: 0x00413400
template <>
inline __declspec(noinline) void *SmartData::Attribute<int, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    int value = Get();
    String::IntToText(&value, (ECBase::ECString *)out);
    return out;
}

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
    MembersFromString(void *, ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > *out)
{
    ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > members;
    // Copy the table contents and preserve the destination map's defaults.
    out->Base::operator=(members);
}

// FUNCTION: 0x00413550
void *SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup>::Set(void *input)
{
    const ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > &members =
        *static_cast<const ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > *>(input);
    if (value != members)
    {
        value.Base::operator=(members);
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x00413590
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                          SmartData::NamedMemberLookup>::SetFromText(void *text)
{
    ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > members(*GetValueAddress());
    MembersFromString(text, &members);
    Set(&members);
}

// FUNCTION: 0x00413630
void SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                          SmartData::NamedMemberLookup>::RemoveMember(unsigned int key)
{
    unsigned int memberId = key;
    GetValueAddress()->erase(memberId);
    NotifyObservers();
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

// FUNCTION: 0x00401D80 SmartData::IAttribute::~IAttribute
