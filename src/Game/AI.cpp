// The original translation unit of the object 0x007C4970..0x007C4C30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include "PCH/GamePCH.h"
#include "AI.h"
#include "CCCreature.h"
#include "GameModes.h"
#include "CameraControllerExplore.h"
#include "GameModeController.h"
#include "CClientExoApp.h"
#include "EffectMatcherVector.h"
#include "CCObject.h"
#include "CCArea.h"
#include "CCModule.h"
#include "Gff4/BlockRef.h"
#include "EffectsHolder.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "EffectList.h"
#include "CGameEffect.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "EffectsManager.h"
#include "MovementPath.h"
#include <stddef.h>

namespace
{
typedef EffectsHolder StdLayoutClass0;

typedef char StdOffset0_notify[offsetof(StdLayoutClass0, notify) == 0x4 ? 1 : -1];

typedef char StdOffset0_immediate[offsetof(StdLayoutClass0, immediate) == 0x5 ? 1 : -1];

} // namespace

#include "PCH/AudioPCH.h"
#include <math.h>
#include "SoundManager.h"

namespace Audio
{
float __stdcall VolumeSliderToDecibels(float slider);

}

extern const float DAT_00AE7110;

namespace Audio
{
unsigned char __cdecl ShouldPlayMovementSound(CCCreature *creature);

}

#include "Graphics/IRenderableNode.h"
#include "Graphics/IBaseObject.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Math/VectorUA4f.h"
#include "ECBase/ECString.h"
#include <windows.h>
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include "AnimBaseWield.h"
#include "EffectGUIInfo.h"
#include "Ability.h"
#include "EC/ChunkManager.h"
#include "Math/Vector4f.h"
#include "SubActions.h"
#include "CAppearance.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "TintBlock.h"
#include <xmmintrin.h>

class CCParty;

#include "PCH/AppPCH.h"
#include "dao_vc8_intrin.h"
#include <new>
#include "CClientOptions.h"

bool IsLogSuppressed();

#include "SetClientOptionMessage.h"
#include "SmartData/SmartObject.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageObserver.h"
#include "SmartData/MemberIterator.h"
#include "Input.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "RestoreDefaultsMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/TokenManager.h"
#include "EclipseGame.h"
#include "Graphics/IMoviePlayer.h"
#include "Eclipse/IGraphicsInternal.h"
#include "CommitOptionsMessage.h"
#include "OnlineFeatures.h"
#include "IniFile.h"
#include "AIMaster.h"
#include "CScriptEvent.h"
#include "Journal.h"
#include "WorldDatabase.h"
#include "Renderer/ShadowMaps.h"
#include "Renderer/FrameBufferEffects.h"
#include "ECLog.h"
#include "EngineServices.h"
#include "Graphics/ExternalDeviceCaps.h"
#include <algorithm>

inline IniFile::~IniFile()
{
    Clear();
}

extern Eclipse::IGraphicsInternal *g_graphics;

extern CClientOptions *g_ClientOptions;

extern CClientOptions *g_ClientOptionsSaved;

extern CClientOptions *g_ClientOptionsDefaults;

inline Messages::Private::MessageHandler::MessageHandler()
{
}

template <>
inline Messages::Private::MemberFunctionMessageHandler<CClientOptions, SetClientOptionMessage,
                                                       &CClientOptions::HandleMessage>::MemberFunctionMessageHandler()
{
    // The handler stores the function word and receiver adjustment together.
    typedef bool (CClientOptions::*Handler)(const SetClientOptionMessage &);
    *reinterpret_cast<Handler *>(&handlerFn) = &CClientOptions::HandleMessage_SetClientOptionMessage;
}

namespace Renderer
{
void __cdecl SetMultisampleRequest(int level);

}

extern bool g_useVSync;

static __forceinline bool IsDifferent(const ECBase::ECString &value, const ECBase::ECString &other)
{
    return const_cast<ECBase::ECString &>(value) != const_cast<ECBase::ECString *>(&other);
}

static __forceinline SmartData::IAttribute *FindOptionMember(SmartData::IAttribute *attribute, unsigned int id)
{
    return static_cast<SmartData::IAttribute *>(attribute->CallVirtualSlot0(id));
}

static __forceinline SmartData::IAttribute *TabAttribute(SmartData::SmartObject *tab)
{
    // The tab array contains live SmartObjects. IAttribute is their second base
    // at +0x1C.
    return reinterpret_cast<SmartData::IAttribute *>(reinterpret_cast<char *>(tab) + 0x1c);
}

