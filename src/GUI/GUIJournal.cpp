// The original translation unit of the object 0x00707460..0x00709080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/GUIAchievementUnlocked.h"
#include "SmartData/IAttribute.h"
#include "ECBase/ECString.h"
#include "Resources.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUIAchievementUnlocked::s_classInfo = {-1, 0};

#pragma warning(disable : 4716)
#undef GetClassInfo
#undef RegisterClass

extern unsigned int DAT_00AF0468;

namespace Stand
{
class Prim
{
  public:
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~Prim();
    int pad[(0x8 - 4) / 4];
};

class Sec8
{
  public:
    virtual void OnNotify(void *m);
    int pad[(0x14 - 4) / 4];
};

class Sec1C
{
  public:
    virtual void OnNotifierDestroyed(void *a);
};

class Sec20
{
  public:
    virtual ~Sec20();
    int pad[(0xA0 - 4) / 4];
};

} // namespace Stand

#include "GUI/GUIJournal.h"
#include "CClientExoApp.h"
#include "Journal.h"
#include <string.h>

Messages::ClassInfo GUI::GUIJournal::s_classInfo = {-1, 0};

extern ECBase::ECString g_emptyString;

static __forceinline void RegisterJournalToken(GUI::GUIJournal *journal, const ECBase::ECString &name)
{
    SmartData::TokenManager *manager = SmartData::TokenManager::Get();
    unsigned int hash = Crc32Wide(name.c_str(), name.size());
    manager->SetObject(hash, journal);
    manager->tokens.SetMemberName(const_cast<ECBase::ECString *>(&name), hash);
}

static __forceinline void RegisterJournalAttribute(SmartData::IAttribute *attributes, SmartData::IAttribute *member,
                                                   const ECBase::ECString &name)
{
    unsigned int hash = Crc32Wide(name.c_str(), name.size());
    attributes->AddMember(hash, member);
    attributes->SetMemberName(const_cast<ECBase::ECString *>(&name), hash);
}

#include "GUI/GUIPopupLayer.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "IGUISystem.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "PopupData.h"
#include "ScriptDialogResultMessage.h"

template <class T, template <class> class Lookup>
static __forceinline void SetPopupAttribute(SmartData::Attribute<T, Lookup> &attribute,
                                            typename SmartData::AttributeArg<T>::Type value)
{
    attribute.Set(value);
}

// From src/GUI/0x00707460_GUI_GUIAchievementUnlocked_Close.cpp
// FUNCTION: 0x00707460
void GUI::GUIAchievementUnlocked::Close()
{
    GUI::GUIScene::Close();
    iconRes.Release();
    loaded = false;
}

// From src/GUI/0x00707480_GUI_GUIAchievementUnlocked_IsIconLoaded.cpp
// FUNCTION: 0x00707480
bool GUI::GUIAchievementUnlocked::IsIconLoaded()
{
    return iconRes.State() == 2;
}

// From src/GUI/0x007074A0_GUI_GUIAchievementUnlocked_SetAchievement.cpp
// FUNCTION: 0x007074A0
void GUI::GUIAchievementUnlocked::SetAchievement(const ECBase::ECString &name, const ECBase::ECString &description,
                                                 const ECBase::ECString &icon, float d)
{
    if (!loaded)
    {
        loaded = true;
        attr0C0.Set(name);
        attr0E8.Set(description);
        attr110.Set(icon.ToLowerAscii() + L".dds");
        attr138.Set(d);
        iconRes = Resources::FindNoWait(attr110.GetValueAddress(), DAT_00AF0468);
    }
}

// FUNCTION: 0x007075E0
GUI::GUIAchievementUnlocked::GUIAchievementUnlocked(const ECBase::ECString &title, const ECBase::ECString &text,
                                                    const ECBase::ECString &icon, float displayTime)
    : GUIScene(L"GUIAchievementUnlocked", L"GUIAchievementUnlocked", 7, 2, 0), attr0C0(), attr0E8(), attr110(),
      attr138(0.0f)
{
    loaded = false;
    SmartData::TokenManager::Get()->RegisterToken(L"GUIAchievementUnlocked", this);
    attr0C0.Set(title);
    attr0E8.Set(text);
    attr110.Set(icon.ToLowerAscii() + L".dds");
    attr138.Set(displayTime);
    AddNamedMember(L"Title", &attr0C0);
    AddNamedMember(L"Text", &attr0E8);
    AddNamedMember(L"Icon", &attr110);
    AddNamedMember(L"DisplayTime", &attr138);
}

