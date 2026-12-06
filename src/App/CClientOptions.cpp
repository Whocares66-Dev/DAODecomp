// The original translation unit of the object 0x005DD600..0x005ECA90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AppPCH.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
#include "CClientOptions.h"

bool IsLogSuppressed();

#include "SetClientOptionMessage.h"
#include "SmartData/Attribute.h"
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
#include "ECBase/ECDynArray.h"
#include "SmartData/TokenManager.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "SoundManager.h"
#include "Graphics/IMoviePlayer.h"
#include "Eclipse/IGraphicsInternal.h"
#include "CommitOptionsMessage.h"
#include "OnlineFeatures.h"
#include "IniFile.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "CCCreature.h"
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

Messages::ClassInfo CClientOptions::s_classInfo = {-1, 0};

extern Eclipse::IGraphicsInternal *g_graphics;

extern CClientOptions *g_ClientOptions;

CClientOptions *g_ClientOptionsSaved;

CClientOptions *g_ClientOptionsDefaults;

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

bool g_useVSync;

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
#include "CCArea.h"
#include "CNetLayer.h"
#include "Console/Console.h"
#include "EC/ChunkManager.h"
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
#include <math.h>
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

#include "DebugOptions.h"
#include "WStringMap.h"

template <class T>
static __forceinline void InitOption(SmartData::SmartObject &obj, SmartData::Attribute<T> &attr, T value,
                                     const char *name)
{
    *attr.GetValueAddress() = value;
    obj.AddNamedMember(name, &attr);
}

#include <windows.h>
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
} // namespace SmartData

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

// FUNCTION: 0x005DD600
void __cdecl CClientOptions::DestroyGlobals()
{
    if (g_ClientOptions != 0)
    {
        delete g_ClientOptions;
        g_ClientOptions = 0;
    }
    if (g_ClientOptionsSaved != 0)
    {
        delete g_ClientOptionsSaved;
        g_ClientOptionsSaved = 0;
    }
    if (g_ClientOptionsDefaults != 0)
    {
        delete g_ClientOptionsDefaults;
        g_ClientOptionsDefaults = 0;
    }
}

// FUNCTION: 0x005DD660
bool __cdecl CClientOptions::CompareResolutions(const std::pair<int, int> &a, const std::pair<int, int> &b)
{
    int countA = a.first;
    bool result = false;
    if (countA != 0)
    {
        int countB = b.first;
        if (countB != 0)
        {
            int ratioA = (a.second << 4) / countA;
            int ratioB = (b.second << 4) / countB;
            if (ratioB < ratioA)
            {
                result = false;
            }
            else if (ratioB > ratioA)
            {
                result = true;
            }
            else
            {
                result = countA >= countB;
            }
        }
    }
    return !result;
}