#include "Messages/DataStream.h"
#include <limits>
#include "Input/DeviceStates.h"
#include "TexManager/TextureManager.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/NullGUISystem.h"
#include "Eclipse/PlatformWin32.h"
#include "Eclipse/InitializeTask.h"
#include "Eclipse/ShutdownTask.h"
#include "ECFileAccess/FileAccess.h"
#include "ECStack.h"
#include "MusicController.h"
#include "AddInsManager.h"
#include "Animation/AnimationManager.h"
#include "CNetLayer.h"
#include "Console/Console.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECResMan/ResMan.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "Graphics.h"
#include "GraphicsStructures/SceneCamera.h"
#include "InputMapper.h"
#include "Language.h"
#include "ModuleResourceManager.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafeDeleteQueue.h"
#include "Multithreading/ThreadManager.h"
#include "Physics/PhysicsManager.h"
#include "UpdateSplashScreenTask.h"
#include "Resources.h"
#include "CTlkTable.h"
#include "LocString.h"
#include "MapWithDescriptor.h"
#include "ECResMan.h"

extern bool g_splashScreenActive;

#include <direct.h>
#include <shlobj.h>
#include <wctype.h>
#undef CreateDirectory

extern EclipseGame *g_eclipseGame;

extern double DAT_00c1d0a8;

extern AddInsManager g_addInsManager;

extern OnlineFeatures g_onlineFeatures;

extern EngineServices *g_services;

extern ECBase::ECDynArray<ECBase::ECString> g_resourceSourceSkipNames;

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

#include "DebugOptions.h"
#include "WStringMap.h"

template <class T>
static __forceinline void InitOption(SmartData::SmartObject &obj, SmartData::Attribute<T> &attr, T value,
                                     const char *name)
{
    *attr.GetValueAddress() = value;
    obj.AddNamedMember(name, &attr);
}

#ifdef CreateDirectory
#undef CreateDirectory
#endif

template <>
Graphics::DisplayModeEntry ECBase::ECDynArray<Graphics::DisplayModeEntry>::s_default = Graphics::DisplayModeEntry();

namespace SmartData
{
template <>
bool operator== <ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification>(
    const Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> &a,
    const Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> &b);

}