// From src/GUI/0x00707A20_GUI_GUIAchievementUnlocked_GetClassInfo.cpp
// FUNCTION: 0x00707A20
Messages::ClassInfo *GUI::GUIAchievementUnlocked::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x00707A50_GUI_GUIAchievementUnlocked_RegisterClass.cpp
// FUNCTION: 0x00707A50
int GUI::GUIAchievementUnlocked::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// From src/GUI/0x00707A90_GUI_GUIAchievementUnlocked_GUIAchievementUnlocked.cpp
// FUNCTION: 0x00707A90
GUI::GUIAchievementUnlocked::GUIAchievementUnlocked(const GUIAchievementUnlocked &other)
    : GUIScene(other), attr0C0(other.attr0C0), attr0E8(other.attr0E8), attr110(other.attr110), attr138(other.attr138),
      iconRes(other.iconRes)
{
    loaded = other.loaded;
}

// From src/GUI/0x00707B80_GUI_GUIAchievementUnlocked_GUIAchievementUnlocked.cpp
// FUNCTION: 0x00707B80 GUI::GUIAchievementUnlocked::~GUIAchievementUnlocked
void EmitGUIAchievementUnlockedDestructor(GUI::GUIAchievementUnlocked *object)
{
    object->GUI::GUIAchievementUnlocked::~GUIAchievementUnlocked();
}

// From src/GUI/0x00707C20_GUI_GUIAchievementUnlocked_Clone.cpp
// FUNCTION: 0x00707C20
SmartData::SmartObject *GUI::GUIAchievementUnlocked::Clone()
{
    return new GUIAchievementUnlocked(*this);
}

// FUNCTION: 0x00707CB0
void GUI::GUIJournal::Close()
{
    GUIScene::Close();
    a120.Set(L"");
    a0c0.Set(L"");
    a258.Set(L"");
}

// FUNCTION: 0x00707DB0
void GUI::GUIJournal::GoToQuest(const ECBase::ECString &quest, unsigned char completed)
{
    a0c0.Set(quest);
    // The message supplies the serialized boolean as a byte.
    bool isCompleted;
    memcpy(&isCompleted, &completed, sizeof(isCompleted));
    b110.Set(isCompleted);
    a120.Set(g_emptyString);
    b248.Set(false);
    a258.Set(g_emptyString);
}

// FUNCTION: 0x00707E30
void GUI::GUIJournal::GoToCodex(const ECBase::ECString &codex)
{
    a0c0.Set(g_emptyString);
    b110.Set(false);
    a120.Set(codex);
    b248.Set(false);
    a258.Set(g_emptyString);
}

// FUNCTION: 0x00707EA0
void GUI::GUIJournal::GoToJournalPRCTab(const ECBase::ECString &contentId)
{
    a0c0.Set(g_emptyString);
    a120.Set(g_emptyString);
    b110.Set(false);
    b248.Set(true);
    a258.Set(contentId);
}

// FUNCTION: 0x00707F10
GUI::GUIJournal::~GUIJournal()
{
}

// FUNCTION: 0x00708080
Messages::ClassInfo *GUI::GUIJournal::GetClassInfo()
{
    return StaticClassInfo();
}

// The inherited return type is int. This override leaves EAX unspecified when
// already registered.
#pragma warning(push)
#pragma warning(disable : 4715 4716)

// FUNCTION: 0x007080B0
int GUI::GUIJournal::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            return SmartData::SmartObject::RegisterClass();
    }
}

#pragma warning(pop)

// FUNCTION: 0x007080F0
GUI::GUIJournal::GUIJournal(const GUIJournal &other)
    : GUIScene(other), a0c0(other.a0c0), a0e8(other.a0e8), b110(other.b110), a120(other.a120), a148(other.a148),
      a170(other.a170), a198(other.a198), a1c0(other.a1c0), a1e8(other.a1e8), a210(other.a210), a238(other.a238),
      b248(other.b248), a258(other.a258)
{
}

// FUNCTION: 0x00708280
void GUI::GUIJournal::OnShow()
{
    Journal *journal = g_clientExoApp->GetJournal();
    if (journal != 0)
    {
        const ECBase::ECString *group = journal->GetPlotGroup(a0c0.GetValueAddress());
        *a0e8.GetValueAddress() = *group;
        int codexGroup = journal->GetCodexGroup(a120.GetValueAddress());
        a148.GetValueAddress()->IntToWide(codexGroup);
        group = journal->GetPlotGroup(a170.GetValueAddress());
        *a198.GetValueAddress() = *group;
        group = journal->GetPlotGroup(a1c0.GetValueAddress());
        *a1e8.GetValueAddress() = *group;
        codexGroup = journal->GetCodexGroup(a210.GetValueAddress());
        *a238.GetValueAddress() = codexGroup;
    }
    GUIScene::OnShow();
}