// From src/Messaging/0x005DD6D0_SetClientOptionMessage_GetType.cpp
// FUNCTION: 0x005DD6D0
void *SetClientOptionMessage::GetType()
{
    if ((SetClientOptionMessage::GetType::s_guard & 1) == 0)
    {
        SetClientOptionMessage::GetType::s_guard = SetClientOptionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x005DD710_RestoreDefaultsMessage_GetType.cpp
// FUNCTION: 0x005DD710
void *RestoreDefaultsMessage::GetType()
{
    if ((RestoreDefaultsMessage::GetType::s_guard & 1) == 0)
    {
        RestoreDefaultsMessage::GetType::s_guard = RestoreDefaultsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass.
// FUNCTION: 0x005DD750
inline __declspec(noinline) Messages::ClassInfo *CClientOptions::StaticClassInfo(){
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())}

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

// FUNCTION: 0x005DD870 ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::GetAt

// FUNCTION: 0x005DDA30
void CClientOptions::ApplyAudioOptions()
{
    SoundOptions options;
    options.soundSlider = soundFXVolume.Get();
    bool a = sFXDisabled.Get();
    options.soundOff = a;
    options.musicSlider = musicVolume.Get();
    options.musicOff = musicDisabled.Get();
    options.voiceSlider = dialogVolume.Get();
    options.voiceOff = dialogDisabled.Get();
    bool enabled = true;
    float zero = 0.0f;
    if (a != 0 || options.soundSlider <= zero)
    {
        enabled = false;
    }
    if (g_graphics->GetMoviePlayer() != 0)
    {
        static_cast<Graphics::IMoviePlayer *>(g_graphics->GetMoviePlayer())->SetSoundEnabled(enabled);
    }
    SoundManager::Get()->ApplyVolumeOptions(&options);
}

typedef bool (CClientOptions::*RestoreDefaultsMethod)(const RestoreDefaultsMessage &);

typedef Messages::Private::MemberFunctionMessageHandler<CClientOptions, RestoreDefaultsMessage,
                                                        &CClientOptions::HandleMessage>
    RestoreDefaultsHandler;

template <> inline RestoreDefaultsHandler::MemberFunctionMessageHandler()
{
    // The receiver method occupies handlerFn and its adjacent this adjustment.
    RestoreDefaultsMethod method = &CClientOptions::HandleMessage_RestoreDefaultsMessage;
    *reinterpret_cast<RestoreDefaultsMethod *>(&handlerFn) = method;
}

// FUNCTION: 0x005DDB00
float CClientOptions::GetGamma()
{
    double d = gamma.Get();
    if (d < 0.5)
    {
        d = gamma.Get();
        return (float)(d + 0.5);
    }
    d = gamma.Get();
    return (float)((d - 0.5) * 4.0 + 1.0);
}

// FUNCTION: 0x005DDB60 ECBase::ECDynArray<?>::At

// FUNCTION: 0x005DDB90 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x005DDBC0 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x005DDC00 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetNumber

// FUNCTION: 0x005DDC10 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromAttribute

// FUNCTION: 0x005DDC70 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x005DDCD0 SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x005DDD70 SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x005DDE50 SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetText

// FUNCTION: 0x005DDEF0 SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x005DDF60 SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x005DE180
bool CClientOptions::HandleMessage_SetClientOptionMessage(const ::SetClientOptionMessage &message)
{
    ::SetClientOptionMessage *msg = const_cast< ::SetClientOptionMessage *>(&message);
    ECBase::ECString *name = &msg->name;
    int dot = name->find(L'.', 0);
    if (dot >= 0)
    {
        ECBase::ECString prefix = name->CheckedSubstring(0, dot);
        ECBase::ECString rest = name->CheckedSubstring(dot + 1, 0xffffffff);
        unsigned int id = GetMemberId(&prefix);
        SmartData::IAttribute *sub = FindOptionMember(this, id);
        unsigned int id2 = sub->GetMemberId(&rest);
        SmartData::IAttribute *sub2 = FindOptionMember(sub, id2);
        sub2->SetFromText(&msg->value);
    }
    else
    {
        unsigned int id = GetMemberId(name);
        SmartData::IAttribute *sub = FindOptionMember(this, id);
        sub->SetFromText(&msg->value);
    }
    ApplyAudioOptions();
    return true;
}

static __forceinline void WriteOptionDefault(IniFile *ini, SmartData::IAttribute *attribute,
                                             const ECBase::ECString &key, const ECBase::ECString &file,
                                             const ECBase::ECString &section)
{
    ini->WriteIniString(attribute->GetText(), file, section, key);
}

// FUNCTION: 0x005DE2B0
bool CClientOptions::LoadGroupFromIni(unsigned int group, IniFile *ini)
{
    bool anyRead = false;
    ECBase::ECString value;
    for (unsigned int index = 0; index < v874[group].InlineSize(); ++index)
    {
        ECBase::ECString &key = v874[group][index];
        SmartData::SmartObject *object = *tabs.GetOrDefault(group);
        __assume(object != 0);
        SmartData::IAttribute &tab = *object;
        unsigned int id = tab.GetMemberId(&key);
        SmartData::IAttribute *attribute = FindOptionMember(&tab, id);
        bool read;
        static_cast<volatile bool &>(read) =
            ini->ReadIniString(value, str550 + L"DragonAge.ini", s_groupNames[group], key);
        if (read)
        {
            attribute->SetFromText(&value);
            anyRead = true;
        }
        else
        {
            WriteOptionDefault(ini, attribute, key, str550 + L"DragonAge.ini", s_groupNames[group]);
        }
    }
    if (group == 2)
        Input::LoadKeyBindings();
    return anyRead;
}

// FUNCTION: 0x005DE5B0
void CClientOptions::SaveGroupToIni(unsigned int group, IniFile *ini)
{
    ECBase::ECString base;
    for (unsigned int i = 0; i < v874[group].size(); ++i)
    {
        ECBase::ECString &name = v874[group][i];
        SmartData::IAttribute *curTab = TabAttribute(*tabs.GetOrDefault(group));
        ECBase::ECString current = curTab->FindMemberByName(name)->GetText();
        SmartData::IAttribute *savedTab = TabAttribute(*g_ClientOptionsSaved->tabs.GetOrDefault(group));
        ECBase::ECString saved = savedTab->FindMemberByName(name)->GetText();
        if (current != &saved)
        {
            ini->WriteIniString(current, str550 + L"DragonAge.ini", s_groupNames[group], name);
        }
    }
    if (group == 2)
        Input::SaveKeyBindings();
}

// FUNCTION: 0x005DE8A0
void CClientOptions::RegisterHandler_SetClientOptionMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CClientOptions, SetClientOptionMessage,
                                                    &CClientOptions::HandleMessage> *h =
        new Messages::Private::MemberFunctionMessageHandler<CClientOptions, SetClientOptionMessage,
                                                            &CClientOptions::HandleMessage>();
    if ((SetClientOptionMessage::GetType::s_guard & 1) == 0)
    {
        SetClientOptionMessage::GetType::s_guard = SetClientOptionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetClientOptionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SetClientOptionMessage::s_classInfo, h);
}

// FUNCTION: 0x005DEC10
void CClientOptions::SendOptionTelemetry(unsigned int tab, ECBase::ECString *name, unsigned int id)
{
    SmartData::IAttribute *tabAttr = TabAttribute(*tabs.GetOrDefault(tab));
    if ((unsigned char)tabAttr->HasMember(tabAttr->GetMemberId(name)) != 0)
    {
        SmartData::IAttribute *curTab = TabAttribute(*tabs.GetOrDefault(tab));
        ECBase::ECString current = curTab->FindMemberByName(*name)->GetText();
        SmartData::IAttribute *savedTab = TabAttribute(*g_ClientOptionsSaved->tabs.GetOrDefault(tab));
        ECBase::ECString saved = FindOptionMember(savedTab, savedTab->GetMemberId(name))->GetText();
        if (current != &saved)
        {
            ECBase::ECString message;
            ECBase::ECString::Format(&message, L"%u/%s", id, current.c_str());
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'HOPN', &message, 0);
        }
    }
}

static __forceinline const std::pair<int, int> &ResolutionAt(std::vector<std::pair<int, int> > &values,
                                                             unsigned int index)
{
    if (index < values.size())
    {
        return values[index];
    }
    return ECBase::ECDynArray<std::pair<int, int> >::s_default;
}

// FUNCTION: 0x005DEE10
void CClientOptions::ApplyVideoSelections()
{
    register unsigned i;
    if (screenResIndex.Get() >= 0)
    {
        int n = resolutions.size();
        if (screenResIndex.Get() < n)
        {
            resolutionWidth.Set(ResolutionAt(resolutions, screenResIndex.Get()).first);
            resolutionHeight.Set(ResolutionAt(resolutions, screenResIndex.Get()).second);
        }
    }
    if (refreshRateIndex.Get() >= 0)
    {
        int n = refreshRates.InlineSize();
        if (refreshRateIndex.Get() < n)
        {
            i = refreshRateIndex.Get();
            int *e;
            e = refreshRates.GetOrDefault(i);
            refreshRate.Set(*e);
        }
    }
    if (antialiasIndex.Get() >= 0)
    {
        ECBase::ECDynArray<SmartData::Attribute<int> > *arr = antialiasList.GetValueAddress();
        int n = arr->InlineSize();
        if (antialiasIndex.Get() < n)
        {
            _ReadWriteBarrier();
            i = antialiasIndex.Get();
            SmartData::Attribute<int> *e = arr->GetOrDefault(i);
            antialiasingLevel = *e;
            Renderer::SetMultisampleRequest(antialiasingLevel.Get());
        }
    }
    if (anisotropicIndex.Get() >= 0)
    {
        int n = anisotropicLevels.InlineSize();
        if (anisotropicIndex.Get() < n)
        {
            i = anisotropicIndex.Get();
            int *e;
            e = anisotropicLevels.GetOrDefault(i);
            anisotropicFilteringLevel.Set(*e);
        }
    }
    g_useVSync = useVSync.Get();
}

void SetTextureQuality(int level); // 0x00459060

// A tab's option by name: the tab from the array's inline bounds check or
// from its out-of-line At.
static __forceinline SmartData::IAttribute *FindTabOption(ECBase::ECDynArray<SmartData::SmartObject *> *tabs,
                                                          unsigned int tab, const ECBase::ECString &name)
{
    return (*tabs->GetOrDefault(tab))->FindMemberByName(name);
}

static __forceinline SmartData::IAttribute *FindTabOptionAt(ECBase::ECDynArray<SmartData::SmartObject *> *tabs,
                                                            unsigned int tab, const ECBase::ECString &name)
{
    return (*static_cast<SmartData::SmartObject **>(tabs->At(tab)))->FindMemberByName(name);
}

static __forceinline void FindOptionPair(ECBase::ECDynArray<SmartData::SmartObject *> *tabs, unsigned int tab,
                                         const ECBase::ECString &name, const ECBase::ECString &savedName,
                                         SmartData::IAttribute *&saved, SmartData::IAttribute *&current)
{
    saved = FindTabOption(&g_ClientOptionsSaved->tabs, tab, savedName);
    current = FindTabOption(tabs, tab, name);
}

static __forceinline void FindOptionPairInit(ECBase::ECDynArray<SmartData::SmartObject *> *own, unsigned int tab,
                                             const ECBase::ECString &name, const ECBase::ECString &savedName,
                                             SmartData::IAttribute *&saved, SmartData::IAttribute *&current,
                                             ECBase::ECDynArray<SmartData::SmartObject *> *&tabs)
{
    saved = FindTabOption(&g_ClientOptionsSaved->tabs, tab, savedName);
    tabs = own;
    current = FindTabOption(tabs, tab, name);
}

static __forceinline void FindOptionPairAt(ECBase::ECDynArray<SmartData::SmartObject *> *tabs, unsigned int tab,
                                           const ECBase::ECString &name, const ECBase::ECString &savedName,
                                           SmartData::IAttribute *&saved, SmartData::IAttribute *&current)
{
    saved = (*static_cast<SmartData::SmartObject **>(g_ClientOptionsSaved->tabs.At(tab)))->FindMemberByName(savedName);
    current = FindTabOptionAt(tabs, tab, name);
}

// Keep both option texts alive until the end of the condition.
#define OPTION_CHANGED(find, tab, key)                                                                                 \
    (find(tab, key, key, saved, current), IsDifferent(current->GetText(), saved->GetText()))
#define FIND_OWN(tab, name, savedName, saved, current) FindOptionPair(&tabs, tab, name, savedName, saved, current)
#define FIND_INIT(tab, name, savedName, saved, current)                                                                \
    FindOptionPairInit(&this->tabs, tab, name, savedName, saved, current, groups)
#define FIND(tab, name, savedName, saved, current) FindOptionPair(groups, tab, name, savedName, saved, current)
#define FIND_AT(tab, name, savedName, saved, current) FindOptionPairAt(groups, tab, name, savedName, saved, current)

// FUNCTION: 0x005DFDC0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x005DFEC0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x005DFF60 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::FindMember

// FUNCTION: 0x005DFFB0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::HasMember

// FUNCTION: 0x005DFFF0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberCount

// FUNCTION: 0x005E0010 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x005E01B0 ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator==

// FUNCTION: 0x005E0230 ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator!=

// FUNCTION: 0x005E05A0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x005E06E0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x005E0730 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x005E0760 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::HasMember

// FUNCTION: 0x005E0800 std::operator==<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>>

// FUNCTION: 0x005E0890 ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator==

// FUNCTION: 0x005E0F00 ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator=

// FUNCTION: 0x005E1370
void CClientOptions::ApplyChangedOptions()
{
    SmartData::IAttribute *saved;
    SmartData::IAttribute *current;

    if (WorldDatabase::Get())
    {
        ECBase::ECDynArray<unsigned int> ids(0);
        WorldDatabase::Get()->GetObjectIds(ids);
        if (OPTION_CHANGED(FIND_OWN, 0, "ShowGore"))
        {
            for (unsigned int i = 0; i < ids.size(); ++i)
            {
                CCCreature *creature = g_clientExoApp->GetCreatureById(ids[i]);
                if (creature)
                    creature->ApplyGoreLevel(creature->appearance);
            }
        }
        if (OPTION_CHANGED(FIND_OWN, 0, "PlotAssist"))
        {
            for (unsigned int i = 0; i < ids.size(); ++i)
            {
                CCObject *object = g_clientExoApp->GetObjectById(ids[i]);
                if (object)
                    object->UpdatePlotMarker();
            }
            if (g_clientExoApp->GetJournal())
            {
                g_clientExoApp->GetJournal()->RebuildPlotGivers();
                g_clientExoApp->GetJournal()->RebuildPlotDestinations();
            }
        }
    }
    ECBase::ECDynArray<SmartData::SmartObject *> *groups;
    if (OPTION_CHANGED(FIND_INIT, 4, "EnableShadows"))
        Renderer::ShadowMaps::SetEnabled(enableShadows.Get());
    if (OPTION_CHANGED(FIND, 4, "EnableFrameBufferEffects"))
        g_frameEffectsEnabled = enableFrameBufferEffects.Get();
    if (OPTION_CHANGED(FIND, 4, "GraphicsDetailLevel"))
        SetGraphicsDetailLevel(graphicsDetailLevel.Get());
    if (OPTION_CHANGED(FIND, 4, "TexturePack"))
        SetTextureQuality(texturePack.Get());
    ApplyAudioOptions();
    if (OPTION_CHANGED(FIND, 4, "ResolutionWidth") || OPTION_CHANGED(FIND, 4, "ResolutionHeight") ||
        OPTION_CHANGED(FIND, 4, "FullScreen"))
    {
        EclipseGame::Get()->SetDisplayMode(resolutionWidth.Get(), resolutionHeight.Get(), !fullScreen.Get());
    }
    else if (OPTION_CHANGED(FIND, 4, "AntialiasingLevel") || OPTION_CHANGED(FIND, 4, "UseVSync"))
    {
        g_graphics->ResetDevice();
    }
    if (OPTION_CHANGED(FIND, 1, "EnableOnlineFeatures") || OPTION_CHANGED(FIND, 1, "EnableOnlineAutoLogin") ||
        OPTION_CHANGED(FIND, 1, "EnableOnlineTelemetry") || OPTION_CHANGED(FIND, 1, "EnableOnlineStats") ||
        OPTION_CHANGED(FIND, 1, "AutoDownloadOffers") || OPTION_CHANGED(FIND, 1, "InstallPromptInGame") ||
        OPTION_CHANGED(FIND_AT, 1, "AutoDownloadOldEntitlements"))
    {
        EclipseGame::Get()->GetOnlineFeatures()->ApplyOnlineOptions();
    }
    if (OPTION_CHANGED(FIND, 1, "EnableOnlineFeatures"))
    {
        if (attr250.Get())
        {
            if (!IsLogSuppressed() && EngineServices::Get())
                ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\coptions.cpp", 0x470, 0x2e,
                           L"EnableOnlineFeatures enabled.");
        }
        else
        {
            if (!IsLogSuppressed() && EngineServices::Get())
                ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\coptions.cpp", 0x474, 0x2e,
                           L"EnableOnlineFeatures disabled.");
        }
    }
}

