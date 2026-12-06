// The original translation unit of the object 0x006CB330..0x006D2790 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define LOCSTRING_ASSIGN
#include "PCH/GamePCH.h"
#include "CRules.h"
#include "CCCreature.h"
#include "CClientExoApp.h"

extern CRules *g_rules;

#include "SaveLoadProxy.h"
#include "SaveKeyFrameMessage.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Messages/Observer.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/InternalStorage.h"
#include "SetSaveLoadModeMessage.h"
#include "MessageRegistry.h"
#include "GameModeController.h"
#include "GameMode.h"
#include "CClientOptions.h"
#include "CCModule.h"
#include "TutorialControl.h"
#include "CCParty.h"
#include "SaveGame.h"
#include "SaveFileInfo.h"
#include "HeroInfo.h"
#include "DateTimeLocalization.h"
#include "C2DASource.h"
#include "GdaStore.h"
#include "DefaultSet.h"
#include "LocString.h"
#include "GUI/GUIManager.h"
#include "GUI/GUICharGen.h"
#include "IGUISystem.h"
#include "CCCreatureStats.h"
#include "CCPlayer.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "LoadExternalSaveMessage.h"
#include "RefreshHeroesMessage.h"
#include "RefreshHeroesForImportMessage.h"
#include "DeleteHeroMessage.h"
#include "ResumeGameMessage.h"
#include "DeleteSaveGameMessage.h"
#include "SelectHeroMessage.h"
#include "SaveGameMessage.h"
#include "LoadGameMessage.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECFileAccess/FileAccess.h"
#include <string.h>
#include "Gff4/FieldIds.h"
#include "Game/ScriptConstants.h"

Messages::ClassInfo SaveLoadProxy::s_classInfo = {-1, 0};

Messages::ClassInfo RefreshHeroesMessage::s_classInfo = {-1, 0};

unsigned int RefreshHeroesMessage::GetType::s_guard;

Messages::ClassInfo RefreshHeroesForImportMessage::s_classInfo = {-1, 0};

unsigned int RefreshHeroesForImportMessage::GetType::s_guard;

Messages::ClassInfo SelectHeroMessage::s_classInfo = {-1, 0};

unsigned int SelectHeroMessage::GetType::s_guard;

namespace
{
enum SaveKind
{
    ManualSave = 0,
    AutoSave = 1,
    QuickSave = 2,
    PostCampaignSave = 3,
};

} // namespace

inline Messages::Private::MessageHandler::MessageHandler()
{
}

#undef GetClassInfo
#undef RegisterClass

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

extern CClientOptions *g_ClientOptions;

extern ECBase::ECString g_emptyString;

template <> bool *SmartData::Attribute<bool>::GetValueAddress();
template <> int SmartData::Attribute<int>::Get() const throw();
template <> ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress();
template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::~Attribute();
template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(const ECBase::ECString &);
template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(const Attribute &);
template <> SmartData::Attribute<int, SmartData::NoMemberLookup>::~Attribute();
template <> SmartData::Attribute<int, SmartData::NoMemberLookup>::Attribute(const int &) throw();
template <> SmartData::Attribute<int, SmartData::NoMemberLookup>::Attribute(const Attribute &) throw();
template <> SmartData::Attribute<bool, SmartData::NoMemberLookup>::~Attribute();
template <> SmartData::Attribute<bool, SmartData::NoMemberLookup>::Attribute(const bool &) throw();
template <> SmartData::Attribute<bool, SmartData::NoMemberLookup>::Attribute(const Attribute &) throw();
template <> SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::~Attribute();
template <> ECBase::ECDynArray<ECBase::ECString>::ECDynArray(unsigned int);

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(false)
{
}

template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::clear();

template <>
inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()
    : first(), second()
{
}

template <>
inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::front(
    Cursor *cursor)
{
    if (empty())
    {
        cursor->second = false;
        return &defaultValue;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}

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

namespace ECFileAccess
{
bool __cdecl FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                       ECBase::ECList<DirectoryEntry> &files, bool sort);

bool __cdecl DeleteTree(const ECBase::ECString &path, bool a, bool b, bool c, bool d);

} // namespace ECFileAccess

__forceinline const wchar_t *WideText(const ECBase::ECString &text)
{
    return text.c_str();
}

// SaveEntry vectors call the VC8 cleanup routine out of line.
template __declspec(noinline) std::vector<SaveLoadProxy::SaveEntry>::~vector();

template <> __forceinline ECBase::ECDynArray<SaveLoadProxy::SaveEntry>::~ECDynArray()
{
}

// 0x006CB5D0 (86 bytes): copies SaveEntry fields without the alignment padding at +0x24/+0x4C,
// keeping the random-access _Copy_opt wrapper (0x006CB980, 88 bytes) from inlining it.
template <>
inline __declspec(noinline) SaveLoadProxy::SaveEntry
    *__cdecl std::_Copy_opt<SaveLoadProxy::SaveEntry *, SaveLoadProxy::SaveEntry *, std::forward_iterator_tag>(
        SaveLoadProxy::SaveEntry *_First, SaveLoadProxy::SaveEntry *_Last, SaveLoadProxy::SaveEntry *_Dest,
        std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
    {
        _Dest->first = _First->first;
        _Dest->slot = _First->slot;
        _Dest->kind = _First->kind;
        _Dest->timestamp = _First->timestamp;
        _Dest->second = _First->second;
    }
    return _Dest;
}

// FUNCTION: 0x006CB330
unsigned char SaveLoadProxy::KeyFrameTimer(float dt)
{
    unsigned char r = 0;
    keyFrameSeconds = keyFrameSeconds + dt;
    if (keyFrameSeconds > 0.5f)
    {
        keyFrameSeconds = 0;
        r = 1;
    }
    return r;
}

// From src/Save/0x006CB370_SaveLoadProxy_HandleMessage_SaveKeyFrameMessage.cpp
// FUNCTION: 0x006CB370
bool SaveLoadProxy::HandleMessage(const SaveKeyFrameMessage &)
{
    keyFrameSeconds = 0;
    return true;
}

// From src/Save/0x006CB380_SaveLoadProxy_SaveEntry_SaveEntry.cpp
// FUNCTION: 0x006CB380
inline SaveLoadProxy::SaveEntry::SaveEntry()
{
}

// From src/Save/0x006CB3D0_SaveLoadProxy_SaveEntry_SaveEntry.cpp
// FUNCTION: 0x006CB3D0
inline SaveLoadProxy::SaveEntry::~SaveEntry()
{
}

