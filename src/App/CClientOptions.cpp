#include <new>
#include "CClientOptions.h"
#include "Stub.h"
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

template <class Word> class __declspec(align(4)) OptionTextStorage
{
    Word storage[sizeof(ECBase::ECString) / sizeof(Word)];

  public:
    // the string built in place from narrow text (0x004C4140); callers use the
    // storage's address, not the constructor's result
    __forceinline explicit OptionTextStorage(const char *text)
    {
        reinterpret_cast<ECBase::ECString *>(storage)->ECString::ECString(text);
    }
    __forceinline OptionTextStorage(SmartData::IAttribute *attr)
    {
        attr->GetText(storage);
    }
    __forceinline OptionTextStorage(SmartData::IAttribute *attr, ECBase::ECString *&result)
    {
        result = static_cast<ECBase::ECString *>(attr->GetText(storage));
    }
    __forceinline ~OptionTextStorage()
    {
        reinterpret_cast<ECBase::ECString *>(storage)->~ECString();
    }
    __forceinline ECBase::ECString *Ptr()
    {
        return reinterpret_cast<ECBase::ECString *>(storage);
    }
    __forceinline const ECBase::ECString &Text() const
    {
        return *reinterpret_cast<const ECBase::ECString *>(storage);
    }
    __forceinline const wchar_t *c_str() const
    {
        return reinterpret_cast<const ECBase::ECString *>(storage)->c_str();
    }
};

typedef OptionTextStorage<wchar_t> OptionText;

static __forceinline SmartData::IAttribute *FindOptionMember(SmartData::IAttribute *attribute, unsigned int id)
{
    void *(SmartData::IAttribute::*find)(unsigned int) = &SmartData::IAttribute::FindMember;
    return static_cast<SmartData::IAttribute *>((attribute->*find)(id));
}