// From src/App/0x005E3980_CClientOptions_BuildRefreshRateChoices.cpp

// FUNCTION: 0x005E3540 ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator=

// FUNCTION: 0x005E3720 ECBase::ECDynArray<?>::Clear

// FUNCTION: 0x005E3800 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x005E3940 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x005E3980
void CClientOptions::BuildRefreshRateChoices()
{
    refreshRateIndex.Set(0);
    const std::pair<int, int> &chosen = ResolutionAt(resolutions, screenResIndex.Get());
    IExternalDeviceCaps *caps = static_cast<IExternalDeviceCaps *>(g_graphics->GetDisplayEnumerator());
    ECBase::ECDynArray<Graphics::DisplayModeEntry> *modes = caps->GetDisplayModes();
    refreshRates.Clear(false);
    for (unsigned int i = 0; i < modes->size(); ++i)
    {
        if ((*modes)[i].width == (unsigned int)chosen.first && (*modes)[i].height == (unsigned int)chosen.second)
        {
            int rate = (*modes)[i].refreshRate;
            if (refreshRates.IndexOf(rate) == -1)
            {
                refreshRates.push_back(rate);
            }
        }
    }
    std::vector<int> &rates = refreshRates;
    std::sort(rates.begin(), rates.end(), std::less<int>());
    for (unsigned int j = 0; j < refreshRates.size(); ++j)
    {
        if (refreshRates[j] == refreshRate.Get())
        {
            refreshRateIndex.Set(j);
            break;
        }
    }
}

