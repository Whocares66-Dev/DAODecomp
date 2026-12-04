// The original translation unit of the object 0x00402B30..0x00402CB0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "SmartData/SmartObject.h"
#include "SmartData/TokenManager.h"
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

extern MapWithDescriptor DAT_00c1d0b0;

extern MapWithDescriptor DAT_00c1d0e8;

extern MapWithDescriptor DAT_00c1d120;

extern MapWithDescriptor DAT_00c1d158;

extern MapWithDescriptor DAT_00c1d2b8;

extern MapWithDescriptor DAT_00c1d2f0;

extern MapWithDescriptor DAT_00c1d328;

extern MapWithDescriptor DAT_00c1d360;

extern Eclipse::IGraphicsInternal *g_graphics;

extern AddInsManager g_addInsManager;

extern OnlineFeatures g_onlineFeatures;

extern EngineServices *g_services;

extern CClientOptions *g_ClientOptions;

extern std::vector<ECBase::ECString> g_resourceSourceSkipNames;

extern const double DAT_00ADE210;

extern const float g_cameraFarClipDistance;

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

#include "IGUISystem.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/MessageObserver.h"

Messages::ClassInfo IGUISystem::s_classInfo = {-1, 0};

// From src/GUI/0x00402B90_IGUISystem_Clone.cpp
// FUNCTION: 0x00402B90
SmartData::SmartObject *IGUISystem::Clone()
{
    return new IGUISystem();
}

#include "GUI/GUIScene.h"
#include "FilteredGroupedItemView.h"

// FUNCTION: 0x00402C10
void IGUISystem::RegisterClass()
{
    int *p = (int *)StaticClassIdPtr();
    if (*p == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// Input::DeviceStates' source file: the event list and the raw input devices
// (DeviceStates.h).
#include <string.h>
#include "ECInput/RawInputWin32.h"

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