// FUNCTION: 0x00708360
SmartData::SmartObject *GUI::GUIJournal::Clone()
{
    return new GUIJournal(*this);
}

// FUNCTION: 0x007083F0
GUI::GUIJournal::GUIJournal()
    : GUIScene(L"Journal", L"journal", 3, 10, 0), a0c0(ECBase::ECString()), a0e8(ECBase::ECString()), b110(false),
      a120(ECBase::ECString()), a148(ECBase::ECString()), a170(ECBase::ECString()), a198(ECBase::ECString()),
      a1c0(ECBase::ECString()), a1e8(ECBase::ECString()), a210(ECBase::ECString()), a238(0), b248(false),
      a258(ECBase::ECString())
{
    RegisterJournalToken(this, L"GUIJournal");
    RegisterJournalAttribute(this, &a0c0, L"NotificationQuest");
    RegisterJournalAttribute(this, &a0e8, L"NotificationQuestGroup");
    RegisterJournalAttribute(this, &b110, L"NotificationQuestIsCompleted");
    RegisterJournalAttribute(this, &a120, L"NotificationCodex");
    RegisterJournalAttribute(this, &a148, L"NotificationCodexGroup");
    RegisterJournalAttribute(this, &a170, L"LastSelectedQuest");
    RegisterJournalAttribute(this, &a198, L"LastSelectedQuestGroup");
    RegisterJournalAttribute(this, &a1c0, L"LastSelectedCompletedQuest");
    RegisterJournalAttribute(this, &a1e8, L"LastSelectedCompletedQuestGroup");
    RegisterJournalAttribute(this, &a210, L"LastSelectedCodex");
    RegisterJournalAttribute(this, &a238, L"LastSelectedCodexGroup");
    RegisterJournalAttribute(this, &b248, L"NotificationOpenPRCTab");
    RegisterJournalAttribute(this, &a258, L"NotificationContentID");
}

// FUNCTION: 0x00708C70
void GUI::GUIPopupLayer::ResetPopup()
{
    SetPopupAttribute(a0c0, L"");
    SetPopupAttribute(a0e8, 0);
    SetPopupAttribute(a0f8, 0);
    SetPopupAttribute(a108, L"");
    SetPopupAttribute(a140, 0);
    SetPopupAttribute(a150, L"");
    SetPopupAttribute(a178, L"");
    SetPopupAttribute(a1a0, L"");
    SetPopupAttribute(a1c8, L"");
    SetPopupAttribute(a1f0, 0);
    SetPopupAttribute(a200, 0);
    SetPopupAttribute(a210, L"");
    SetPopupAttribute(a238, L"");
    SetPopupAttribute(a260, L"");
    SetPopupAttribute(a288, L"");
    SetPopupAttribute(a2b0, L"");
    SetPopupAttribute(a2d8, L"");
    SetPopupAttribute(a300, L"");
    SetPopupAttribute(a328, L"");
    SetPopupAttribute(a350, 0);
    SetPopupAttribute(a360, 0);
    SetPopupAttribute(a370, static_cast<unsigned int>(-1));
    SetPopupAttribute(a130, 0);
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIPopupLayer, ScriptDialogResultMessage,
                                                        &GUI::GUIPopupLayer::HandleMessage>
    PopupResultHandler;

template <> inline PopupResultHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIPopupLayer::*Callback)(const ScriptDialogResultMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &GUI::GUIPopupLayer::HandleMessage_ScriptDialogResultMessage;
}

template <> void MessageFactoryRegistry::RegisterText<ScriptDialogResultMessage>(const ECBase::ECString &);

static __forceinline void RegisterPopupToken(const ECBase::ECString &name, GUI::GUIPopupLayer *layer)
{
    SmartData::TokenManager::Get()->RegisterToken(name, layer);
}

static __forceinline void RegisterPopupResultMessage(const ECBase::ECString &name)
{
    MessageFactoryRegistry::Get()->RegisterText<ScriptDialogResultMessage>(name);
}

// The compiler sees the int constructor's body while keeping its call out of
// line.
template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &initialValue) throw()
    : InternalStorage<int>(initialValue)
{
}

// Both scalar constructors let VC8 reuse the argument's temporary stack slot.
template <>
__declspec(noalias) SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::Attribute(
    const unsigned int &initialValue) throw();