#undef OPTION_CHANGED
#undef FIND_OWN
#undef FIND_INIT
#undef FIND
#undef FIND_AT

// FUNCTION: 0x005E3B80
void CClientOptions::OnNotify(void *observable)
{
    if (observable == &gamma)
    {
        if (D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver() != 0)
        {
            D3DDriver::D3DGraphicsDriverManager *manager = D3DDriver::D3DGraphicsDriverManager::Get();
            manager->GetCurrentDriver()->ApplyBrightnessContrastGamma(0.0f, 0.0f, GetGamma());
        }
    }
    else if (observable == &screenResIndex)
    {
        BuildRefreshRateChoices();
    }
    else if (observable == &swapMouseButtons)
    {
        Input::SetPerformActionKeys();
    }
}

typedef std::pair<int, int> Resolution;

template <> inline void std::pair<int, int>::swap(std::pair<int, int> &right)
{
    std::pair<int, int> tmp = *this;
    *this = right;
    right = tmp;
}

typedef SmartData::Attribute<int> IntAttribute;

typedef SmartData::Attribute<ECBase::ECString> StringAttribute;

// The lookup body is visible to this caller in the original translation unit.
// FUNCTION: 0x005DF7E0
template <> inline __declspec(noinline) int ECBase::ECDynArray<Resolution>::IndexOf(const Resolution &value)
{
    iterator found = std::find(begin(), end(), value);
    if (found == end())
        return -1;
    return static_cast<int>(found - begin());
}

static __forceinline bool MatchesAspectRatio(float ratio, float target)
{
    const float tolerance = 0.000001f;
    return !(ratio + tolerance < target) && ratio - tolerance <= target;
}

// FUNCTION: 0x005E3C10 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>>

// FUNCTION: 0x005E3D80 ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::Clear

// FUNCTION: 0x005E3E60 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x005E4020 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set

// FUNCTION: 0x005E4060 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x005E40F0
void CClientOptions::BuildResolutionChoices()
{
    screenResIndex.Set(0);
    antialiasIndex.Set(0);
    anisotropicIndex.Set(0);
    IExternalDeviceCaps *caps = static_cast<IExternalDeviceCaps *>(g_graphics->GetDisplayEnumerator());
    ECBase::ECDynArray<Graphics::DisplayModeEntry> *modes = caps->GetDisplayModes();
    resolutions.Clear(false);
    for (unsigned i = 0; i < modes->size(); ++i)
    {
        Resolution resolution = std::make_pair((*modes)[i].width, (*modes)[i].height);
        if (resolutions.IndexOf(resolution) == -1)
            resolutions.push_back(resolution);
    }

    int width = g_graphics->vf40();
    int height = g_graphics->GetFrequency();
    {
        Resolution current(width, height);
        if (resolutions.IndexOf(current) == -1)
            resolutions.push_back(current);
    }
    std::vector<Resolution> &choices = resolutions;
    std::sort(choices.begin(), choices.end(), CompareResolutions);

    ECBase::ECDynArray<Graphics::MultisampleType> *supported = caps->GetMultisampleTypes();
    ECBase::ECDynArray<IntAttribute> *antialiasChoices = antialiasList.GetValueAddress();
    antialiasChoices->Clear(false);
    {
        IntAttribute disabled(0);
        antialiasChoices->push_back(disabled);
    }
    for (unsigned long level = 2; level <= 16; level *= 2)
    {
        if (supported->VectorContains(static_cast<Graphics::MultisampleType>(level)))
        {
            IntAttribute samples(level);
            antialiasChoices->push_back(samples);
        }
    }
    for (unsigned i = 1; i < antialiasChoices->size(); ++i)
    {
        if ((*antialiasChoices)[i] == antialiasingLevel)
        {
            antialiasIndex.Set(i);
            break;
        }
    }

    unsigned maxAnisotropy = caps->GetMaxAnisotropy();
    anisotropicLevels.Clear(false);
    anisotropicLevels.push_back(0);
    for (unsigned long level = 2; level <= maxAnisotropy; level *= 2)
        anisotropicLevels.push_back(level);
    for (unsigned i = 1; i < anisotropicLevels.size(); ++i)
    {
        if (anisotropicLevels[i] == anisotropicFilteringLevel.Get())
        {
            anisotropicIndex.Set(i);
            break;
        }
    }

    ECBase::ECString text;
    ECBase::ECDynArray<StringAttribute> *resolutionLabels = screenResList.GetValueAddress();
    resolutionLabels->Clear(false);
    for (unsigned i = 0; i < resolutions.size(); ++i)
    {
        float ratio = (float)resolutions[i].first / (float)resolutions[i].second;
        ECBase::ECString suffix;
        if (MatchesAspectRatio(ratio, 1.25f))
            suffix.Assign(L" (5:4)");
        else if (MatchesAspectRatio(ratio, 1.3333334f))
            suffix.Assign(L" (4:3)");
        else if (MatchesAspectRatio(ratio, 1.6f))
            suffix.Assign(L" (16:10)");
        else if (MatchesAspectRatio(ratio, 1.7777778f))
            suffix.Assign(L" (16:9)");
        ECBase::ECString::Format(&text, L"%d x %d%s", resolutions[i].first, resolutions[i].second, suffix.c_str());
        resolutionLabels->push_back(text);
        if (resolutions[i].first == width && resolutions[i].second == height)
            screenResIndex.Set(i);
    }
    BuildRefreshRateChoices();
}

// FUNCTION: 0x005E4880
void CClientOptions::CopyToSaved(bool rebuildVideoModes)
{
    int i = 0;
    do
    {
        {
            SmartData::SmartObject *e = *tabs.GetOrDefault(i);
            SmartData::MemberIterator it(static_cast<SmartData::IAttribute *>(e));
            if (it.IsValid())
            {
                do
                {
                    SmartData::SmartObject **s2 = g_ClientOptionsSaved->tabs.GetOrDefault(i);
                    void *name = it.GetName();
                    SmartData::IAttribute *dst = TabAttribute(*s2);
                    unsigned int r = dst->GetMemberId(name);
                    SmartData::IAttribute *obj = FindOptionMember(dst, r);
                    obj->SetFromAttribute(it.GetValue());
                    it.MoveNext();
                } while (it.IsValid());
            }
        }
        i = i + 1;
    } while (i < 6);
    if (rebuildVideoModes)
    {
        BuildResolutionChoices();
    }
}

// FUNCTION: 0x005E49C0
void CClientOptions::CopyTabFrom(CClientOptions *source, unsigned group)
{
    if (group <= 5)
    {
        {
            SmartData::SmartObject *e = *tabs.GetOrDefault(group);
            SmartData::MemberIterator it(static_cast<SmartData::IAttribute *>(e));
            if (it.IsValid())
            {
                do
                {
                    SmartData::IAttribute *val = static_cast<SmartData::IAttribute *>(it.GetValue());
                    SmartData::SmartObject **slot = source->tabs.GetOrDefault(group);
                    void *name = it.GetName();
                    SmartData::IAttribute *sub = TabAttribute(*slot);
                    unsigned id = sub->GetMemberId(name);
                    SmartData::IAttribute *attr = FindOptionMember(sub, id);
                    val->SetFromAttribute(attr);
                    it.MoveNext();
                } while (it.IsValid());
            }
        }
        if (group == 3)
            ApplyAudioOptions();
        else if (group == 4)
            BuildResolutionChoices();
        else if (group == 2)
            Input::LoadKeyBindings();
    }
}