static __forceinline SmartData::IAttribute *TabAttribute(SmartData::SmartObject *tab)
{
    // The tab array contains live SmartObjects. IAttribute is their second base
    // at +0x1C.
    return reinterpret_cast<SmartData::IAttribute *>(reinterpret_cast<char *>(tab) + 0x1c);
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

// Inline linkage keeps VC8 from propagating the callee's register usage into
// RegisterClass.
// FUNCTION: 0x005DD750
inline __declspec(noinline) Messages::ClassInfo *CClientOptions::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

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
    ECBase::ECString *result;
    OptionTextStorage<unsigned int> text(attribute, result);
    ini->WriteIniString(*result, file, section, key);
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
        OptionText current(static_cast<SmartData::IAttribute *>(
            reinterpret_cast<Stub *>(curTab)->CallVirtualSlot0(curTab->GetMemberId(&name))));
        SmartData::IAttribute *savedTab = TabAttribute(*g_ClientOptionsSaved->tabs.GetOrDefault(group));
        OptionText saved(static_cast<SmartData::IAttribute *>(
            reinterpret_cast<Stub *>(savedTab)->CallVirtualSlot0(savedTab->GetMemberId(&name))));
        if (current.Ptr()->operator!=(saved.Ptr()))
        {
            ini->WriteIniString(*current.Ptr(), str550 + L"DragonAge.ini", s_groupNames[group], name);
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
    ((MessageRegistry *)this)
        ->Register(reinterpret_cast<unsigned int *>(StaticClassInfo()),
                   reinterpret_cast<unsigned int *>(&SetClientOptionMessage::s_classInfo),
                   reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x005DEC10
void CClientOptions::SendOptionTelemetry(unsigned int tab, ECBase::ECString *name, unsigned int id)
{
    SmartData::IAttribute *tabAttr = TabAttribute(*tabs.GetOrDefault(tab));
    if ((unsigned char)tabAttr->HasMember(tabAttr->GetMemberId(name)) != 0)
    {
        SmartData::IAttribute *curTab = TabAttribute(*tabs.GetOrDefault(tab));
        // This call uses the executable's shared slot-zero thunk out of line.
        OptionText current(static_cast<SmartData::IAttribute *>(
            reinterpret_cast<Stub *>(curTab)->CallVirtualSlot0(curTab->GetMemberId(name))));
        SmartData::IAttribute *savedTab = TabAttribute(*g_ClientOptionsSaved->tabs.GetOrDefault(tab));
        OptionText saved(FindOptionMember(savedTab, savedTab->GetMemberId(name)));
        if (current.Ptr()->operator!=(saved.Ptr()))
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

void SetGraphicsDetailLevel(int level); // 0x00458EB0
void SetTextureQuality(int level);      // 0x00459060

// The option names and texts ApplyChangedOptions compares, in place.
typedef OptionTextStorage<int> OptionValueText;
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
                                         const OptionValueText &name, const OptionValueText &savedName,
                                         SmartData::IAttribute *&saved, SmartData::IAttribute *&current)
{
    saved = FindTabOption(&g_ClientOptionsSaved->tabs, tab, savedName.Text());
    current = FindTabOption(tabs, tab, name.Text());
}
static __forceinline void FindOptionPairInit(ECBase::ECDynArray<SmartData::SmartObject *> *own, unsigned int tab,
                                             const OptionValueText &name, const OptionValueText &savedName,
                                             SmartData::IAttribute *&saved, SmartData::IAttribute *&current,
                                             ECBase::ECDynArray<SmartData::SmartObject *> *&tabs)
{
    saved = FindTabOption(&g_ClientOptionsSaved->tabs, tab, savedName.Text());
    tabs = own;
    current = FindTabOption(tabs, tab, name.Text());
}
static __forceinline void FindOptionPairAt(ECBase::ECDynArray<SmartData::SmartObject *> *tabs, unsigned int tab,
                                           const OptionValueText &name, const OptionValueText &savedName,
                                           SmartData::IAttribute *&saved, SmartData::IAttribute *&current)
{
    saved = (*static_cast<SmartData::SmartObject **>(g_ClientOptionsSaved->tabs.At(tab)))
                ->FindMemberByName(savedName.Text());
    current = FindTabOptionAt(tabs, tab, name.Text());
}
static __forceinline bool TextChanged(const OptionValueText &, const OptionValueText &, ECBase::ECString *current,
                                      ECBase::ECString *saved)
{
    return *current != saved;
}
// Whether an option's text differs from the saved options'. Every string stays
// alive to the end of the enclosing condition.
#define OPTION_CHANGED(find, tab, key)                                                                                 \
    (find(tab, OptionValueText(key), OptionValueText(key), saved, current),                                            \
     TextChanged(OptionValueText(current, currentText), OptionValueText(saved, savedText), currentText, savedText))
#define FIND_OWN(tab, name, savedName, saved, current) FindOptionPair(&tabs, tab, name, savedName, saved, current)
#define FIND_INIT(tab, name, savedName, saved, current)                                                                \
    FindOptionPairInit(&this->tabs, tab, name, savedName, saved, current, groups)
#define FIND(tab, name, savedName, saved, current) FindOptionPair(groups, tab, name, savedName, saved, current)
#define FIND_AT(tab, name, savedName, saved, current) FindOptionPairAt(groups, tab, name, savedName, saved, current)

// FUNCTION: 0x005E1370
void CClientOptions::ApplyChangedOptions()
{
    SmartData::IAttribute *saved;
    SmartData::IAttribute *current;
    ECBase::ECString *savedText;
    ECBase::ECString *currentText;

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
            if (!Stub::ReturnFalse() && EngineServices::Get())
                ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\coptions.cpp", 0x470, 0x2e,
                           L"EnableOnlineFeatures enabled.");
        }
        else
        {
            if (!Stub::ReturnFalse() && EngineServices::Get())
                ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\coptions.cpp", 0x474, 0x2e,
                           L"EnableOnlineFeatures disabled.");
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

// The nested array's vector releases its elements through an out-of-line _Tidy.
template <> void std::vector<ECBase::ECDynArray<ECBase::ECString> >::_Tidy();
template <> __declspec(nothrow) void std::vector<std::pair<int, int> >::_Tidy();

static __forceinline void ClearOptionToken(const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    unsigned int hash =
        static_cast<SmartData::IAttribute &>(manager->tokens).GetMemberId(const_cast<ECBase::ECString *>(&name));
    manager->ClearObject(hash);
}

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
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&RestoreDefaultsMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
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

inline IniFile::~IniFile()
{
    Clear();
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
    reinterpret_cast<Stub &>(debugOptions).NoOp();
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
    unk93C = false;
    for (int group = 0; group < 6; ++group)
    {
        bool loaded = LoadGroupFromIni(group, &ini);
        if (group == 4)
        {
            unk93C = loaded;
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
            ai->AddEventDeltaTime(0, 0, id, id, 10, reinterpret_cast<int>(event));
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

// The resolution array copy constructs an empty vector, then calls its assignment operator.
template <>
std::vector<std::pair<int, int> > &std::vector<std::pair<int, int> >::operator=(
    const std::vector<std::pair<int, int> > &);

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
    unk93C = other.unk93C;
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
    ((MessageRegistry *)this)
        ->Register((unsigned int *)CClientOptions::StaticClassInfo(),
                   (unsigned int *)&CommitOptionsMessage::s_classInfo, (unsigned int)h);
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
#pragma warning(push)
#pragma warning(disable : 4716)
// FUNCTION: 0x005E7DB0
int CClientOptions::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        CClientOptions::RegisterMessageHandlers();
    }
}
#pragma warning(pop)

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

// FUNCTION: 0x006DBFE0
ECBase::ECString &CClientOptions::GetStartupMovie(unsigned int index)
{
    return *startupMovies[index].GetValueAddress();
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

// From src/App/0x005E3980_CClientOptions_BuildRefreshRateChoices.cpp
#include "Graphics/ExternalDeviceCaps.h"
#include <algorithm>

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

typedef std::pair<int, int> Resolution;
typedef SmartData::Attribute<int> IntAttribute;
typedef SmartData::Attribute<ECBase::ECString> StringAttribute;
namespace SmartData
{
bool operator==(IntAttribute &, IntAttribute &);
}

// The lookup body is visible to this caller in the original translation unit.
template <> __declspec(noinline) int ECBase::ECDynArray<Resolution>::IndexOf(const Resolution &value)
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

    ECBase::ECDynArray<unsigned> *supported = caps->GetMultisampleTypes();
    ECBase::ECDynArray<IntAttribute> *antialiasChoices = antialiasList.GetValueAddress();
    antialiasChoices->Clear(false);
    {
        IntAttribute disabled(0);
        antialiasChoices->push_back(disabled);
    }
    for (unsigned long level = 2; level <= 16; level *= 2)
    {
        if (supported->VectorContains(level))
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
