#include "CClientOptions.h"
#include "Stub.h"
#include "SetClientOptionMessage.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageObserver.h"
#include "SmartData/MemberIterator.h"
#include "Input.h"
#include "RestoreDefaultsMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/TokenManager.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "SoundManager.h"
#include "Graphics.h"
#include "Eclipse/IGraphicsInternal.h"
#include "CommitOptionsMessage.h"
#include "OnlineFeatures.h"
#include "IniFile.h"

class GraphicsSub
{
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void Apply(bool on);
};

extern Eclipse::IGraphicsInternal* g_graphics;

struct AudioBlock {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char pad;
    float gamma;
    float f2;
    float f3;
};

extern CClientOptions* g_ClientOptionsSaved;

extern CClientOptions* g_ClientOptionsDefaults;

extern CClientOptions* g_ClientOptions;

class MiBase1
{
public:
    int unk0;
};

class MiBase2
{
public:
    int unk0;
};

inline Messages::Private::MessageHandler::MessageHandler() { }

template <>
inline Messages::Private::MemberFunctionMessageHandler<CClientOptions, SetClientOptionMessage,
    &CClientOptions::HandleMessage_SetClientOptionMessage>::MemberFunctionMessageHandler()
{
    // The handler stores the function word and receiver adjustment together.
    typedef bool (CClientOptions::*Handler)(const SetClientOptionMessage&);
    *reinterpret_cast<Handler*>(&handlerFn) = &CClientOptions::HandleMessage_SetClientOptionMessage;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Renderer {
void __cdecl SetMultisampleRequest(int level);
}


extern bool g_useVSync;

namespace
{
// the comparison's temporary, its address taken after the call's own (the derived constructor inlined, so the call
// uses the temporary's address rather than the base constructor's return value)
struct NarrowTemp : ECBase::ECString {
    __forceinline NarrowTemp(const char* s)
        : ECBase::ECString(s)
    {
    }
};
}

class OptionText {
    wchar_t data[14];
public:
    __forceinline OptionText(SmartData::IAttribute* attr) { attr->GetText(this); }
    __forceinline ~OptionText() { reinterpret_cast<ECBase::ECString*>(this)->~ECString(); }
    __forceinline ECBase::ECString* Ptr() { return reinterpret_cast<ECBase::ECString*>(this); }
    __forceinline const wchar_t* c_str() const { return reinterpret_cast<const ECBase::ECString*>(this)->c_str(); }
};

// FUNCTION: 0x005DD660
bool __cdecl CClientOptions::CompareResolutions(void* a, void* b)
{
    int* ra = (int*)a;
    int* rb = (int*)b;
    int countA = ra[0];
    bool result = false;
    if (countA != 0) {
        int countB = rb[0];
        if (countB != 0) {
            int ratioA = (ra[1] << 4) / countA;
            int ratioB = (rb[1] << 4) / countB;
            if (ratioB < ratioA) {
                result = false;
            } else if (ratioB > ratioA) {
                result = true;
            } else {
                result = countA >= countB;
            }
        }
    }
    return !result;
}

// From src/App/0x005DDA30_CClientOptions_ApplyAudioOptions.cpp
// FUNCTION: 0x005DDA30
void CClientOptions::ApplyAudioOptions()
{
    AudioBlock blk;
    blk.gamma = ((Stub*)((char*)this + 0x390))->GetFloat_0xC();
    unsigned char a = ((Stub*)((char*)this + 0x3A0))->GetByte_0xC();
    blk.a = a;
    blk.f3 = ((Stub*)((char*)this + 0x3B0))->GetFloat_0xC();
    blk.c = ((Stub*)((char*)this + 0x3C0))->GetByte_0xC();
    blk.f2 = ((Stub*)((char*)this + 0x3E0))->GetFloat_0xC();
    blk.b = ((Stub*)((char*)this + 0x3F0))->GetByte_0xC();
    bool enabled = true;
    float zero = 0.0f;
    if (a != 0 || blk.gamma <= zero) {
        enabled = false;
    }
    if (g_graphics->GetMoviePlayer() != 0) {
        ((GraphicsSub*)g_graphics->GetMoviePlayer())->Apply(enabled);
    }
    ((SoundManager*)SoundManager::Get())->ApplyVolumeOptions((const SoundOptions*)(&blk));
}

// From src/App/0x005E6200_CClientOptions_RegisterHandler_RestoreDefaultsMessage.cpp
// The template header supplies only the receiver overload set. Extend it
// with the registration API and the executable's name for this overload.

typedef bool (CClientOptions::*RestoreDefaultsMethod)(const RestoreDefaultsMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<CClientOptions, RestoreDefaultsMessage,
    &CClientOptions::HandleMessage_RestoreDefaultsMessage>
    RestoreDefaultsHandler;

template <> inline RestoreDefaultsHandler::MemberFunctionMessageHandler()
{
    // The receiver method occupies handlerFn and its adjacent this adjustment.
    RestoreDefaultsMethod method = &CClientOptions::HandleMessage_RestoreDefaultsMessage;
    *reinterpret_cast<RestoreDefaultsMethod*>(&handlerFn) = method;
}

// From src/App/0x005DDB00_CClientOptions_GetGamma.cpp
// FUNCTION: 0x005DDB00
float CClientOptions::GetGamma()
{
    double d = gamma.Get();
    if (d < 0.5) {
        d = gamma.Get();
        return (float)(d + 0.5);
    }
    d = gamma.Get();
    return (float)((d - 0.5) * 4.0 + 1.0);
}

// From src/App/0x005DE180_CClientOptions_HandleMessage_SetClientOptionMessage.cpp
// FUNCTION: 0x005DE180
bool CClientOptions::HandleMessage_SetClientOptionMessage(const ::SetClientOptionMessage& message)
{
    ::SetClientOptionMessage* msg = const_cast< ::SetClientOptionMessage*>(&message);
    ECBase::ECString* name = &msg->name;
    int dot = name->find(L'.', 0);
    if (dot >= 0) {
        ECBase::ECString prefix = name->CheckedSubstring(0, dot);
        ECBase::ECString rest = name->CheckedSubstring(dot + 1, 0xffffffff);
        unsigned int id = GetMemberId(&prefix);
        SmartData::IAttribute* sub
            = (SmartData::IAttribute*)((Stub*)&static_cast<SmartData::IAttribute&>(*this))->CallVirtualSlot0(id);
        unsigned int id2 = sub->GetMemberId(&rest);
        SmartData::IAttribute* sub2 = (SmartData::IAttribute*)((Stub*)sub)->CallVirtualSlot0(id2);
        sub2->SetFromText(&msg->value);
    } else {
        unsigned int id = GetMemberId(name);
        SmartData::IAttribute* sub
            = (SmartData::IAttribute*)((Stub*)&static_cast<SmartData::IAttribute&>(*this))->CallVirtualSlot0(id);
        sub->SetFromText(&msg->value);
    }
    ApplyAudioOptions();
    return true;
}

// From src/App/0x005DE8A0_CClientOptions_RegisterHandler_SetClientOptionMessage.cpp
// FUNCTION: 0x005DE8A0
void CClientOptions::RegisterHandler_SetClientOptionMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CClientOptions, SetClientOptionMessage,
        &CClientOptions::HandleMessage_SetClientOptionMessage>* h
        = new Messages::Private::MemberFunctionMessageHandler<CClientOptions, SetClientOptionMessage,
            &CClientOptions::HandleMessage_SetClientOptionMessage>();
    if ((SetClientOptionMessage::GetType::s_guard & 1) == 0) {
        SetClientOptionMessage::GetType::s_guard = SetClientOptionMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetClientOptionMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
            reinterpret_cast<unsigned int*>(&SetClientOptionMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x005DEC10
void CClientOptions::SendOptionTelemetry(unsigned int tab, ECBase::ECString* name, unsigned int id)
{
    SmartData::IAttribute* tabAttr = reinterpret_cast<SmartData::IAttribute*>((char*)(*tabs.GetOrDefault(tab)) + 0x1c);
    if ((unsigned char)tabAttr->HasMember(tabAttr->GetMemberId(name)) != 0) {
        SmartData::IAttribute* curTab = reinterpret_cast<SmartData::IAttribute*>((char*)(*tabs.GetOrDefault(tab)) + 0x1c);
        OptionText current(static_cast<SmartData::IAttribute*>(
            reinterpret_cast<Stub*>(curTab)->CallVirtualSlot0(curTab->GetMemberId(name))));
        SmartData::IAttribute* savedTab = reinterpret_cast<SmartData::IAttribute*>((char*)(*g_ClientOptionsSaved->tabs.GetOrDefault(tab)) + 0x1c);
        OptionText saved(static_cast<SmartData::IAttribute*>(
            reinterpret_cast<Stub*>(savedTab)->CallVirtualSlot0(savedTab->GetMemberId(name))));
        if (current.Ptr()->operator!=(saved.Ptr())) {
            ECBase::ECString message;
            ECBase::ECString::Format(&message, L"%u/%s", id, current.c_str());
            EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry('GAME', 'HOPN', &message, 0);
        }
    }
}

// From src/App/0x005DEE10_CClientOptions_ApplyVideoSelections.cpp
// FUNCTION: 0x005DEE10
void CClientOptions::ApplyVideoSelections()
{
    register unsigned i;
    if (screenResIndex.Get() >= 0) {
        int n = resolutions.InlineSize();
        if (screenResIndex.Get() < n) {
            resolutionWidth.Set(resolutions.GetOrDefault(screenResIndex.Get())->first);
            resolutionHeight.Set(resolutions.GetOrDefault(screenResIndex.Get())->second);
        }
    }
    if (refreshRateIndex.Get() >= 0) {
        int n = refreshRates.InlineSize();
        if (refreshRateIndex.Get() < n) {
            i = refreshRateIndex.Get();
            int* e;
            e = refreshRates.GetOrDefault(i);
            refreshRate.Set(*e);
        }
    }
    if (antialiasIndex.Get() >= 0) {
        ECBase::ECDynArray<SmartData::Attribute<int> >* arr = antialiasList.GetValueAddress();
        int n = arr->InlineSize();
        if (antialiasIndex.Get() < n) {
            i = antialiasIndex.Get();
            SmartData::Attribute<int>* e = arr->GetOrDefault(i);
            antialiasingLevel = *e;
            Renderer::SetMultisampleRequest(antialiasingLevel.Get());
        }
    }
    if (anisotropicIndex.Get() >= 0) {
        int n = anisotropicLevels.InlineSize();
        if (anisotropicIndex.Get() < n) {
            i = anisotropicIndex.Get();
            int* e;
            e = anisotropicLevels.GetOrDefault(i);
            anisotropicFilteringLevel.Set(*e);
        }
    }
    g_useVSync = useVSync.Get();
}

// From src/App/0x005E4880_CClientOptions_CopyToSaved.cpp
// FUNCTION: 0x005E4880
void CClientOptions::CopyToSaved(bool rebuildVideoModes)
{
    int i = 0;
    do {
        {
            SmartData::SmartObject* e = *tabs.GetOrDefault(i);
            SmartData::MemberIterator it(static_cast<SmartData::IAttribute*>(e));
            if (it.IsValid()) {
                do {
                    SmartData::SmartObject** s2 = g_ClientOptionsSaved->tabs.GetOrDefault(i);
                    void* name = it.GetName();
                    SmartData::IAttribute* dst
                        = reinterpret_cast<SmartData::IAttribute*>(reinterpret_cast<char*>(*s2) + 0x1c);
                    unsigned int r = dst->GetMemberId(name);
                    SmartData::IAttribute* obj = (SmartData::IAttribute*)((Stub*)dst)->CallVirtualSlot0(r);
                    obj->SetFromAttribute(it.GetValue());
                    it.MoveNext();
                } while (it.IsValid());
            }
        }
        i = i + 1;
    } while (i < 6);
    if (rebuildVideoModes) {
        BuildResolutionChoices();
    }
}

// From src/App/0x005E49C0_CClientOptions_CopyTabFrom.cpp
// FUNCTION: 0x005E49C0
void CClientOptions::CopyTabFrom(CClientOptions* source, unsigned group)
{
    if (group <= 5) {
        {
            SmartData::SmartObject* e = *tabs.GetOrDefault(group);
            SmartData::MemberIterator it(static_cast<SmartData::IAttribute*>(e));
            if (it.IsValid()) {
                do {
                    SmartData::IAttribute* val = static_cast<SmartData::IAttribute*>(it.GetValue());
                    SmartData::SmartObject** slot = source->tabs.GetOrDefault(group);
                    void* name = it.GetName();
                    SmartData::IAttribute* sub
                        = reinterpret_cast<SmartData::IAttribute*>(reinterpret_cast<char*>(*slot) + 0x1c);
                    unsigned id = sub->GetMemberId(name);
                    SmartData::IAttribute* attr = (SmartData::IAttribute*)((Stub*)sub)->CallVirtualSlot0(id);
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

// From src/App/0x005E52A0_CClientOptions_GetClassInfo.cpp
// FUNCTION: 0x005E52A0
Messages::ClassInfo* CClientOptions::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/App/0x005E5F40_CClientOptions_RestoreTabDefaults.cpp
// FUNCTION: 0x005E5F40
void CClientOptions::RestoreTabDefaults(unsigned int tab)
{
    CopyTabFrom(g_ClientOptionsDefaults, tab);
    if (tab == 2) {
        Input::ResetKeys();
    }
}

// From src/App/0x005E61A0_CClientOptions_HandleMessage_RestoreDefaultsMessage.cpp
// FUNCTION: 0x005E61A0
bool CClientOptions::HandleMessage_RestoreDefaultsMessage(const RestoreDefaultsMessage& msg)
{
    RestoreTabDefaults(msg.unk4);
    return true;
}

// FUNCTION: 0x005E6200
void CClientOptions::RegisterHandler_RestoreDefaultsMessage()
{
    RestoreDefaultsHandler* h = new RestoreDefaultsHandler;
    if ((RestoreDefaultsMessage::GetType::s_guard & 1) == 0) {
        RestoreDefaultsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RestoreDefaultsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(&RestoreDefaultsMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/App/0x005E7BF0_CClientOptions_RegisterHandler_CommitOptionsMessage.cpp
// Supply the registration declarations and the executable's name for this overload.

typedef Messages::Private::MemberFunctionMessageHandler<CClientOptions, CommitOptionsMessage,
    &CClientOptions::HandleMessage>
    CommitHandler;
typedef bool (CClientOptions::*CommitMethod)(const CommitOptionsMessage&);

template <> inline CommitHandler::MemberFunctionMessageHandler()
{
    CommitMethod fn = &CClientOptions::HandleMessage_CommitOptionsMessage;
    // The VC8 member pointer fills handlerFn and the adjacent this adjustment.
    *reinterpret_cast<CommitMethod*>(&handlerFn) = fn;
}

// FUNCTION: 0x005E6360
bool CClientOptions::ApplyIniVersionDefaults()
{
    bool needApply = false;
    if (attr58.Get() < 0x410) {
        needApply = true;
    } else {
        IniFile ini;
        ECBase::ECString value;
        if (!ini.ReadIniString(value, str550 + L"DragonAge.ini", s_groupNames[0], "IniVersion")) {
            needApply = true;
        }
    }
    if (needApply) {
        if (attr58.Get() < 0x410) {
            autoUploadScreenshot.Set(false);
            autoUploadScreenshot.NotifyObservers();
        }
        if (attr58.Get() < 0x3ec) {
            ((SmartData::Attribute<ECBase::ECString>*)startupMovies.GetAt(1))->GetValueAddress()->Assign(L"dragon_age_main.bik");
            ((SmartData::Attribute<ECBase::ECString>*)startupMovies.GetAt(2))->GetValueAddress()->Assign(L"");
        }
        if (attr58.Get() <= 0x3eb) {
            attr1D8.Set(true);
        }
        if (attr58.Get() <= 0x3ea) {
            attr78 = g_ClientOptionsSaved->attr78;
        }
        if (attr58.Get() <= 0x3e9) {
            gamma.Set(g_ClientOptionsSaved->gamma.Get());
        }
    }
    return needApply;
}

// FUNCTION: 0x005E7BF0
void CClientOptions::RegisterHandler_CommitOptionsMessage()
{
    CommitHandler* h = new CommitHandler;
    if ((CommitOptionsMessage::GetType::s_guard & 1) == 0) {
        CommitOptionsMessage::GetType::s_guard = CommitOptionsMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CommitOptionsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)CClientOptions::StaticClassInfo(), (unsigned int*)&CommitOptionsMessage::s_classInfo,
            (unsigned int)h);
}

// From src/App/0x005E7C70_CClientOptions_Clone.cpp
// FUNCTION: 0x005E7C70
SmartData::SmartObject* CClientOptions::Clone()
{
    return new CClientOptions(*this);
}

// From src/App/0x005E7CE0_CClientOptions_RegisterMessageHandlers.cpp
// FUNCTION: 0x005E7CE0
void CClientOptions::RegisterMessageHandlers()
{
    CClientOptions* self = (CClientOptions*)MessageRegistry::Get();
    self->RegisterHandler_SetClientOptionMessage();
    self = (CClientOptions*)MessageRegistry::Get();
    self->RegisterHandler_CommitOptionsMessage();
    self = (CClientOptions*)MessageRegistry::Get();
    self->RegisterHandler_RestoreDefaultsMessage();
}

// From src/App/0x005EC7A0_CClientOptions_CreateGlobals.cpp
// FUNCTION: 0x005EC7A0
void __cdecl CClientOptions::CreateGlobals(void)
{
    g_ClientOptions = new CClientOptions();
    SmartData::TokenManager::Get()->RegisterToken(L"ClientOptions", g_ClientOptions);
    SmartData::TokenManager::Get()->RegisterToken(L"DebugOptions", &g_ClientOptions->debugOptions);
    g_ClientOptionsSaved = new CClientOptions();
    g_ClientOptionsDefaults = new CClientOptions();
    g_ClientOptions->LoadFromDragonAgeIni();
    if (EclipseGame::Get()->GetVOLanguageOverride() != &NarrowTemp("")) {
        g_ClientOptions->attr140.Set(EclipseGame::Get()->GetVOLanguageOverride());
    }
    if (EclipseGame::Get()->GetLocaleOverride() != &NarrowTemp("")) {
        g_ClientOptions->attr118.Set(EclipseGame::Get()->GetLocaleOverride());
    }
    g_ClientOptions->CopyToSaved(false);
}

// From src/App/0x006CB8D0_CClientOptions_SetLastPlayedGame.cpp
// FUNCTION: 0x006CB8D0
void CClientOptions::SetLastPlayedGame(void* path)
{
    CClientOptions* self = g_ClientOptions;
    if (self != 0) {
        self->attr1A0.Set(*(const ECBase::ECString*)path);
        self->SaveToDragonAgeIni();
        self->CopyToSaved(true);
    }
}

// From src/App/0x007C4BD0_CClientOptions_GetCorpseLimit.cpp
// FUNCTION: 0x007C4BD0
int CClientOptions::GetCorpseLimit()
{
    int iVar2 = 0;
    int v = g_ClientOptions->graphicsDetailLevel.Get();
    switch (v) {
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