static __forceinline void ClearOptionToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    unsigned int hash =
        static_cast<SmartData::IAttribute &>(manager->tokens).GetMemberId(const_cast<ECBase::ECString *>(&name));
    manager->ClearObject(hash);
}

// FUNCTION: 0x005E4B20 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>>

// FUNCTION: 0x005E4C10 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x005E4CA0
CClientOptions::~CClientOptions()
{
    ClearOptionToken(L"ClientOptions");
    tabs.DestroyAll(0);
}

// FUNCTION: 0x005E52A0
Messages::ClassInfo *CClientOptions::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x005E5350 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x005E5A20 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x005E5AA0
DebugOptions::SliderRangeMap::~SliderRangeMap()
{
}

// FUNCTION: 0x005E5B30
DebugOptions::SliderRangeMap::SliderRangeMap(const SliderRangeMap &other)
    : ranges(other.ranges), name(other.name), range(other.range)
{
}

// FUNCTION: 0x005E5BA0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x005E5C20
DebugOptions::DebugOptions(const DebugOptions &other)
    : SmartData::SmartObject(other), enableDebugHelpers(other.enableDebugHelpers),
      showConversationResponsesImmediately(other.showConversationResponsesImmediately), skipCharGen(other.skipCharGen),
      suppressWarningPopups(other.suppressWarningPopups), enableController(other.enableController),
      delayCameraLookTime(other.delayCameraLookTime), delayCameraLookOffset(other.delayCameraLookOffset),
      disableItemGrouping(other.disableItemGrouping), screenEdgePanningPixels(other.screenEdgePanningPixels),
      charCreatorCharGen(other.charCreatorCharGen), showLocStringIDs(other.showLocStringIDs),
      disableGUICaching(other.disableGUICaching), disableCutscenes(other.disableCutscenes), stfu(other.stfu),
      disableSoundOcclusion(other.disableSoundOcclusion), disableMovies(other.disableMovies),
      enableOcclusionCulling(other.enableOcclusionCulling), enableCharacterLightRig(other.enableCharacterLightRig),
      enableAnimation(other.enableAnimation), enableFullPixelShaders(other.enableFullPixelShaders),
      enableTrees(other.enableTrees), enableAdaptiveLod(other.enableAdaptiveLod),
      defaultSubmissionQueue(other.defaultSubmissionQueue), forceTextureMemoryLimit(other.forceTextureMemoryLimit),
      enableDefaultPoolTextures(other.enableDefaultPoolTextures), showRawFormattingTags(other.showRawFormattingTags),
      useTestServer(other.useTestServer), enableQuickSaveLoadWhileDebugging(other.enableQuickSaveLoadWhileDebugging),
      suppressPartyActionDisplay(other.suppressPartyActionDisplay), useOptimizedPhysics(other.useOptimizedPhysics),
      enablePlasmaLogging(other.enablePlasmaLogging), forceTrainingTutorials(other.forceTrainingTutorials),
      sliderRanges(other.sliderRanges), obj2A0(other.obj2A0)
{
}

// FUNCTION: 0x005E5F40
void CClientOptions::RestoreTabDefaults(unsigned int tab)
{
    CopyTabFrom(g_ClientOptionsDefaults, tab);
    if (tab == 2)
    {
        Input::ResetKeys();
    }
}

// FUNCTION: 0x005E5F60
void CClientOptions::RevertAll()
{
    for (unsigned int i = 0; i < tabs.InlineSize(); ++i)
    {
        CopyTabFrom(g_ClientOptionsSaved, i);
    }
}

// FUNCTION: 0x005E60A0 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x005E60E0 SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto

// FUNCTION: 0x005E61A0
bool CClientOptions::HandleMessage_RestoreDefaultsMessage(const RestoreDefaultsMessage &msg)
{
    RestoreTabDefaults(msg.tabIndex);
    return true;
}