// From
// src/Save/0x006CB4F0_SaveLoadProxy_SaveEntry_SaveEntry_constSaveLoadProxy_SaveEntry.cpp
// FUNCTION: 0x006CB430
void *RefreshHeroesMessage::GetType()
{
    if ((RefreshHeroesMessage::GetType::s_guard & 1) == 0)
    {
        RefreshHeroesMessage::GetType::s_guard = RefreshHeroesMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x006CB470
void *RefreshHeroesForImportMessage::GetType()
{
    if ((RefreshHeroesForImportMessage::GetType::s_guard & 1) == 0)
    {
        RefreshHeroesForImportMessage::GetType::s_guard = RefreshHeroesForImportMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x006CB4B0
void *SelectHeroMessage::GetType()
{
    if ((SelectHeroMessage::GetType::s_guard & 1) == 0)
    {
        SelectHeroMessage::GetType::s_guard = SelectHeroMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x006CB4F0
SaveLoadProxy::SaveEntry::SaveEntry(const SaveEntry &other)
    : first(other.first), slot(other.slot), kind(other.kind), timestamp(other.timestamp), second(other.second)
{
}

// From src/Save/0x006CB690_SaveLoadProxy_StaticClassInfo.cpp
// FUNCTION: 0x006CB690
inline __declspec(noinline) Messages::ClassInfo *SaveLoadProxy::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// From src/Save/0x006CB6F0_SaveLoadProxy_PublishSavingEnabled.cpp
// FUNCTION: 0x006CB6F0
void SaveLoadProxy::PublishSavingEnabled()
{
    savingEnabled.Set(savingAllowed);
    CCModule *m = g_clientExoApp->GetModule();
    if (m != 0)
    {
        m = g_clientExoApp->GetModule();
        if (m->field_0x498 != 0 && m->field_0x498->trainingMode != 0)
        {
            savingEnabled.Set(0);
        }
    }
}

// From src/Save/0x006CB740_SaveLoadProxy_CanSaveOrLoad.cpp
// FUNCTION: 0x006CB740
bool SaveLoadProxy::CanSaveOrLoad()
{
    bool result = false;
    GameModeController *gmc = g_clientExoApp->gameModeController;
    if (gmc != 0)
    {
        if (!gmc->HasLoadingRequest())
        {
            if (!gmc->IsLoading())
            {
                result = true;
            }
            else
            {
                GameMode *m = gmc->modes[ScriptConst::GM_LOADING];
                if (m != 0)
                {
                    short k = m->GetLoadKind();
                    if (k != 2 && k != 3)
                    {
                        result = true;
                    }
                }
            }
        }
    }
    return result;
}

// From src/Save/0x006CB7A0_SaveLoadProxy_ScreenshotPath.cpp
// FUNCTION: 0x006CB7A0
ECBase::ECString SaveLoadProxy::ScreenshotPath(const ECBase::ECString &character, int slot, int kind, bool checkExists)
{
    ECBase::ECString result = SaveGame::SlotFolder(character, slot, kind) + L"\\" + L"screen.dds";
    if (checkExists)
    {
        ECFileAccess::FileAccess fa(result, DAT_00AF0444, DAT_00AF0458, 2);
        if (fa.handle == INVALID_HANDLE_VALUE)
        {
            result.Assign(L"");
        }
    }
    return result;
}

#pragma inline_depth(255)

template <> void DefaultSet<int>::Insert(const int *value);

template <> bool DefaultSet<int>::Contains(const int *key);

// FUNCTION: 0x006CB8D0
void SaveLoadProxy::SetLastPlayedGame(ECBase::ECString *path)
{
    CClientOptions *self = g_ClientOptions;
    if (self != 0)
    {
        self->attr1A0.Set(*path);
        self->SaveToDragonAgeIni();
        self->CopyToSaved(true);
    }
}

#pragma inline_depth()

// From src/Save/0x006CB910_SaveLoadProxy_CanOpenForRead.cpp
// FUNCTION: 0x006CB910
bool SaveLoadProxy::CanOpenForRead(void *path)
{
    ECFileAccess::FileAccess local(*static_cast<ECBase::ECString *>(path), DAT_00AF0444, DAT_00AF0458, 2);
    return local.handle != INVALID_HANDLE_VALUE;
}

// FUNCTION: 0x006CB950 ECBase::ECDynArray<?>::At

// From src/Save/0x006CBA90_SaveLoadProxy_SetFlag_0x170.cpp
// FUNCTION: 0x006CBA90
void SaveLoadProxy::SetFlag_0x170(bool value)
{
    *importItemIssues.GetValueAddress() = value;
    importItemIssues.NotifyObservers();
}

// From
// src/Save/0x006CBAC0_SaveLoadProxy_HandleMessage_LoadExternalSaveMessage.cpp
// FUNCTION: 0x006CBAC0
bool SaveLoadProxy::HandleMessage(const LoadExternalSaveMessage &message)
{
    if (CanSaveOrLoad())
    {
        if (mode.Get() != 1)
        {
            g_clientExoApp->LoadGameFromFile(const_cast<ECBase::ECString *>(&message.name));
        }
    }
    return true;
}

// FUNCTION: 0x006CBB00
SaveFileInfo::~SaveFileInfo()
{
}

// FUNCTION: 0x006CBC20
HeroInfo::~HeroInfo()
{
}

// From
// src/Save/0x006CBD70_SaveLoadProxy_RegisterHandler_LoadExternalSaveMessage.cpp
// FUNCTION: 0x006CBD70
void SaveLoadProxy::RegisterHandler_LoadExternalSaveMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, LoadExternalSaveMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const LoadExternalSaveMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((LoadExternalSaveMessage::GetType::s_guard & 1) == 0)
    {
        LoadExternalSaveMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadExternalSaveMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &LoadExternalSaveMessage::s_classInfo, h);
}

template <class T> struct DynArrayBounds
{
    T *first;
    T *last;
};

template <class T> __forceinline const DynArrayBounds<T> &GetDynArrayBounds(const ECBase::ECDynArray<T> &arr)
{
    return reinterpret_cast<const DynArrayBounds<T> &>(const_cast<ECBase::ECDynArray<T> &>(arr).RawFirstRef());
}

template <class T> __forceinline unsigned DynArrayGetCount(const DynArrayBounds<T> &range)
{
    return range.first == 0 ? 0 : static_cast<unsigned>(range.last - range.first);
}

template <class T> __forceinline unsigned DynArrayGetCount(const ECBase::ECDynArray<T> &arr, T *begin)
{
    return begin == 0 ? 0 : static_cast<unsigned>(arr.RawLast() - begin);
}

template <class T> __forceinline T &DynArrayElementAt(ECBase::ECDynArray<T> &arr, unsigned index, T *begin)
{
    if (!(index < DynArrayGetCount(arr, begin)))
        _invalid_parameter_noinfo();
    return arr.RawFirst()[index];
}

template <class T> __forceinline T &DynArrayAt(ECBase::ECDynArray<T> &arr, unsigned index, T *begin)
{
    if (begin && index < DynArrayGetCount(arr, begin))
        return DynArrayElementAt(arr, index, begin);
    return ECBase::ECDynArray<T>::s_default;
}

template <class T> __forceinline T *AttrValuePtr(SmartData::Attribute<T> *attr)
{
    return attr ? &attr->value : 0;
}

template <class T> __forceinline const Messages::Observable *AttrObsPtr(const SmartData::Attribute<T> *attr)
{
    return attr ? static_cast<const Messages::Observable *>(attr) : 0;
}

// From
// src/Save/0x006CBDF0_SaveLoadProxy_RegisterHandler_SaveKeyFrameMessage.cpp
// FUNCTION: 0x006CBDF0
void SaveLoadProxy::RegisterHandler_SaveKeyFrameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SaveKeyFrameMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006CBDF0;
    Handler_0x006CBDF0 *h = (Handler_0x006CBDF0 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006CBDF0::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const SaveKeyFrameMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((SaveKeyFrameMessage::GetType::s_guard & 1) == 0)
    {
        SaveKeyFrameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SaveKeyFrameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &SaveKeyFrameMessage::s_classInfo, h);
}

// From src/Save/0x006CBF10_SaveLoadProxy_ChooseHero.cpp
// FUNCTION: 0x006CBF10
void SaveLoadProxy::ChooseHero()
{
    ECBase::ECDynArray<HeroInfo *> *heroes = heroList.GetValueAddress();
    if (DynArrayGetCount(GetDynArrayBounds(*heroes)) != 0)
    {
        SmartData::Attribute<ECBase::ECString> *source = &DynArrayAt(*heroes, 0, heroes->RawFirst())->m70;
        currentHero.value = *AttrValuePtr(source);
        currentHero.observers = AttrObsPtr(source)->observers;
        currentHeroDir.Set(DynArrayAt(*heroes, 0, heroes->RawFirst())->m98);
    }
    CCParty *party = g_clientExoApp->GetParty();
    if (party != 0)
    {
        CClientExoApp *app = g_clientExoApp;
        CCObject *obj = app->GetObjectById(party->GetHero());
        if (obj != 0)
        {
            ECBase::ECString *name = obj->nameAttribute.GetValueAddress()->GetText();
            currentHero.Set(*name);
            currentHeroDir.Set(g_clientExoApp->saveGame->characterFolderName);
        }
    }
}

// From src/Save/0x006CC040_SaveLoadProxy_ReadMetaTimePlayed.cpp
// FUNCTION: 0x006CC040
void SaveLoadProxy::ReadMetaTimePlayed(Gff4::StructReader reader, void *dest)
{
    unsigned int local_14;
    unsigned int local_10[4];
    local_14 = 0;
    void *field = reader.GetTemplateView(&local_10[0])->FindFieldById(Gff4::FieldId::SavegameMetaTimePlayed);
    int seconds = reader.ReadDword((unsigned int *)field, &local_14);
    DateTimeLocalization::FormatElapsedTime(seconds, (ECBase::ECString *)dest);
}

// From src/Save/0x006CC130_SaveLoadProxy_ReadMetaAreaName.cpp
// FUNCTION: 0x006CC090
void HeroInfo::ReadMetaName(Gff4::StructReader reader, ECBase::ECString *dest)
{
    *dest = reader.ReadWStringById(0x41a7, L"");
}

// FUNCTION: 0x006CC130
void SaveLoadProxy::ReadMetaAreaName(Gff4::StructReader reader, void *dest)
{
    *static_cast<ECBase::ECString *>(dest) = reader.ReadWStringById(Gff4::FieldId::SavegameMetaAreaName, L"");
}

// From src/Save/0x006CC1D0_SaveLoadProxy_ReadMetaSaveName.cpp
// FUNCTION: 0x006CC1D0
void SaveLoadProxy::ReadMetaSaveName(Gff4::StructReader reader, void *dest)
{
    *static_cast<ECBase::ECString *>(dest) = reader.ReadWStringById(Gff4::FieldId::SavegameMetaSaveName, L"");
}

// From src/Save/0x006CC270_SaveLoadProxy_ReadMetaStoryText.cpp
// FUNCTION: 0x006CC270
void SaveLoadProxy::ReadMetaStoryText(Gff4::StructReader reader, void *dest)
{
    *static_cast<ECBase::ECString *>(dest) =
        reader.ReadWStringById(Gff4::FieldId::SavegameJournalStoryText, ECBase::ECString());
}

template <class T> struct SaveArrayView
{
    struct Bounds
    {
        T *first;
        T *last;
    };
    int unk0;
    Bounds storage;

    __forceinline unsigned GetCount(const Bounds &range) const
    {
        return range.first == 0 ? 0 : static_cast<unsigned>(range.last - range.first);
    }

    __forceinline unsigned GetCount(T *begin) const
    {
        return begin == 0 ? 0 : static_cast<unsigned>(storage.last - begin);
    }

    __forceinline T &ElementAt(unsigned index, T *begin)
    {
        if (!(index < GetCount(begin)))
            _invalid_parameter_noinfo();
        return storage.first[index];
    }

    __forceinline T &At(unsigned index, T *begin)
    {
        if (begin && index < GetCount(begin))
            return ElementAt(index, begin);
        return ECBase::ECDynArray<T>::s_default;
    }
};

// From src/Save/0x006CC300_SaveLoadProxy_ReadMetaClass.cpp
// FUNCTION: 0x006CC300
void SaveLoadProxy::ReadMetaClass(Gff4::StructReader reader, void *destLocString, unsigned int *volatile outClassId)
{
    Gff4::TemplateView buf;
    LocString *d;
    d = LocString().CopyTo((LocString *)destLocString);
    destLocString = 0;
    void *field = reader.GetTemplateView(&buf)->FindFieldById(Gff4::FieldId::SavegameMetaClass);
    unsigned int value = reader.ReadDword(field, (unsigned int *)&destLocString);
    unsigned int *id = outClassId;
    *id = value;
    C2DASource *table = g_rules->gdaStore->FindTable(3);
    if (table != 0)
    {
        if (table->GetIntByRowId(*id, 0x3273f70d, (int *)&outClassId))
        {
            *d = LocString((unsigned int)outClassId);
        }
    }
}

// From src/Save/0x006CC8C0_SaveLoadProxy_FindResumePath.cpp
// FUNCTION: 0x006CC440
void HeroInfo::ReadMetaRace(Gff4::StructReader reader, LocString *dest)
{
    LocString *out = LocString().CopyTo(dest);
    dest = 0;

    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(0x41a5);
    int rowId = reader.ReadDword(field, reinterpret_cast<unsigned int *>(&dest));
    C2DASource *table = g_rules->gdaStore->FindTable(0x5);
    if (table != 0)
    {
        int value;
        if (table->GetIntByRowId(rowId, 0xb22d0123, &value))
        {
            *out = LocString(value);
        }
    }
}

// FUNCTION: 0x006CC570
void HeroInfo::ReadMetaGender(Gff4::StructReader reader, LocString *dest)
{
    LocString *out = LocString().CopyTo(dest);
    dest = 0;

    Gff4::TemplateView view;
    Gff4::Field *field = reader.GetTemplateView(&view)->FindFieldById(0x41a4);
    int rowId = reader.ReadDword(field, reinterpret_cast<unsigned int *>(&dest));
    C2DASource *table = g_rules->gdaStore->FindTable(0x5c);
    if (table != 0)
    {
        int value;
        if (table->GetIntByRowId(rowId, 0xb22d0123, &value))
        {
            *out = LocString(value);
        }
    }
}

// FUNCTION: 0x006CC6A0
void HeroInfo::ReadMetaBackground(Gff4::StructReader reader, LocString *dest)
{
    LocString *out = LocString().CopyTo(dest);
    char buffer[4];
    *(unsigned int *)buffer = 0;
    void *field;
    {
        Gff4::TemplateView view;
        field = ((Gff4::TemplateView *)reader.GetTemplateView(&view))->FindFieldById(0x41a5);
    }
    int id1 = reader.ReadDword((unsigned int *)field, (unsigned int *)buffer);
    *(unsigned int *)buffer = 0;
    {
        Gff4::TemplateView view;
        field = ((Gff4::TemplateView *)reader.GetTemplateView(&view))->FindFieldById(0x41a6);
    }
    int rowId = reader.ReadDword((unsigned int *)field, (unsigned int *)buffer);
    C2DASource *t1 = (C2DASource *)g_rules->gdaStore->FindTable(5);
    C2DASource *t2 = (C2DASource *)g_rules->gdaStore->FindTable(0xd2);
    if (t1 != 0 && t2 != 0)
    {
        ECBase::ECString key;
        if (t1->GetStringByRowId(id1, 0xb49ca166, &key))
        {
            int value;
            bool ok = (unsigned char)t2->GetIntByRowId(rowId, key.ToLowerAscii().Crc32(), &value) != 0;
            if (ok)
            {
                *out = LocString(value);
            }
        }
    }
}

#pragma inline_depth(255)

static __forceinline void RegisterSaveMember(SaveFileInfo &info, const ECBase::ECString &name,
                                             SmartData::IAttribute *member, int &id)
{
    id = Crc32Wide(name.c_str(), name.size());
    info.AddMember(id, member);
    info.SetMemberName((void *)&name, id);
}

#pragma inline_depth(0)

// FUNCTION: 0x006CC8C0
bool SaveLoadProxy::FindResumePath(ECBase::ECString *outPath)
{
    bool found = false;
    if (g_ClientOptions)
    {
        *outPath = *g_ClientOptions->attr1A0.GetValueAddress();
        found = CanOpenForRead(outPath);
    }
    if (!found)
    {
        __pragma(inline_depth(255)) SaveArrayView<SaveFileInfo *> &saves =
            reinterpret_cast<SaveArrayView<SaveFileInfo *> &>(*saveFileList.GetValueAddress());
        if (saves.GetCount(saves.storage))
        {
            int slot = saves.At(0, saves.storage.first)->slot.Get();
            int kind = saves.At(0, static_cast<SaveFileInfo **const volatile &>(saves.storage.first))->saveType.Get();
            __pragma(inline_depth(0)) *outPath = SaveGame::FindSave(*currentHeroDir.GetValueAddress(), slot, kind);
            return CanOpenForRead(outPath);
        }
    }
    return found;
}

#pragma inline_depth(255)

// FUNCTION: 0x006CCA00
SaveFileInfo::SaveFileInfo(int slotValue, int saveTypeValue, unsigned int low, unsigned int high,
                           const ECBase::ECString &screenshotValue)
    : keyLow(low), keyHigh(high), slot(slotValue), saveType((slotValue = saveTypeValue, slotValue)), name(),
      classID((slotValue = 0, slotValue)), area(), story(), screenshot(screenshotValue), timePlayed(), lastPlayed()
{
    RegisterSaveMember(*this, L"Slot", &slot, slotValue);
    AddNamedMember(L"SaveType", &saveType);
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"ClassID", &classID);
    AddNamedMember(L"Area", &area);
    AddNamedMember(L"Story", &story);
    AddNamedMember(L"Screenshot", &screenshot);
    AddNamedMember(L"TimePlayed", &timePlayed);
    AddNamedMember(L"LastPlayed", &lastPlayed);
}

// FUNCTION: 0x006CCF30
HeroInfo::HeroInfo(ECBase::ECString name, unsigned __int64 time)
    : timestampLow(static_cast<unsigned int>(time)), timestampHigh(static_cast<int>(time >> 32)), m60(0),
      m70(ECBase::ECString()), m98(name), mB4(static_cast<const TlkString &>(LocString())), mE8(0),
      mF8(static_cast<const TlkString &>(LocString())), m12C(static_cast<const TlkString &>(LocString())),
      m160(static_cast<const TlkString &>(LocString())), m194(ECBase::ECString()), m1BC(ECBase::ECString()),
      m1E4(ECBase::ECString()), m20C(ECBase::ECString())
{
    AddNamedMember(L"Level", &m60);
    AddNamedMember(L"Name", &m70);
    AddNamedMember(L"Class", &mB4);
    AddNamedMember(L"ClassID", &mE8);
    AddNamedMember(L"Race", &mF8);
    AddNamedMember(L"Gender", &m12C);
    AddNamedMember(L"Background", &m160);
    AddNamedMember(L"LastPlayed", &m194);
    AddNamedMember(L"TimePlayed", &m1BC);
    AddNamedMember(L"LastLocation", &m20C);
    AddNamedMember(L"Screenshot", &m1E4);
}

// FUNCTION: 0x006CD760
template <> inline __declspec(noinline) bool DefaultSet<int>::Contains(const int *key)
{
    return set.find(*key) != set.end();
}

// An attribute's value reset in place; the pointer stays for the reads below.
template <class A, class T> static __forceinline T *ResetValue(A &attribute, T value)
{
    T *p = attribute.GetValueAddress();
    *p = value;
    return p;
}

template <class A> static __forceinline LocString *ResetText(A &attribute, const LocString &value)
{
    return value.CopyTo(attribute.GetValueAddress());
}

static __forceinline unsigned int ReadDwordOr(Gff4::StructReader &reader, Gff4::Field *field, unsigned int value)
{
    return reader.ReadDword(field, &value);
}

// FUNCTION: 0x006CD7A0 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006CD820 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromAttribute

// FUNCTION: 0x006CD870
template <>
inline void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<SaveFileInfo *> >::GetMemberName(
    ECBase::ECDynArray<SaveFileInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006CD8F0 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x006CD910 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006CD940
template <> inline void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<SaveFileInfo *> >::GetValue()
{
    SaveFileInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x006CDA00 SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006CDA80
template <>
inline void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<HeroInfo *> >::GetMemberName(
    ECBase::ECDynArray<HeroInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006CDB00
template <> inline void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo *> >::GetValue()
{
    HeroInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x006CDB40 SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x006CDB60 SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x006CDE50
void SaveLoadProxy::FindNewestSaveOfKind(const ECBase::ECString &dir, int kind, long *outSlot, int *outKind,
                                         unsigned __int64 *bestTime, ECBase::ECString *outPath)
{
    ECBase::ECString prefix = SaveGame::SlotPrefix(kind);
    unsigned int prefixLen = prefix.length();
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(dir, prefix + L"*", files, true);

    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
    files.front(&it);
    while (it.second)
    {
        ECBase::ECString folder;
        ECBase::ECList<ECFileAccess::DirectoryEntry> innerFiles((ECFileAccess::DirectoryEntry()));
        ECFileAccess::DirectoryEntry &dirEntry = it.second ? *it.first : files.defaultValue;
        if (dirEntry.isDirectory)
        {
            innerFiles.clear();
            ECBase::ECString::Format(&folder, L"%ls\\%ls", dir.c_str(), dirEntry.name.c_str());
            ECFileAccess::FindFiles(folder, L"*.das", innerFiles, true);
            ECFileAccess::DirectoryEntry &fileEntry = innerFiles.front();
            if (!fileEntry.isDirectory && fileEntry.fileSize > 0 && fileEntry.lastWriteTime > *bestTime)
            {
                ECBase::ECString slotStr = dirEntry.name.CheckedSubstring(prefixLen, (unsigned)-1);
                *outSlot = slotStr.WideToLongSigned();
                *outKind = kind;
                *bestTime = fileEntry.lastWriteTime;
                *outPath = folder + L"\\" + fileEntry.name;
            }
        }
        files.GetNext(&it);
    }
}

// FUNCTION: 0x006CE7A0
template <> inline __declspec(noinline) void DefaultSet<int>::Insert(const int *value)
{
    set.insert(*value);
}

// FUNCTION: 0x006CE8E0 SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006CE9D0
void SaveLoadProxy::ClearHeroList()
{
    heroList.GetValueAddress()->DestroyAll(0);
    heroList.NotifyObservers();
}

// FUNCTION: 0x006CEA00
void SaveLoadProxy::AddHero(const ECBase::ECString &name, __int64 time, Gff4::StructReader reader, int slot, int kind)
{
    HeroInfo *hero = new HeroInfo(name, time);
    DateTimeLocalization::FormatDateAndTime(time, hero->m194.GetValueAddress());
    hero->m1E4.Set(ScreenshotPath(name, slot, kind, true));
    ECBase::ECString *__restrict timePlayed = ResetValue(hero->m1BC, ECBase::ECString(""));
    ECBase::ECString *__restrict heroName = ResetValue(hero->m70, ECBase::ECString(""));
    LocString *__restrict className = ResetText(hero->mB4, LocString());
    int *classId = hero->mE8.GetValueAddress();
    *classId = -1;
    LocString *__restrict gender = ResetText(hero->m12C, LocString());
    LocString *__restrict race = ResetText(hero->mF8, LocString());
    LocString *__restrict background = ResetText(hero->m160, LocString());
    ECBase::ECString *area = hero->m20C.GetValueAddress();
    area->Assign(L"");
    int *level = hero->m60.GetValueAddress();
    *level = -1;
    if (reader.dataPtr)
    {
        // The HeroInfo readers (0x006CC090..0x006CC6A0) get the proxy in ECX.
        ReadMetaTimePlayed(reader, timePlayed);
        reinterpret_cast<HeroInfo *>(this)->ReadMetaName(reader, heroName);
        ReadMetaClass(reader, className, reinterpret_cast<unsigned int *>(classId));
        reinterpret_cast<HeroInfo *>(this)->ReadMetaGender(reader, gender);
        reinterpret_cast<HeroInfo *>(this)->ReadMetaRace(reader, race);
        reinterpret_cast<HeroInfo *>(this)->ReadMetaBackground(reader, background);
        ReadMetaAreaName(reader, area);
        Gff4::TemplateView view;
        *level = ReadDwordOr(reader, reader.GetTemplateView(&view)->FindFieldById(Gff4::FieldId::SavegameMetaLevel), 0);
    }
    if (hero->m70.GetValueAddress()->size() == 0)
        *heroName = name;
    ECBase::ECDynArray<HeroInfo *> *heroes = heroList.GetValueAddress();
    unsigned int count = heroes->InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        HeroInfo *other = *heroes->GetOrDefault(i);
        if (time > *reinterpret_cast<const __int64 *>(&other->timestampLow))
        {
            heroes->InsertAt(hero, i);
            return;
        }
    }
    heroes->push_back(hero);
}

// FUNCTION: 0x006CEFF0
void SaveLoadProxy::GatherCharacterFolders(ECBase::ECDynArray<SaveEntry> &out)
{
    ECBase::ECString players = SaveGame::PlayersFolder();
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(players, L"*", files, true);
    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor cursor;
    files.front(&cursor);
    while (cursor.second)
    {
        const ECBase::ECString &directory = (cursor.second ? *cursor.first : files.defaultValue).name;
        long slot = -1;
        int kind = ManualSave;
        unsigned __int64 time = 0;
        ECBase::ECString path;
        ECBase::ECString saves = players + directory + L"\\" + L"Saves";
        FindNewestSaveOfKind(saves, ManualSave, &slot, &kind, &time, &path);
        FindNewestSaveOfKind(saves, AutoSave, &slot, &kind, &time, &path);
        FindNewestSaveOfKind(saves, QuickSave, &slot, &kind, &time, &path);
        FindNewestSaveOfKind(saves, PostCampaignSave, &slot, &kind, &time, &path);
        const long newestSlot = slot;
        if (newestSlot != -1)
        {
            SaveEntry entry;
            entry.first = directory;
            entry.kind = kind;
            entry.slot = newestSlot;
            entry.timestamp = time;
            entry.second = path;
            out.push_back(entry);
        }
        files.GetNext(&cursor);
    }
}

// FUNCTION: 0x006CF390 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// From src/Save/0x006CF4E0_SaveLoadProxy_ClearSaves.cpp
// FUNCTION: 0x006CF4E0
void SaveLoadProxy::ClearSaves()
{
    nextManualSlot.Set(-1);
    nextAutoSlot.Set(-1);
    nextQuickSlot.Set(-1);
    nextPostCampaignSlot.Set(-1);
    saveFileList.GetValueAddress()->DestroyAll(0);
    saveFileList.NotifyObservers();
}

// From src/Save/0x006CF550_SaveLoadProxy_AddSaveFileInfo.cpp
// FUNCTION: 0x006CF550
void SaveLoadProxy::AddSaveFileInfo(int number, int kind, const ECBase::ECString &fileName, unsigned __int64 timeVal,
                                    Gff4::StructReader meta, const ECBase::ECString &screenshotPath)
{
    SmartData::Attribute<int> &saveMode = mode;
    SaveFileInfo *info = new SaveFileInfo(number, kind, static_cast<unsigned int>(timeVal),
                                          static_cast<unsigned int>(timeVal >> 32), screenshotPath);
    SaveFileInfo *selected = info;

    ECBase::ECString prefix, separator;
    switch (kind)
    {
    case ManualSave:
        prefix.Assign(L"");
        break;
    case AutoSave:
        prefix = *LocString(0x618db).GetText();
        break;
    case QuickSave:
        prefix = *LocString(0x52173).GetText();
        break;
    case PostCampaignSave:
        prefix = *LocString(0x6074a).GetText();
        break;
    default:
        return;
    }

    ECBase::ECString::Format(&separator, L" (%d) - ", number);
    if (meta.dataPtr)
    {
        ECBase::ECString area(g_emptyString);
        ReadMetaAreaName(meta, &area);
        ECBase::ECString name(g_emptyString);
        ReadMetaSaveName(meta, &name);

        if (area.size())
            *selected->area.GetValueAddress() = area;

        const wchar_t *title = name != &g_emptyString   ? WideText(name)
                               : area != &g_emptyString ? WideText(area)
                                                        : WideText(fileName);
        ECBase::ECString::Format(selected->name.GetValueAddress(), L"%ls%ls%ls", WideText(prefix),
                                 prefix != &g_emptyString ? WideText(separator) : L"", title);
        ReadMetaTimePlayed(meta, selected->timePlayed.GetValueAddress());
        if (saveMode.Get() == 2)
            ReadMetaStoryText(meta, selected->story.GetValueAddress());

        LocString className;
        ReadMetaClass(meta, &className, (unsigned int *)selected->classID.GetValueAddress());
    }
    else
    {
        ECBase::ECString::Format(selected->name.GetValueAddress(), L"%ls%ls%ls", WideText(prefix),
                                 prefix != &g_emptyString ? WideText(separator) : L"", WideText(fileName));
    }

    DateTimeLocalization::FormatDateAndTime(timeVal, selected->lastPlayed.GetValueAddress());
    ECBase::ECDynArray<SaveFileInfo *> &saves = *saveFileList.GetValueAddress();
    unsigned int count = saves.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        SaveFileInfo *existing = saves[i];
        if (static_cast<__int64>(timeVal) > *reinterpret_cast<const __int64 *>(&existing->keyLow))
        {
            saves.InsertAt(info, i);
            return;
        }
    }
    saves.push_back(info);
}

static __forceinline C2DASource *FindNamedTable(const ECBase::ECString &name)
{
    GdaStore *store = g_rules->gdaStore;
    return store->FindTableByName(const_cast<ECBase::ECString *>(&name));
}

typedef ECBase::ECDynArray<SaveLoadProxy::SaveEntry> SaveFolderList;

// ECDynArray's checked element access with the element's byte offset carried
// by the caller's loop. The exe keeps that offset in its own stack slot beside
// the index and adds it to the start as `start + offset`; the compiler's own
// strength reduction of `start[index]` emits the two operands the other way
// round.
static __forceinline SaveLoadProxy::SaveEntry &FolderAt(SaveFolderList &folders, unsigned index, unsigned offset)
{
    if (index < folders.InlineSize())
    {
        if (!(index < folders.InlineSize()))
            _invalid_parameter_noinfo();
        return *reinterpret_cast<SaveLoadProxy::SaveEntry *>(reinterpret_cast<char *>(folders.RawFirst()) + offset);
    }
    return SaveFolderList::s_default;
}

// FUNCTION: 0x006CFB60
void SaveLoadProxy::RefreshHeroes(bool importing)
{
    ClearHeroList();
    ECBase::ECDynArray<SaveEntry> folders(0);
    GatherCharacterFolders(folders);

    for (unsigned i = 0, offset = 0; i < folders.size(); ++i, offset += sizeof(SaveEntry))
    {
        unsigned size = 0;
        unsigned char *data = 0;
        ECFileAccess::FileAccess file(FolderAt(folders, i, offset).second + L".met", DAT_00AF0444, DAT_00AF0458, 2);
        if (file.handle != INVALID_HANDLE_VALUE)
        {
            size = file.Size();
            data = new unsigned char[size];
            if (file.Read(data, 1, size) != size)
            {
                delete[] data;
                data = 0;
                size = 0;
            }
        }

        Gff4::ImageView image(data, size);
        Gff4::StructReader reader(0, 0, 0);
        if (image.IsValid())
        {
            unsigned int rootBuf[4];
            reader = *static_cast<Gff4::StructReader *>(image.GetRootStructReader(rootBuf));
        }

        bool skipHero = false;
        if (importing && reader.dataPtr && reader.HasField(0x41a9))
        {
            ECBase::ECString overrides = reader.ReadWStringById(0x41aa, L"");
            ECBase::ECDynArray<ECBase::ECString> required(0);
            overrides.Split(L";", &required);
            bool foundModule = false;
            C2DASource *table = FindNamedTable(L"ModuleOverrides");
            ECBase::ECString module = g_clientExoApp->GetModule()->ForScript_GetName();

            if (table)
            {
                ECBase::ECString value;
                int count = table->vf14();
                ECBase::ECDynArray<ECBase::ECString> allowed(0);
                for (int row = 0; row < count; ++row)
                {
                    table->GetStringByRowIndex(row, 0xc9112dda, &value);
                    if (value.Trim(L" \t") == module)
                    {
                        foundModule = true;
                        ECBase::ECString names;
                        table->GetStringByRowIndex(row, 0x4612c7f7, &names);
                        names.Split(L",", &allowed);
                    }
                }

                for (unsigned j = 0; j < allowed.size(); ++j)
                    allowed[j] = allowed[j].Trim(L" \t");
                if (foundModule)
                {
                    for (unsigned j = 0; j < required.size(); ++j)
                    {
                        if (!allowed.Contains(required[j].Trim(L" \t")))
                        {
                            skipHero = true;
                            break;
                        }
                    }
                }
            }

            if (!foundModule && g_clientExoApp && g_clientExoApp->GetModule())
            {
                ECBase::ECString name = reader.ReadWStringById(0x41a9, L"");
                if (name.find(module, 0) != ECBase::ECString::npos)
                    skipHero = true;
            }
        }

        if (!skipHero)
        {
            AddHero(FolderAt(folders, i, offset).first, FolderAt(folders, i, offset).timestamp, reader,
                    FolderAt(folders, i, offset).slot, FolderAt(folders, i, offset).kind);
        }
        delete[] data;
    }
}

// From src/Save/0x006D02C0_SaveLoadProxy_SaveLoadProxy.cpp
// FUNCTION: 0x006D02C0
SaveLoadProxy::~SaveLoadProxy()
{
    ClearSaves();
    ClearHeroList();
}

// From src/Save/0x006D0420_SaveLoadProxy_GetClassInfo.cpp
// FUNCTION: 0x006D0420
inline Messages::ClassInfo *SaveLoadProxy::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x006D0430 SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006D04B0 SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// From src/Save/0x006D0530_SaveLoadProxy_SaveLoadProxy_constSaveLoadProxy.cpp
// FUNCTION: 0x006D0530
inline SaveLoadProxy::SaveLoadProxy(const SaveLoadProxy &other)
    : SmartData::SmartObject(other), savingAllowed(other.savingAllowed), savingEnabled(other.savingEnabled),
      nextManualSlot(other.nextManualSlot), nextAutoSlot(other.nextAutoSlot), nextQuickSlot(other.nextQuickSlot),
      nextPostCampaignSlot(other.nextPostCampaignSlot), mode(other.mode), currentHero(other.currentHero),
      currentHeroDir(other.currentHeroDir), saveName(other.saveName), saveFileList(other.saveFileList),
      heroList(other.heroList), keyFrameSeconds(other.keyFrameSeconds), importItemIssues(other.importItemIssues),
      importingHero(other.importingHero), importingAppearanceOnly(other.importingAppearanceOnly)
{
}

// From src/Save/0x006D06B0_SaveLoadProxy_Clone.cpp
// FUNCTION: 0x006D06B0
inline SmartData::SmartObject *SaveLoadProxy::Clone()
{
    return new SaveLoadProxy(*this);
}

__forceinline const ECBase::ECString &FindAlias(const ECBase::ECString &name)
{
    return ECFileAccess::Aliases::Get()->Find(name);
}

static __forceinline void SetStringAttribute(SmartData::Attribute<ECBase::ECString> *attr, const ECBase::ECString &val)
{
    attr->Set(val);
}

// From src/Save/0x006D0720_SaveLoadProxy_ResetForPregame.cpp
// FUNCTION: 0x006D0720
void SaveLoadProxy::ResetForPregame()
{
    SmartData::Attribute<ECBase::ECString> *selected;
    RefreshHeroes(false);
    SetStringAttribute(selected = &currentHero, L"");
    SetStringAttribute(&currentHeroDir, L"");

    ECBase::ECDynArray<HeroInfo *> *heroes = heroList.GetValueAddress();
    if (DynArrayGetCount(GetDynArrayBounds(*heroes)))
    {
        SmartData::Attribute<ECBase::ECString> *source = &DynArrayAt(*heroes, 0, heroes->RawFirst())->m70;
        selected->value = *AttrValuePtr(source);
        selected->observers = AttrObsPtr(source)->observers;
        currentHeroDir.Set(DynArrayAt(*heroes, 0, heroes->RawFirst())->m98);
    }
}

class SaveNameString : public ECBase::ECString
{
  public:
    __forceinline SaveNameString(const wchar_t *s) : ECBase::ECString(s)
    {
    }
};

// From src/Save/0x006D0890_SaveLoadProxy_HandleMessage_RefreshHeroesMessage.cpp
// FUNCTION: 0x006D0890
bool SaveLoadProxy::HandleMessage(const RefreshHeroesMessage &)
{
    RefreshHeroes(false);
    return true;
}

static __forceinline SaveFileInfo *&AtIndex(ECBase::ECDynArray<SaveFileInfo *> &arr, unsigned int n)
{
    _ReadWriteBarrier();
    if (arr.RawFirst() != 0 && n < arr.size())
        return arr.ElementAt(n);
    return ECBase::ECDynArray<SaveFileInfo *>::s_default;
}

// From
// src/Save/0x006D08A0_SaveLoadProxy_HandleMessage_RefreshHeroesForImportMessage.cpp
// FUNCTION: 0x006D08A0
bool SaveLoadProxy::HandleMessage(const RefreshHeroesForImportMessage &message)
{
    RefreshHeroes(true);
    ECBase::ECDynArray<HeroInfo *> *list = heroList.GetValueAddress();
    if (list->InlineSize() != 0)
    {
        return true;
    }
    GUI::GUICharGen *cg = (GUI::GUICharGen *)g_clientExoApp->guiSystem->Scene(ScriptConst::GUI_CHAR_GEN);
    if (cg != 0)
    {
        cg->attrC8.Set(false);
    }
    return true;
}

// From src/Save/0x006D0900_SaveLoadProxy_HandleMessage_DeleteHeroMessage.cpp
// FUNCTION: 0x006D0900
bool SaveLoadProxy::HandleMessage(const DeleteHeroMessage &message)
{
    ECBase::ECDynArray<HeroInfo *> *list = heroList.GetValueAddress();
    if (message.field_0x4 < (int)list->InlineSize())
    {
        const ECBase::ECString &name = (*list->GetOrDefault(message.field_0x4))->m98;
        ECBase::ECString path;
        ECBase::ECString::Format(&path, L"%ls%ls", WideText(FindAlias(L"PLAYERS")), WideText(name));
        ECFileAccess::DeleteTree(path, true, true, true, true);
        RefreshHeroes(false);
    }
    return true;
}

// FUNCTION: 0x006D0A50
void SaveLoadProxy::GatherSaves(int kind, int *outSlot)
{
    int maxSlot;
    switch (kind)
    {
    case ManualSave:
        maxSlot = 501;
        break;
    case AutoSave:
        maxSlot = 5;
        break;
    case QuickSave:
    case PostCampaignSave:
        maxSlot = 2;
        break;
    default:
        return;
    }

    ECBase::ECString prefix = SaveGame::SlotPrefix(kind);
    unsigned int prefixLen = prefix.length();
    DefaultSet<int> usedSlots(0);
    int first = 0;
    usedSlots.Insert(&first);

    ECBase::ECString folder = SaveGame::CharacterSavesFolder(currentHeroDir.GetValueAddress()) + L"\\";
    ECBase::ECString subFolder;
    ECBase::ECList<ECFileAccess::DirectoryEntry> dirs((ECFileAccess::DirectoryEntry()));
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(folder, prefix + L"*", dirs, true);

    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
    dirs.front(&it);
    while (it.second)
    {
        ECFileAccess::DirectoryEntry &dirEntry = it.second ? *it.first : dirs.defaultValue;
        if (dirEntry.isDirectory)
        {
            files.clear();
            ECBase::ECString::Format(&subFolder, L"%ls%ls", folder.c_str(), dirEntry.name.c_str());
            ECFileAccess::FindFiles(subFolder, L"*.das", files, true);
            ECFileAccess::DirectoryEntry &fileEntry = files.front();
            if (!fileEntry.isDirectory && fileEntry.fileSize > 0)
            {
                ECBase::ECString slotStr = dirEntry.name.CheckedSubstring(prefixLen, (unsigned)-1);
                int slotNum = slotStr.WideToLongSigned();
                usedSlots.Insert(&slotNum);

                unsigned int metaSize = 0;
                void *metaData = 0;
                ECFileAccess::FileAccess metaFile(subFolder + L"\\" + fileEntry.name + L".met", DAT_00AF0444,
                                                  DAT_00AF0458, 2);
                if (metaFile.handle != INVALID_HANDLE_VALUE)
                {
                    metaSize = metaFile.Size();
                    metaData = ::operator new(metaSize);
                    if (metaFile.Read(metaData, 1, metaSize) != metaSize)
                    {
                        ::operator delete(metaData);
                        metaData = 0;
                        metaSize = 0;
                    }
                }
                Gff4::ImageView view(metaData, metaSize);
                Gff4::StructReader reader(0, 0, 0);
                if (view.IsValid())
                {
                    unsigned int rootBuf[4];
                    reader = *static_cast<Gff4::StructReader *>(view.GetRootStructReader(rootBuf));
                }
                ECBase::ECString screenshot = ScreenshotPath(*currentHeroDir.Get(), slotNum, kind, true);
                AddSaveFileInfo(slotNum, kind, fileEntry.name, fileEntry.lastWriteTime, reader, screenshot);
                ::operator delete(metaData);
            }
        }
        dirs.GetNext(&it);
    }

    bool foundSlot = false;
    for (int i = 1; i < maxSlot; ++i)
    {
        if (!usedSlots.Contains(&i))
        {
            *outSlot = i;
            foundSlot = true;
            break;
        }
    }

    if ((kind == AutoSave || kind == QuickSave || kind == PostCampaignSave) && !foundSlot)
    {
        ECBase::ECDynArray<SaveFileInfo *> &saves = *saveFileList.GetValueAddress();
        unsigned int count = saves.InlineSize();
        if (count != 0)
        {
            int idx = (int)count - 1;
            while (AtIndex(saves, idx)->saveType.Get() != kind || AtIndex(saves, idx)->slot.Get() <= 0)
            {
                --idx;
            }
            *outSlot = AtIndex(saves, idx)->slot.Get();
        }
    }
}

// From src/Save/0x006D1160_SaveLoadProxy_RefreshSaves.cpp
// FUNCTION: 0x006D1160
void SaveLoadProxy::RefreshSaves()
{
    ClearSaves();
    if (!currentHero.GetValueAddress()->empty())
    {
        nextManualSlot.Set(1);
        nextAutoSlot.Set(1);
        nextQuickSlot.Set(1);
        nextPostCampaignSlot.Set(1);
        if (!currentHeroDir.GetValueAddress()->empty())
        {
            int slot = 0;
            GatherSaves(ManualSave, &slot);
            nextManualSlot.Set(slot);
            if (mode.Get() != 1)
            {
                slot = 0;
                GatherSaves(AutoSave, &slot);
                nextAutoSlot.Set(slot);
                slot = 0;
                GatherSaves(QuickSave, &slot);
                nextQuickSlot.Set(slot);
                slot = 0;
                GatherSaves(PostCampaignSave, &slot);
                nextPostCampaignSlot.Set(slot);
            }
        }
        if (mode.Get() == 1)
        {
            SaveFileInfo *info = new SaveFileInfo(-1, ManualSave, 0, 0, SaveNameString(L""));
            ECBase::ECString::Format(info->name.GetValueAddress(), LocString(0x52172).GetText()->c_str());
            if (g_clientExoApp->GetParty() != 0)
            {
                CClientExoApp *app = g_clientExoApp;
                unsigned int hero = g_clientExoApp->GetParty()->GetHero();
                CCCreature *creature = app->GetCreatureById(hero);
                if (creature != 0)
                {
                    CCCreatureStats *st = creature->stats.Get();
                    int cls = st->GetClass();
                    *info->classID.GetValueAddress() = cls;
                }
            }
            int secs = g_clientExoApp->player->ForScript_GetPlayTime();
            DateTimeLocalization::FormatElapsedTime(secs, info->timePlayed.GetValueAddress());
            saveFileList.GetValueAddress()->InsertAt(info, 0);
        }
        saveFileList.NotifyObservers();
    }
}

// From
// src/Save/0x006D14B0_SaveLoadProxy_RegisterHandler_RefreshHeroesForImportMessage.cpp

// FUNCTION: 0x006D1430
void SaveLoadProxy::RegisterHandler_RefreshHeroesMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, RefreshHeroesMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D1430;
    Handler_0x006D1430 *h = (Handler_0x006D1430 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D1430::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const RefreshHeroesMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((RefreshHeroesMessage::GetType::s_guard & 1) == 0)
    {
        RefreshHeroesMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshHeroesMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &RefreshHeroesMessage::s_classInfo, h);
}

// FUNCTION: 0x006D14B0
void SaveLoadProxy::RegisterHandler_RefreshHeroesForImportMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, RefreshHeroesForImportMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D14B0;
    Handler_0x006D14B0 *h = (Handler_0x006D14B0 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D14B0::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const RefreshHeroesForImportMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((RefreshHeroesForImportMessage::GetType::s_guard & 1) == 0)
    {
        RefreshHeroesForImportMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        RefreshHeroesForImportMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)
        ->Register(SaveLoadProxy::StaticClassInfo(), &RefreshHeroesForImportMessage::s_classInfo, h);
}

// FUNCTION: 0x006D1530
void SaveLoadProxy::RegisterHandler_DeleteHeroMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteHeroMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D1530;
    Handler_0x006D1530 *h = (Handler_0x006D1530 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D1530::MemberFunctionMessageHandler();
        h->SetHandlerFn(static_cast<bool (SaveLoadProxy::*)(const DeleteHeroMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((DeleteHeroMessage::GetType::s_guard & 1) == 0)
    {
        DeleteHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeleteHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &DeleteHeroMessage::s_classInfo, h);
}

// From src/Save/0x006D15D0_SaveLoadProxy_ChooseHeroAndRefreshSaves.cpp
// FUNCTION: 0x006D15D0
void SaveLoadProxy::ChooseHeroAndRefreshSaves()
{
    ChooseHero();
    RefreshSaves();
}

// From src/Save/0x006D15E0_SaveLoadProxy_HandleMessage_ResumeGameMessage.cpp
// FUNCTION: 0x006D15E0
bool SaveLoadProxy::HandleMessage(const ResumeGameMessage &message)
{
    if (CanSaveOrLoad())
    {
        if (mode.Get() != 1)
        {
            ChooseHeroAndRefreshSaves();
            ECBase::ECDynArray<SaveFileInfo *> *p = saveFileList.GetValueAddress();
            if (p->InlineSize() > 0)
            {
                ECBase::ECString path;
                if (FindResumePath(&path))
                {
                    g_clientExoApp->LoadGameFromFile(&path);
                }
            }
        }
    }
    return true;
}

// From
// src/Save/0x006D16B0_SaveLoadProxy_HandleMessage_DeleteSaveGameMessage.cpp
// FUNCTION: 0x006D16B0
bool SaveLoadProxy::HandleMessage(const DeleteSaveGameMessage &message)
{
    if (message.slot >= 0)
    {
        ECBase::ECString path = SaveGame::SlotFolder(*currentHeroDir.GetValueAddress(), message.slot, message.saveKind);
        ECFileAccess::DeleteTree(path, true, true, true, true);
        RefreshSaves();
        ECBase::ECDynArray<SaveFileInfo *> *p = saveFileList.GetValueAddress();
        if (p->InlineSize() == 0)
        {
            RefreshHeroes(false);
        }
    }
    return true;
}

// From src/Save/0x006D1790_SaveLoadProxy_HandleMessage_SelectHeroMessage.cpp
// FUNCTION: 0x006D1790
bool SaveLoadProxy::HandleMessage(const SelectHeroMessage &msg)
{
    int idx = msg.heroIndex;
    if (idx >= 0)
    {
        ECBase::ECDynArray<HeroInfo *> *list = heroList.GetValueAddress();
        HeroInfo **first = list->RawFirst();
        unsigned count = DynArrayGetCount(*list, first);
        _ReadWriteBarrier();
        if ((unsigned)idx < count)
        {
            HeroInfo *h = DynArrayAt(*list, idx, first);
            if (h != 0)
            {
                *currentHero.GetValueAddress() = *h->m70.GetValueAddress();
                currentHero.NotifyObservers();
                *currentHeroDir.GetValueAddress() = h->m98;
                currentHeroDir.NotifyObservers();
            }
        }
    }
    RefreshSaves();
    return true;
}

// FUNCTION: 0x006D1850
bool SaveLoadProxy::ImportHeroFromSave(unsigned int heroIndex, unsigned int saveIndex, bool appearanceOnly,
                                       bool refreshSaves)
{
    *importItemIssues.GetValueAddress() = false;
    importItemIssues.NotifyObservers();

    ECBase::ECDynArray<HeroInfo *> *heroes = heroList.GetValueAddress();
    SmartData::Attribute<ECBase::ECString> *name = &(*heroes->GetOrDefault(heroIndex))->m70;
    currentHero.value = *(name ? &name->value : 0);
    currentHero.observers = static_cast<const Messages::Observable *>(name)->observers;
    currentHeroDir.Set((*heroes->GetOrDefault(heroIndex))->m98);

    if (refreshSaves)
    {
        RefreshSaves();
    }

    ECBase::ECDynArray<SaveFileInfo *> *saves = saveFileList.GetValueAddress();
    if (DynArrayGetCount(GetDynArrayBounds(*saves)) == 0)
        return false;
    if (saveIndex >= saves->InlineSize())
        return false;

    if (appearanceOnly)
    {
        importingAppearanceOnly = 1;
    }
    else
    {
        importingHero = 1;
    }

    SaveGame *saveGame = g_clientExoApp->saveGame;
    refreshSaves = false;
    if (saveGame != 0)
    {
        SaveFileInfo **kindEntry = static_cast<SaveFileInfo **>(saves->At(saveIndex));
        SaveFileInfo **slotEntry = static_cast<SaveFileInfo **>(saves->At(saveIndex));
        if (saveGame->LoadFromSlot(currentHeroDir.GetValueAddress(), (*slotEntry)->slot.Get(),
                                   (*kindEntry)->saveType.Get()))
        {
            if (saveGame->ParseData())
            {
                CCPlayer *player = g_clientExoApp->player;
                if (player->CreateHeroFromChargen(saveGame, appearanceOnly) != 0)
                {
                    g_clientExoApp->saveGame->characterFolderName = g_emptyString;
                    g_clientExoApp->saveGame->CreateCharacterFolder();
                    currentHeroDir.Set(g_clientExoApp->saveGame->characterFolderName);
                    refreshSaves = true;
                }
            }
        }
    }

    importingAppearanceOnly = 0;
    importingHero = 0;
    return refreshSaves;
}

// From src/Save/0x006D1A50_SaveLoadProxy_SetMode.cpp
// FUNCTION: 0x006D1A50
void SaveLoadProxy::SetMode(int value)
{
    *mode.GetValueAddress() = value;
    mode.NotifyObservers();
    if (mode.Get() == 2)
    {
        ChooseHero();
        RefreshSaves();
    }
    else if (mode.Get() == 1)
    {
        ChooseHero();
        RefreshSaves();
    }
    else if (!mode.Get())
    {
        ClearSaves();
    }
}

// FUNCTION: 0x006D1AC0
void SaveLoadProxy::RegisterHandler_ResumeGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, ResumeGameMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D1AC0;
    Handler_0x006D1AC0 *h = (Handler_0x006D1AC0 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D1AC0::MemberFunctionMessageHandler();
        h->SetHandlerFn(static_cast<bool (SaveLoadProxy::*)(const ResumeGameMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((ResumeGameMessage::GetType::s_guard & 1) == 0)
    {
        ResumeGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ResumeGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &ResumeGameMessage::s_classInfo, h);
}

// From
// src/Save/0x006D1B40_SaveLoadProxy_RegisterHandler_DeleteSaveGameMessage.cpp
// FUNCTION: 0x006D1B40
void SaveLoadProxy::RegisterHandler_DeleteSaveGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteSaveGameMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D1B40;
    Handler_0x006D1B40 *h = (Handler_0x006D1B40 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D1B40::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const DeleteSaveGameMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((DeleteSaveGameMessage::GetType::s_guard & 1) == 0)
    {
        DeleteSaveGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeleteSaveGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &DeleteSaveGameMessage::s_classInfo, h);
}

// From src/Save/0x006D1BC0_SaveLoadProxy_RegisterHandler_SelectHeroMessage.cpp
// FUNCTION: 0x006D1BC0
void SaveLoadProxy::RegisterHandler_SelectHeroMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SelectHeroMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D1BC0;
    Handler_0x006D1BC0 *h = (Handler_0x006D1BC0 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D1BC0::MemberFunctionMessageHandler();
        h->SetHandlerFn(static_cast<bool (SaveLoadProxy::*)(const SelectHeroMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((SelectHeroMessage::GetType::s_guard & 1) == 0)
    {
        SelectHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &SelectHeroMessage::s_classInfo, h);
}

// From
// src/Save/0x006D1C40_SaveLoadProxy_HandleMessage_SetSaveLoadModeMessage.cpp
// FUNCTION: 0x006D1C40
bool SaveLoadProxy::HandleMessage(const SetSaveLoadModeMessage &message)
{
    SetMode(message.saveLoadMode);
    return true;
}

// From src/Save/0x006D1C60_SaveLoadProxy_HandleMessage_SaveGameMessage.cpp
// FUNCTION: 0x006D1C60
bool SaveLoadProxy::HandleMessage(const SaveGameMessage &message)
{
    volatile bool done = false;
    int kind = message.kind;
    if (!CanSaveOrLoad() && kind != PostCampaignSave)
        return done;
    unsigned slot = message.slot;
    bool canSave = false;
    switch (kind)
    {
    case ManualSave:
        GUI::GUIManager::Get()->PlayGUISound(0x46, L"Click");
        if ((int)slot < 0)
            slot = nextManualSlot.Get();
        canSave = slot <= 500 && savingEnabled.Get();
        break;
    case AutoSave:
        ChooseHeroAndRefreshSaves();
        slot = nextAutoSlot.Get();
        if ((int)slot < 1)
            return done;
        if ((int)slot < 5)
            canSave = true;
        else
        {
            bool result = done;
            _ReadWriteBarrier();
            return result;
        }
        break;
    case QuickSave:
        GUI::GUIManager::Get()->PlayGUISound(0x47, L"Click");
        ChooseHeroAndRefreshSaves();
        slot = nextQuickSlot.Get();
        canSave = slot - 1 <= 0 && savingEnabled.Get();
        break;
    case PostCampaignSave:
        ChooseHeroAndRefreshSaves();
        slot = nextPostCampaignSlot.Get();
        if (slot - 1 <= 0)
            canSave = true;
        break;
    default:
        return false;
    }
    if (!canSave || g_clientExoApp == 0 || g_clientExoApp->saveGame == 0)
        return done;
    if (kind != ManualSave)
        saveName.Set(g_emptyString);
    ECBase::ECString *flag = saveName.GetValueAddress();
    g_clientExoApp->BeginSave(slot, kind, const_cast<ECBase::ECString *>(&message.name), (unsigned int)flag);
    saveName.Set(g_emptyString);
    SetMode(0);
    done = true;
    return done;
}

// From src/Save/0x006D1E60_SaveLoadProxy_HandleMessage_LoadGameMessage.cpp
// FUNCTION: 0x006D1E60
bool SaveLoadProxy::HandleMessage(const LoadGameMessage &message)
{
    if (CanSaveOrLoad())
    {
        GUI::GUIManager::Get()->PlayGUISound(0x45, L"Click");
        if (mode.Get() != 2)
        {
            ChooseHeroAndRefreshSaves();
        }
        int type = message.saveKind;
        int value = message.slot;
        // Faithful to the original binary: QuickSave with slot != -1 jumps into the second
        // `else if (type == QuickSave)` branch (whose condition is otherwise unreachable).
        if (type == QuickSave)
        {
            if (value == -1)
            {
                HandleMessage(ResumeGameMessage());
                return true;
            }
            goto type2;
        }
        else if (type == ManualSave)
        {
            if (value < 0)
            {
                return true;
            }
            if (value >= 501)
            {
                return true;
            }
        }
        else if (type == AutoSave)
        {
            if (value < 0)
            {
                return true;
            }
            if (value >= 5)
            {
                return true;
            }
        }
        else if (type == QuickSave)
        {
        type2:
            if (value < 0)
                return true;
            if (value >= 2)
                return true;
        }
        else if (type == PostCampaignSave)
        {
            if (value < 0 || value > 1)
            {
                return true;
            }
        }
        else
        {
            return true;
        }
        if (g_clientExoApp->LoadGameFromSlot(currentHeroDir.GetValueAddress(), value, type))
        {
            SetMode(0);
            return true;
        }
        return true;
    }
    return true;
}

// FUNCTION: 0x006D2000
void SaveLoadProxy::RegisterHandler_SetSaveLoadModeMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SetSaveLoadModeMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler_0x006D2000;
    Handler_0x006D2000 *h = (Handler_0x006D2000 *)::operator new(0x10);
    if (h != 0)
    {
        h->Handler_0x006D2000::MemberFunctionMessageHandler();
        h->SetHandlerFn(
            static_cast<bool (SaveLoadProxy::*)(const SetSaveLoadModeMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((SetSaveLoadModeMessage::GetType::s_guard & 1) == 0)
    {
        SetSaveLoadModeMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetSaveLoadModeMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(SaveLoadProxy::StaticClassInfo(), &SetSaveLoadModeMessage::s_classInfo, h);
}

// From src/Save/0x006D2080_SaveLoadProxy_RegisterHandler_SaveGameMessage.cpp
// FUNCTION: 0x006D2080
void SaveLoadProxy::RegisterHandler_SaveGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, SaveGameMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(sizeof(Handler));
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->SetHandlerFn(static_cast<bool (SaveLoadProxy::*)(const SaveGameMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((SaveGameMessage::GetType::s_guard & 1) == 0)
    {
        SaveGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SaveGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &SaveGameMessage::s_classInfo, h);
}

// From src/Save/0x006D2100_SaveLoadProxy_RegisterHandler_LoadGameMessage.cpp
// FUNCTION: 0x006D2100
void SaveLoadProxy::RegisterHandler_LoadGameMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, LoadGameMessage,
                                                            &SaveLoadProxy::HandleMessage>
        Handler;
    Handler *h = (Handler *)::operator new(sizeof(Handler));
    if (h)
    {
        h->Handler::MemberFunctionMessageHandler();
        h->SetHandlerFn(static_cast<bool (SaveLoadProxy::*)(const LoadGameMessage &)>(&SaveLoadProxy::HandleMessage));
    }
    else
    {
        h = 0;
    }
    if ((LoadGameMessage::GetType::s_guard & 1) == 0)
    {
        LoadGameMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        LoadGameMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry *)this)->Register(StaticClassInfo(), &LoadGameMessage::s_classInfo, h);
}

// From src/Save/0x006D2180_SaveLoadProxy_RegisterMessageHandlers.cpp
// FUNCTION: 0x006D2180
void SaveLoadProxy::RegisterMessageHandlers()
{
    SaveLoadProxy *self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_SetSaveLoadModeMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_SaveGameMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_LoadGameMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_ResumeGameMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_LoadExternalSaveMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_DeleteSaveGameMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_SaveKeyFrameMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_RefreshHeroesMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_RefreshHeroesForImportMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_SelectHeroMessage();
    self = (SaveLoadProxy *)MessageRegistry::Get();
    self->RegisterHandler_DeleteHeroMessage();
}

// FUNCTION: 0x006D2210
void SaveLoadProxy::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        SaveLoadProxy::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x006D2230
SaveLoadProxy::SaveLoadProxy()
    : savingEnabled(false), nextManualSlot(1), nextAutoSlot(1), nextQuickSlot(1), nextPostCampaignSlot(1), mode(0),
      currentHero(), currentHeroDir(), saveName(g_emptyString), saveFileList(ECBase::ECDynArray<SaveFileInfo *>()),
      heroList(ECBase::ECDynArray<HeroInfo *>()), keyFrameSeconds(0.0f), importItemIssues(false)
{
    importingHero = 0;
    importingAppearanceOnly = 0;
    saveFileList.GetValueAddress()->ReserveIfAboveSize(0x1fa);
    AddNamedMember(L"OpenSlot", &nextManualSlot);
    AddNamedMember(L"SavingEnabled", &savingEnabled);
    AddNamedMember(L"Mode", &mode);
    AddNamedMember(L"CurrentHero", &currentHero);
    AddNamedMember(L"CurrentHeroDir", &currentHeroDir);
    AddNamedMember(L"SaveFileList", &saveFileList);
    AddNamedMember(L"HeroList", &heroList);
    AddNamedMember(L"ImportItemIssues", &importItemIssues);
    AddNamedMember(L"SaveName", &saveName);
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        SaveLoadProxy::RegisterMessageHandlers();
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

#pragma inline_depth()

namespace SmartData
{
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<SaveFileInfo *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
} // namespace SmartData

// FUNCTION: 0x006CE860
template <> void ECBase::ECDynArray<void *>::InsertAt(void *const &value, unsigned int index)
{
    if (index < InlineSize())
    {
        this->insert(this->begin() + index, value);
    }
    else
    {
        this->push_back(value);
    }
}

// FUNCTION: 0x006CF410
template <> DefaultSet<int>::DefaultSet(int defaultValue) : defaultValue(new int(defaultValue))
{
}

// FUNCTION: 0x006CF4A0
template <> DefaultSet<int>::~DefaultSet()
{
    delete defaultValue;
}