namespace ECBase
{
template <>
__forceinline void ECDynArrayResizeDefault(
    std::vector<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

template <>
inline __declspec(noinline) void ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString> >::Resize(unsigned int count)
{
    this->resize(count, SmartData::Attribute<ECBase::ECString>());
}

template __declspec(noinline) void std::vector<ECBase::ECDynArray<ECBase::ECString> >::resize(size_type n);

template <class T, class V>
static __forceinline void RegisterOption(CClientOptions *options, unsigned int group, SmartData::Attribute<T> &option,
                                         V value, const char *name)
{
    *option.GetValueAddress() = value;
    options->tabs[group]->AddNamedMember(name, &option);
    options->v874[group].push_back(name);
}

static __forceinline void RegisterStringOption(CClientOptions *options, unsigned int group,
                                               SmartData::Attribute<ECBase::ECString> &option, const wchar_t *value,
                                               const char *name)
{
    option.GetValueAddress()->Assign(value);
    options->tabs[group]->AddNamedMember(name, &option);
    options->v874[group].push_back(name);
}

static __forceinline const wchar_t &PathCharacter(const ECBase::ECString &path, unsigned index)
{
    return index <= path.size() ? path[index] : path[path.size()];
}

static __forceinline void RegisterGroupTab(CClientOptions &options, int group)
{
    options.tabs[group] = new SmartData::SmartObject();
    options.AddNamedMember(CClientOptions::s_groupNames[group], options.tabs[group]);
}

template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &value) throw() : InternalStorage<int>(value)
{
}

template <>
inline __declspec(noinline) SmartData::Attribute<bool>::Attribute(const bool &value) throw()
    : InternalStorage<bool>(value)
{
}

template <> inline __declspec(noinline) bool *SmartData::Attribute<bool>::GetValueAddress()
{
    return &value;
}

template <> inline __declspec(noinline) int *SmartData::Attribute<int>::GetValueAddress()
{
    return &value;
}

template <>
inline __declspec(noinline) SmartData::Attribute<float>::Attribute(const float &value) throw()
    : InternalStorage<float>(value)
{
}

namespace Lod
{
// FUNCTION: 0x007C4970
unsigned char IsModelLevelAtMost2OrNull(CCObject *object)
{
    if (object && object->GetModelLodLevel() > 2)
        return 0;
    return 1;
}

// FUNCTION: 0x007C4990
unsigned char IsModelLevelAtMost2(void *object)
{
    return static_cast<CCObject *>(object)->GetModelLodLevel() <= 2;
}

} // namespace Lod

// FUNCTION: 0x007C49B0
int __cdecl AI::AdjustAILevelForBand(void *creature, int baseLevel)
{
    int level = baseLevel;
    CCCreature *c = static_cast<CCCreature *>(creature);
    int r = c->IsDead();
    if (r == 0)
    {
        int s = static_cast<SEffectsHolder *>(c)->GetModelLodLevel();
        switch (s)
        {
        case 0:
            level = level + 2;
            break;
        case 2:
            level = level + 1;
            break;
        }
    }
    else
    {
        level = level - 1;
    }
    int u = ((level <= 0) - 1) & level;
    if (u >= 4)
    {
        u = 4;
    }
    return u;
}

// FUNCTION: 0x007C4A10
float __cdecl GameModes::DistanceToFocus2D(void *position)
{
    float result = 0.0f;
    if (g_clientExoApp != 0)
    {
        GameModeController *gm = g_clientExoApp->gameModeController;
        if (gm != 0)
        {
            CameraControllerExplore *cam = gm->cameraController;
            if (cam != 0)
            {
                result = Math::Vector4f::Distance2D(static_cast<const Math::Vector4f *>(position),
                                                    &reinterpret_cast<const Math::Vector4f &>(cam->GetFocus()));
            }
        }
    }
    return result;
}

// From src/Game/0x007C4A60_EffectsHolder_ShouldStartEffectVisual.cpp
// FUNCTION: 0x007C4A60
unsigned char __cdecl EffectsHolder::ShouldStartEffectVisual(void *effect, void *target)
{
    if (static_cast<CGameEffect *>(effect)->durationType == 1)
    {
        int r = static_cast<SEffectsHolder *>(target)->GetModelLodLevel();
        if (r > 2)
        {
            return 0;
        }
    }
    return 1;
}

// From src/Audio/0x007C4A80_Audio_ShouldPlayMovementSound.cpp
// FUNCTION: 0x007C4A80
unsigned char __cdecl Audio::ShouldPlayMovementSound(CCCreature *creature)
{
    int iVar1;

    if (creature->movementSoundMaterial == 0xd0ed12a || creature->movementSoundMaterial == -0x31f5ac98)
    {
        iVar1 = static_cast<SEffectsHolder *>(creature)->GetModelLodLevel();
        if (iVar1 == 3)
        {
            if (g_clientExoApp == 0 || (g_clientExoApp->GetGameMode() != 5 && g_clientExoApp->GetGameMode() != 4))
            {
                return 0;
            }
        }
    }
    return 1;
}

// From src/Game/0x007C4AE0_IsObjectNearCameraFocus.cpp
// FUNCTION: 0x007C4AE0
bool __cdecl IsObjectNearCameraFocus(CCObject *obj)
{
    bool result = false;
    if (obj->visible == result)
    {
        goto done;
    }
    if (obj->GetCreature() != 0 && obj->GetCreature()->modelOnScreen == result)
    {
        goto done;
    }
    {
        CCArea *area = g_clientExoApp->GetControlledCreatureArea();
        if (area != 0 && area->chunkManager_658 != 0)
        {
            struct FocusPoint
            {
                float x, y, z, w;
            } v;
            *(__m128 *)&v = area->chunkManager_658->streamPoint.v;
            float d = Math::Vector4f::DistanceSquaredXY((float *)&v, &obj->position.x);
            result = d < 2500.0f;
        }
    }
done:
    return result;
}

__declspec(align(16)) struct AlignedVec4
{
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x007C4B80
bool MovementPath::IsGoalFarFromCameraFocus(void *movementPath)
{
    MovementPath *p = (MovementPath *)movementPath;
    if (p->parameters->modelLodLevel > 2)
    {
        AlignedVec4 pos;
        pos.x = p->goalPosition.x;
        pos.y = p->goalPosition.y;
        pos.z = p->goalPosition.z;
        float d = GameModes::DistanceToFocus2D(&pos);
        if (d > 29.0)
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x007C4BD0
int CClientOptions::GetCorpseLimit()
{
    int iVar2 = 0;
    int v = g_ClientOptions->graphicsDetailLevel.Get();
    switch (v)
    {
    case 0:
        iVar2 = 5;
        break;
    case 1:
        iVar2 = 10;
        break;
    case 2:
        iVar2 = 15;
        break;
    case 3:
        iVar2 = 20;
        break;
    }
    return iVar2;
}