// FUNCTION: 0x005E6200
void CClientOptions::RegisterHandler_RestoreDefaultsMessage()
{
    RestoreDefaultsHandler *h = new RestoreDefaultsHandler;
    if ((RestoreDefaultsMessage::GetType::s_guard & 1) == 0)
    {
        RestoreDefaultsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RestoreDefaultsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(StaticClassInfo(), &RestoreDefaultsMessage::s_classInfo, h);
}

typedef Messages::Private::MemberFunctionMessageHandler<CClientOptions, CommitOptionsMessage,
                                                        &CClientOptions::HandleMessage>
    CommitHandler;

typedef bool (CClientOptions::*CommitMethod)(const CommitOptionsMessage &);

template <> inline CommitHandler::MemberFunctionMessageHandler()
{
    CommitMethod fn = &CClientOptions::HandleMessage_CommitOptionsMessage;
    // The VC8 member pointer fills handlerFn and the adjacent this adjustment.
    *reinterpret_cast<CommitMethod *>(&handlerFn) = fn;
}

// FUNCTION: 0x005E6280
void CClientOptions::SaveToDragonAgeIni()
{
    ApplyVideoSelections();
    attr58.Set(0x410);
    IniFile ini;
    for (int group = 0; group < 6; ++group)
    {
        SaveGroupToIni(group, &ini);
    }
    // The debug-options save hook is folded into the release-build no-op.
    debugOptions.SaveToDragonAgeIni();
}

// FUNCTION: 0x005E6360
bool CClientOptions::ApplyIniVersionDefaults()
{
    bool needApply = false;
    if (attr58.Get() < 0x410)
    {
        needApply = true;
    }
    else
    {
        // The INI reader here calls the out-of-line destructor.
        __pragma(inline_depth(0)) IniFile ini;
        ECBase::ECString value;
        if (!ini.ReadIniString(value, str550 + L"DragonAge.ini", s_groupNames[0], "IniVersion"))
        {
            needApply = true;
        }
    }
    __pragma(inline_depth(255)) if (needApply)
    {
        if (attr58.Get() < 0x410)
        {
            autoUploadScreenshot.Set(false);
            autoUploadScreenshot.NotifyObservers();
        }
        if (attr58.Get() < 0x3ec)
        {
            ((SmartData::Attribute<ECBase::ECString> *)startupMovies.GetAt(1))
                ->GetValueAddress()
                ->Assign(L"dragon_age_main.bik");
            ((SmartData::Attribute<ECBase::ECString> *)startupMovies.GetAt(2))->GetValueAddress()->Assign(L"");
        }
        if (attr58.Get() <= 0x3eb)
        {
            attr1D8.Set(true);
        }
        if (attr58.Get() <= 0x3ea)
        {
            attr78 = g_ClientOptionsSaved->attr78;
        }
        if (attr58.Get() <= 0x3e9)
        {
            gamma.Set(g_ClientOptionsSaved->gamma.Get());
        }
    }
    return needApply;
}

// FUNCTION: 0x005E6600
void CClientOptions::LoadFromDragonAgeIni()
{
    IniFile ini;
    videoSettingsLoaded = false;
    for (int group = 0; group < 6; ++group)
    {
        bool loaded = LoadGroupFromIni(group, &ini);
        if (group == 4)
        {
            videoSettingsLoaded = loaded;
        }
    }
    debugOptions.LoadFromDragonAgeIni();
    ApplyIniVersionDefaults();
    const int &level = antialiasingLevel.Get();
    Renderer::SetMultisampleRequest(level);
    const bool &vsync = useVSync.Get();
    g_useVSync = vsync;
    if (EclipseGame::Get()->f251)
    {
        debugOptions.skipCharGen.Set(true);
    }
}

static __forceinline void SendTelemetry(CClientOptions *options, unsigned int tab, const ECBase::ECString &name,
                                        unsigned int id)
{
    options->SendOptionTelemetry(tab, const_cast<ECBase::ECString *>(&name), id);
}

// FUNCTION: 0x005E6B60
bool CClientOptions::HandleMessage_CommitOptionsMessage(const CommitOptionsMessage &)
{
    SaveToDragonAgeIni();
    ApplyChangedOptions();
    if (g_clientExoApp && g_clientExoApp->GetModule())
    {
        AIMaster *ai = g_clientExoApp->aiMaster;
        if (ai)
        {
            CCModule *module = g_clientExoApp->GetModule();
            int id = module->CGameObject_data.Get();
            CScriptEvent *event = new CScriptEvent;
            event->type = 0x60;
            event->creator = id;
            ai->AddEventDeltaTime(0, 0, id, id, 10, event);
        }
    }
    if (EclipseGame::Get())
    {
        SendTelemetry(this, 0, "DifficultyLevel", 0x4f7c8);
        SendTelemetry(this, 0, "PlotAssist", 0x4f7cb);
        SendTelemetry(this, 0, "ShowGore", 0x4f7c9);
        SendTelemetry(this, 0, "ShowTutorials", 0x4f7ca);
        SendTelemetry(this, 0, "AutoPauseCombat", 0x4f7cd);
        SendTelemetry(this, 0, "AutoSave", 0x4f7ce);
        SendTelemetry(this, 0, "SubtitlesLevel", 0x4f7cf);
        SendTelemetry(this, 0, "ShowPartyDamageNumbers", 0x4f7d3);
        SendTelemetry(this, 0, "ShowHostileDamageNumbers", 0x4f7d4);
        SendTelemetry(this, 0, "ShowSpecialMoveFloaties", 0x601f5);
        SendTelemetry(this, 1, "EnableOnlineAutoLogin", 0x5c001);
        SendTelemetry(this, 1, "EnableOnlineTelemetry", 0x5c002);
        SendTelemetry(this, 1, "AutoDownloadOffers", 0x5c003);
        SendTelemetry(this, 1, "InstallPromptInGame", 0x5c004);
        SendTelemetry(this, 1, "AutoScreenshots", 0x5c203);
        SendTelemetry(this, 1, "AutoScreenshotsNotification", 0x61558);
        SendTelemetry(this, 1, "AutoUploadScreenshot", 0x5c006);
        SendTelemetry(this, 1, "AutoUploadAchievements", 0x5c007);
        SendTelemetry(this, 1, "AutoUploadProfile", 0x5c008);
        SendTelemetry(this, 1, "AutoUploadStats", 0x5c009);
        SendTelemetry(this, 2, "InvertXAxis", 0x4f7d7);
        SendTelemetry(this, 2, "InvertYAxis", 0x4f7d8);
        SendTelemetry(this, 2, "SwapMouseButtons", 0x601f6);
        SendTelemetry(this, 3, "SFXDisabled", 0x4f7d9);
        SendTelemetry(this, 3, "MusicDisabled", 0x4f7da);
        SendTelemetry(this, 3, "DialogDisabled", 0x4f7db);
        SendTelemetry(this, 3, "UseStereoSound", 0x61c7f);
        SendTelemetry(this, 3, "SoundFXVolume", 0x4f7dc);
        SendTelemetry(this, 3, "DialogVolume", 0x4f7dd);
        SendTelemetry(this, 3, "MusicVolume", 0x4f7de);
        SendTelemetry(this, 4, "FullScreen", 0x4f7df);
        SendTelemetry(this, 4, "UseVSync", 0x4f7e2);
        SendTelemetry(this, 4, "Gamma", 0x4f7e6);
        SendTelemetry(this, 4, "TexturePack", 0x5bfff);
        SendTelemetry(this, 4, "GraphicsDetailLevel", 0x5aa23);
        SendTelemetry(this, 4, "ForceLowSettings", 0x5bffe);
        SendTelemetry(this, 4, "EnableFrameBufferEffects", 0x4f7eb);
        SendTelemetry(this, 4, "AntialiasingLevel", 0x4f7f0);
    }
    CopyToSaved(false);
    return true;
}

// FUNCTION: 0x005E7440
CClientOptions::CClientOptions(const CClientOptions &other)
    : SmartData::SmartObject(other), attr58(other.attr58), attr68(other.attr68), attr78(other.attr78),
      attr88(other.attr88), attr98(other.attr98), attrA8(other.attrA8), attrB8(other.attrB8), attrC8(other.attrC8),
      attrD8(other.attrD8), attrE8(other.attrE8), attrF8(other.attrF8), attr108(other.attr108), attr118(other.attr118),
      attr140(other.attr140), attr168(other.attr168), attr190(other.attr190), attr1A0(other.attr1A0),
      attr1C8(other.attr1C8), attr1D8(other.attr1D8), attr1E8(other.attr1E8), attr1F8(other.attr1F8),
      attr208(other.attr208), attr230(other.attr230), attr240(other.attr240), attr250(other.attr250),
      attr260(other.attr260), attr270(other.attr270), autoDownloadOffers(other.autoDownloadOffers),
      installPromptInGame(other.installPromptInGame), autoDownloadOldEntitlements(other.autoDownloadOldEntitlements),
      autoScreenshots(other.autoScreenshots), autoUploadScreenshot(other.autoUploadScreenshot),
      autoUploadAchievements(other.autoUploadAchievements), autoUploadProfile(other.autoUploadProfile),
      autoUploadStats(other.autoUploadStats), autoScreenshotsNotification(other.autoScreenshotsNotification),
      screenshotFilterOption(other.screenshotFilterOption), shownServerClosed(other.shownServerClosed),
      invertXAxis(other.invertXAxis), invertYAxis(other.invertYAxis), swapMouseButtons(other.swapMouseButtons),
      mouseSensitivity(other.mouseSensitivity), mouseZoomSensitivity(other.mouseZoomSensitivity),
      soundDisabled(other.soundDisabled), soundFXVolume(other.soundFXVolume), sFXDisabled(other.sFXDisabled),
      musicVolume(other.musicVolume), musicDisabled(other.musicDisabled),
      musicSystemDisabled(other.musicSystemDisabled), dialogVolume(other.dialogVolume),
      dialogDisabled(other.dialogDisabled), useStereoSound(other.useStereoSound), fullScreen(other.fullScreen),
      resolutionWidth(other.resolutionWidth), resolutionHeight(other.resolutionHeight), refreshRate(other.refreshRate),
      useVSync(other.useVSync), useTrilinearFiltering(other.useTrilinearFiltering),
      useTripleBuffering(other.useTripleBuffering), useDesktopGamma(other.useDesktopGamma), gamma(other.gamma),
      texturePack(other.texturePack), enableShadows(other.enableShadows),
      enableFrameBufferEffects(other.enableFrameBufferEffects), antialiasingLevel(other.antialiasingLevel),
      anisotropicFilteringLevel(other.anisotropicFilteringLevel), graphicsDetailLevel(other.graphicsDetailLevel),
      forceLowSettings(other.forceLowSettings), disableMRT(other.disableMRT),
      disableAspectRatioCorrection(other.disableAspectRatioCorrection), disableIntroMovies(other.disableIntroMovies),
      firstRun(other.firstRun), str550(other.str550), tabs(other.tabs), debugOptions(other.debugOptions),
      v874(other.v874), startupMovies(other.startupMovies), resolutions(other.resolutions),
      screenResList(other.screenResList), screenResIndex(other.screenResIndex), refreshRates(other.refreshRates),
      refreshRateIndex(other.refreshRateIndex), antialiasList(other.antialiasList),
      antialiasIndex(other.antialiasIndex), anisotropicLevels(other.anisotropicLevels),
      anisotropicIndex(other.anisotropicIndex)
{
    videoSettingsLoaded = other.videoSettingsLoaded;
}

// FUNCTION: 0x005E7BF0
void CClientOptions::RegisterHandler_CommitOptionsMessage()
{
    CommitHandler *h = new CommitHandler;
    if ((CommitOptionsMessage::GetType::s_guard & 1) == 0)
    {
        CommitOptionsMessage::GetType::s_guard = CommitOptionsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CommitOptionsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(CClientOptions::StaticClassInfo(), &CommitOptionsMessage::s_classInfo, h);
}

// FUNCTION: 0x005E7C70
SmartData::SmartObject *CClientOptions::Clone()
{
    return new CClientOptions(*this);
}

// FUNCTION: 0x005E7CE0
void CClientOptions::RegisterMessageHandlers()
{
    CClientOptions *self = (CClientOptions *)MessageRegistry::Get();
    self->RegisterHandler_SetClientOptionMessage();
    self = (CClientOptions *)MessageRegistry::Get();
    self->RegisterHandler_CommitOptionsMessage();
    self = (CClientOptions *)MessageRegistry::Get();
    self->RegisterHandler_RestoreDefaultsMessage();
}

// This override leaves the return register as set by its last call.
// FUNCTION: 0x005E7DB0
void CClientOptions::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        CClientOptions::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x005E7D80 std::vector<ECBase::ECDynArray<ECBase::ECString>>::resize

// FUNCTION: 0x005E7DD0
CClientOptions::CClientOptions()
    : screenResList(ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString> >(0)),
      antialiasList(ECBase::ECDynArray<SmartData::Attribute<int> >(0)), videoSettingsLoaded(false)
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
    }

    __pragma(inline_depth(0)) tabs.resize(6);
    __pragma(inline_depth(255)) v874.resize(6);
    for (int i = 0; i < 6; ++i)
    {
        RegisterGroupTab(*this, i);
    }

    // Group 0: GameOptions
    RegisterOption(this, 0, attr58, 0x410, "IniVersion");
    RegisterOption(this, 0, attr68, 1, "DifficultyLevel");
    RegisterOption(this, 0, attr78, 0, "SubtitlesLevel");
    RegisterOption(this, 0, attr88, true, "ShowGore");
    RegisterOption(this, 0, attr98, true, "ShowTutorials");
    RegisterOption(this, 0, attrA8, 1, "PlotAssist");
    RegisterOption(this, 0, attrB8, false, "AutoPauseCombat");
    RegisterOption(this, 0, attrC8, true, "AutoSave");
    RegisterOption(this, 0, attrD8, true, "ShowPartyDamageNumbers");
    RegisterOption(this, 0, attrE8, true, "ShowHostileDamageNumbers");
    RegisterOption(this, 0, attrF8, true, "ShowSpecialMoveFloaties");
    RegisterStringOption(this, 0, attr118, L"", "Locale");
    RegisterStringOption(this, 0, attr140, L"", "VOLanguage");
    RegisterStringOption(this, 0, attr168, L"single player", "LastCampaign");
    RegisterOption(this, 0, attr190, 5.0f, "AchievementDisplayTime");
    RegisterStringOption(this, 0, attr1A0, L"", "LastPlayedGame");
    RegisterOption(this, 0, attr1C8, 0, "CompletedTraining");
    RegisterOption(this, 0, attr1D8, true, "LootShimmer");
    RegisterOption(this, 0, attr1E8, false, "SkipWelcomeMessage");
    RegisterOption(this, 0, attr1F8, true, "ScreenEdgePanning");

    // Group 1: OnlineOptions
    RegisterStringOption(this, 1, attr208, L"", "NucleusOnlineLoginAuthenticationToken");
    RegisterOption(this, 1, attr230, true, "EnableOnlineAutoLogin");
    RegisterOption(this, 1, attr240, false, "EnableOneTimeOnlineAutoLogin");
    RegisterOption(this, 1, attr250, true, "EnableOnlineFeatures");
    RegisterOption(this, 1, attr260, true, "EnableOnlineTelemetry");
    RegisterOption(this, 1, attr270, true, "EnableOnlineStats");
    RegisterOption(this, 1, autoDownloadOffers, true, "AutoDownloadOffers");
    RegisterOption(this, 1, installPromptInGame, true, "InstallPromptInGame");
    RegisterOption(this, 1, autoDownloadOldEntitlements, false, "AutoDownloadOldEntitlements");
    RegisterOption(this, 1, autoScreenshots, true, "AutoScreenshots");
    RegisterOption(this, 1, autoUploadScreenshot, false, "AutoUploadScreenshot");
    RegisterOption(this, 1, autoUploadAchievements, false, "AutoUploadAchievements");
    RegisterOption(this, 1, autoUploadProfile, true, "AutoUploadProfile");
    RegisterOption(this, 1, autoUploadStats, false, "AutoUploadStats");
    RegisterOption(this, 1, autoScreenshotsNotification, true, "AutoScreenshotsNotification");
    RegisterOption(this, 1, screenshotFilterOption, 0, "ScreenshotFilterOption");
    RegisterOption(this, 1, shownServerClosed, false, "ShownServerClosed");

    // Group 2: ControlOptions
    RegisterOption(this, 2, invertXAxis, false, "InvertXAxis");
    RegisterOption(this, 2, invertYAxis, false, "InvertYAxis");
    RegisterOption(this, 2, swapMouseButtons, false, "SwapMouseButtons");
    RegisterOption(this, 2, mouseSensitivity, 1.0f, "MouseSensitivity");
    RegisterOption(this, 2, mouseZoomSensitivity, 2.0f, "MouseZoomSensitivity");

    // Group 3: AudioOptions
    RegisterOption(this, 3, soundDisabled, false, "SoundDisabled");
    RegisterOption(this, 3, sFXDisabled, false, "SFXDisabled");
    RegisterOption(this, 3, dialogDisabled, false, "DialogDisabled");
    RegisterOption(this, 3, musicDisabled, false, "MusicDisabled");
    RegisterOption(this, 3, musicSystemDisabled, false, "MusicSystemDisabled");
    RegisterOption(this, 3, useStereoSound, false, "UseStereoSound");
    RegisterOption(this, 3, soundFXVolume, 10.0f, "SoundFXVolume");
    RegisterOption(this, 3, dialogVolume, 10.0f, "DialogVolume");
    RegisterOption(this, 3, musicVolume, 10.0f, "MusicVolume");

    // Group 4: VideoOptions
    RegisterOption(this, 4, fullScreen, true, "FullScreen");
    RegisterOption(this, 4, resolutionWidth, 0x400, "ResolutionWidth");
    RegisterOption(this, 4, resolutionHeight, 0x300, "ResolutionHeight");
    RegisterOption(this, 4, refreshRate, 0x3c, "RefreshRate");
    RegisterOption(this, 4, useVSync, false, "UseVSync");
    RegisterOption(this, 4, useTrilinearFiltering, false, "UseTrilinearFiltering");
    RegisterOption(this, 4, useTripleBuffering, false, "UseTripleBuffering");
    RegisterOption(this, 4, useDesktopGamma, false, "UseDesktopGamma");
    RegisterOption(this, 4, gamma, 0.5f, "Gamma");
    RegisterOption(this, 4, texturePack, 1, "TexturePack");
    RegisterOption(this, 4, enableShadows, true, "EnableShadows");
    RegisterOption(this, 4, enableFrameBufferEffects, true, "EnableFrameBufferEffects");
    RegisterOption(this, 4, antialiasingLevel, 0, "AntialiasingLevel");
    RegisterOption(this, 4, anisotropicFilteringLevel, 0, "AnisotropicFilteringLevel");
    RegisterOption(this, 4, graphicsDetailLevel, 3, "GraphicsDetailLevel");
    RegisterOption(this, 4, forceLowSettings, false, "ForceLowSettings");
    RegisterOption(this, 4, disableMRT, false, "DisableMRT");
    RegisterOption(this, 4, disableAspectRatioCorrection, false, "DisableAspectRatioCorrection");

    // Group 5: Movies
    RegisterOption(this, 5, disableIntroMovies, false, "DisableIntroMovies");
    RegisterOption(this, 5, firstRun, true, "FirstRun");

    typedef SmartData::Attribute<ECBase::ECString> MovieAttribute;
    startupMovies.Resize(10);
    static_cast<MovieAttribute *>(startupMovies.GetAt(0))->GetValueAddress()->Assign(L"dragon_age_ea_logo.bik");
    static_cast<MovieAttribute *>(startupMovies.GetAt(1))->GetValueAddress()->Assign(L"dragon_age_main.bik");
    static_cast<MovieAttribute *>(startupMovies.GetAt(2))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(3))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(4))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(5))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(6))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(7))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(8))->GetValueAddress()->Assign(L"");
    static_cast<MovieAttribute *>(startupMovies.GetAt(9))->GetValueAddress()->Assign(L"");

    for (unsigned int i = 0; i < startupMovies.size(); ++i)
    {
        tabs[5]->AddNamedMember(ECBase::ECString((unsigned long)i, (const wchar_t *)0),
                                static_cast<MovieAttribute *>(startupMovies.GetAt(i)));
        v874[5].push_back(ECBase::ECString((unsigned long)i, (const wchar_t *)0));
    }

    AddNamedMember(L"ScreenResList", &screenResList);
    AddNamedMember(L"ScreenResIndex", &screenResIndex);
    AddNamedMember(L"RefreshRateIndex", &refreshRateIndex);
    AddNamedMember(L"AntialiasList", &antialiasList);
    AddNamedMember(L"AntialiasIndex", &antialiasIndex);
    AddNamedMember(L"AnisotropicIndex", &anisotropicIndex);

    Observe(&gamma);
    Observe(&screenResIndex);
    Observe(&swapMouseButtons);

    str550.Assign(L".\\");
    wchar_t pathBuf[MAX_PATH];
    HRESULT result = SHGetFolderPathW(0, CSIDL_PERSONAL, 0, 0, pathBuf);
    if (result == S_OK)
    {
        str550.Assign(pathBuf);
        if (PathCharacter(str550, str550.size() - 1) != L'\\')
        {
            str550.append(L"\\");
        }
    }
    str550 = str550 + L"BioWare\\Dragon Age\\Settings\\";
    ECFileAccess::CreateDirectory(str550, true);
    static_cast<ECLog *>(EngineServices::GetLog())->SetIniPath(str550 + L"DragonAge.ini");
}

// FUNCTION: 0x005EC7A0
void __cdecl CClientOptions::CreateGlobals(void)
{
    g_ClientOptions = new CClientOptions();
    SmartData::TokenManager::Get()->RegisterToken(L"ClientOptions", g_ClientOptions);
    SmartData::TokenManager::Get()->RegisterToken(L"DebugOptions", &g_ClientOptions->debugOptions);
    g_ClientOptionsSaved = new CClientOptions();
    g_ClientOptionsDefaults = new CClientOptions();
    g_ClientOptions->LoadFromDragonAgeIni();
    if (IsDifferent(EclipseGame::Get()->GetVOLanguageOverride(), ""))
    {
        g_ClientOptions->attr140.Set(EclipseGame::Get()->GetVOLanguageOverride());
    }
    if (IsDifferent(EclipseGame::Get()->GetLocaleOverride(), ""))
    {
        g_ClientOptions->attr118.Set(EclipseGame::Get()->GetLocaleOverride());
    }
    g_ClientOptions->CopyToSaved(false);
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

const wchar_t *CClientOptions::s_groupNames[6] = {L"GameOptions",  L"OnlineOptions", L"ControlOptions",
                                                  L"AudioOptions", L"VideoOptions",  L"Movies"};

MapWithDescriptor DAT_00c32944((LocString()));
MapWithDescriptor DAT_00c3297c((LocString()));
MapWithDescriptor DAT_00c329b4((LocString()));
MapWithDescriptor DAT_00c329ec((LocString()));

// FUNCTION: 0x00AD0230 `dynamic initializer for 'DAT_00c32944''
// FUNCTION: 0x00AD0260 `dynamic initializer for 'DAT_00c3297c''
// FUNCTION: 0x00AD0290 `dynamic initializer for 'DAT_00c329b4''
// FUNCTION: 0x00AD02C0 `dynamic initializer for 'DAT_00c329ec''
// FUNCTION: 0x00AD0310 `dynamic initializer for 'ECBase::ECDynArray<Graphics::DisplayModeEntry>::s_default''
// FUNCTION: 0x00AD6440 `dynamic atexit destructor for 'DAT_00c32944''
// FUNCTION: 0x00AD6450 `dynamic atexit destructor for 'DAT_00c3297c''
// FUNCTION: 0x00AD6460 `dynamic atexit destructor for 'DAT_00c329b4''
// FUNCTION: 0x00AD6470 `dynamic atexit destructor for 'DAT_00c329ec''
