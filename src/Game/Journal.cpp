#include "Journal.h"
#include <algorithm>
#include <new>
#include <string.h>
#include <vector>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "LocString.h"
#include "TlkString.h"
#include "JournalEntry.h"
#include "PlotGroup.h"
#include "CodexGroup.h"
#include "CodexEntry.h"
#include "ChanterBoard.h"
#include "ChanterEntry.h"
#include "PlotTip.h"
#include "ConversationRecord.h"
#include "ConversationLine.h"
#include "PlotDestinationMap.h"
#include "PlotManager.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCParty.h"
#include "CCPlayer.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "CRules.h"
#include "C2DASource.h"
#include "AIMaster.h"
#include "CScriptEvent.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
#include "Notifications.h"
#include "Gff4/Template.h"
#include "Gff4/RootedFile.h"
#include "SmartData/TokenManager.h"
#include "Messages/MessageFactoryRegistry.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "AcceptChantersQuestMessage.h"
#include "ClearChanterBoardMessage.h"
#include "MarkAllCodexAsReadMessage.h"
#include "MarkCodexAsReadMessage.h"
#include "SetActiveQuestMessage.h"
#include "Stub.h"
#include "Map.h"

Messages::ClassInfo Journal::s_classInfo = {-1, 0};

extern "C" void _ReadBarrier(void);
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo();
extern CClientExoApp *g_clientExoApp;
extern CClientOptions *g_ClientOptions;
extern CRules *g_rules;
extern ECBase::ECString g_emptyString;
extern const wchar_t DAT_00AEC7B4[];

// Out-of-line STL/container instantiations present in DAOrigins.exe.
template <> std::vector<CodexGroup *>::size_type std::vector<CodexGroup *>::size() const;
template <> std::vector<CodexEntry *>::size_type std::vector<CodexEntry *>::size() const;
template <> std::vector<JournalEntry *>::size_type std::vector<JournalEntry *>::size() const;
template <> __declspec(noalias) void std::vector<JournalEntry *>::push_back(JournalEntry *const &);
template <>
std::vector<JournalEntry *>::iterator std::vector<JournalEntry *>::insert(std::vector<JournalEntry *>::iterator,
                                                                          JournalEntry *const &);
template <> void std::vector<CCObject *>::push_back(CCObject *const &);
template <> void std::vector<ConversationLine *>::push_back(ConversationLine *const &);
template <>
std::vector<CodexEntry *>::iterator std::vector<CodexEntry *>::insert(std::vector<CodexEntry *>::iterator,
                                                                      CodexEntry *const &);
template <> void std::vector<unsigned int>::push_back(const unsigned int &);
template <> void std::vector<void *>::_Tidy() throw();
template <> void std::vector<PlotGroup *>::_Tidy() throw();
template <> void std::vector<JournalEntry *>::_Tidy() throw();
template <> ECBase::ECDynArray<JournalEntry *>::ECDynArray(unsigned int count);
template <> void std::vector<unsigned int>::_Tidy() throw();
template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::Get() throw()
{
    return this->value;
}
template <>
inline __declspec(noinline) ECBase::ECDynArray<CodexEntry *> *SmartData::Attribute<
    ECBase::ECDynArray<CodexEntry *> >::GetValueAddress()
{
    return &this->value;
}

struct CodexEntryNameLess
{
    char unused;
    CodexEntryNameLess() : unused(0)
    {
    }
    bool operator()(CodexEntry *a, CodexEntry *b) const;
};
__forceinline bool CodexEntryNameLess::operator()(CodexEntry *a, CodexEntry *b) const
{
    const ECBase::ECString &x = *a->resRef.GetValueAddress();
    const ECBase::ECString &y = *b->resRef.GetValueAddress();
    return x < y;
}
template __declspec(noinline) void std::_Sort<CodexEntry **, int, CodexEntryNameLess>(CodexEntry **, CodexEntry **, int,
                                                                                      CodexEntryNameLess);

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, AcceptChantersQuestMessage, &Journal::HandleMessage>
    AcceptChantersQuestHandler;

template <> inline AcceptChantersQuestHandler::MemberFunctionMessageHandler()
{
    typedef bool (Journal::*Callback)(const AcceptChantersQuestMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &Journal::HandleMessage_AcceptChantersQuestMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, MarkAllCodexAsReadMessage, &Journal::HandleMessage>
    MarkAllCodexAsReadHandler;

template <> inline MarkAllCodexAsReadHandler::MemberFunctionMessageHandler()
{
    typedef bool (Journal::*Callback)(const MarkAllCodexAsReadMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &Journal::HandleMessage_MarkAllCodexAsReadMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, MarkCodexAsReadMessage, &Journal::HandleMessage>
    MarkCodexAsReadHandler;

template <> inline MarkCodexAsReadHandler::MemberFunctionMessageHandler()
{
    typedef bool (Journal::*Callback)(const MarkCodexAsReadMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &Journal::HandleMessage_MarkCodexAsReadMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, ClearChanterBoardMessage, &Journal::HandleMessage>
    ClearChanterBoardHandler;

template <> inline ClearChanterBoardHandler::MemberFunctionMessageHandler()
{
    typedef bool (Journal::*Callback)(const ClearChanterBoardMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &Journal::HandleMessage_ClearChanterBoardMessage;
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, SetActiveQuestMessage, &Journal::HandleMessage>
    SetActiveQuestHandler;

template <> inline SetActiveQuestHandler::MemberFunctionMessageHandler()
{
    typedef bool (Journal::*Callback)(const SetActiveQuestMessage &);
    *reinterpret_cast<Callback *>(&handlerFn) = &Journal::HandleMessage_SetActiveQuestMessage;
}

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
}

static __forceinline void RegisterTokenObject(const ECBase::ECString &name, Journal *object)
{
    SmartData::TokenManager *t = SmartData::TokenManager::Get();
    unsigned int key = Crc32Wide(name.c_str(), (int)name.size());
    t->SetObject(key, object);
    static_cast<SmartData::IAttribute *>(&t->tokens)->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

static __forceinline void RegisterNamedMember(Journal *self, const ECBase::ECString &name, SmartData::IAttribute *attr)
{
    unsigned int h = Crc32Wide(name.c_str(), (int)name.size());
    static_cast<SmartData::IAttribute *>(self)->AddMember(h, attr);
    static_cast<SmartData::IAttribute *>(self)->SetMemberName(const_cast<ECBase::ECString *>(&name), h);
}

static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int hash =
        static_cast<SmartData::IAttribute *>(&tm->tokens)->GetMemberId(const_cast<ECBase::ECString *>(&name));
    tm->ClearObject(hash);
}

static __forceinline void AppendConversationLine(ECBase::ECDynArray<ConversationRecord *> *arr, ConversationLine *line)
{
    ConversationRecord **p;
    unsigned int m;
    if (arr->RawFirst() == 0 ||
        (m = (unsigned int)((reinterpret_cast<int>(arr->RawLast()) - reinterpret_cast<int>(arr->RawFirst())) >> 2)) ==
            0)
    {
        p = &ECBase::ECDynArray<ConversationRecord *>::s_default;
    }
    else
    {
        if (m <= 0)
        {
            _invalid_parameter_noinfo();
        }
        p = arr->RawFirst();
    }
    ECBase::ECDynArray<ConversationLine *> *vec = (*p)->attr.GetValueAddress();
    vec->push_back(line);
}

template <class Attr> static __forceinline void AppendCodexEntry(Attr &attr, CodexEntry *entry)
{
    CodexEntry *saved = entry;
    ECBase::ECDynArray<CodexEntry *> *array = attr.GetValueAddress();
    if (array->InlineSize() < array->capacity())
    {
        CodexEntry **dest = array->RawLast();
        *dest = saved;
        array->RawLastRef() = dest + 1;
    }
    else
    {
        array->insert(array->end(), entry);
    }
    attr.NotifyObservers();
}

static __forceinline ECBase::ECDynArray<ConversationRecord *> *InsertConversationRecord(Journal *self,
                                                                                        ConversationRecord *r)
{
    ECBase::ECDynArray<ConversationRecord *> *a = self->conversations.GetValueAddress();
    a->InsertAt(r, 0);
    return a;
}

template <class T> struct ArrayBounds
{
    T *first;
    T *last;
    __forceinline ArrayBounds(const ArrayBounds &other) : first(other.first)
    {
        if (first)
            last = other.last;
    }
};

template <class T> static __forceinline unsigned int UncheckedBoundsSize(const ECBase::ECDynArray<T> *arr)
{
    ArrayBounds<T> b(
        *reinterpret_cast<const ArrayBounds<T> *>(&const_cast<ECBase::ECDynArray<T> *>(arr)->RawFirstRef()));
    return b.first ? static_cast<unsigned int>(b.last - b.first) : 0;
}

template <class T> static __forceinline T &UncheckedBoundsAt(const ECBase::ECDynArray<T> *arr, unsigned int i)
{
    if (i < UncheckedBoundsSize(arr))
    {
        T *base = arr->RawFirst();
        _ReadBarrier();
        return base[i];
    }
    return ECBase::ECDynArray<T>::s_default;
}

template <class T> static __forceinline T &AtRef(ECBase::ECDynArray<T> &a, unsigned int i)
{
    return (a.RawFirst() == 0 || !(i < a.InlineSize())) ? ECBase::ECDynArray<T>::s_default : a.RawFirst()[i];
}

static __forceinline unsigned ObjectIdOf(CCObject *object)
{
    return object->CGameObject_data.Get();
}

// FUNCTION: 0x0064DBA0
void Journal::SetStoryPlot(ECBase::ECString w0)
{
    storyPlot.operator=(w0);
}

// FUNCTION: 0x006EAEE0
DAO_IMPLEMENT_CLASS_INFO(Journal, SmartData::SmartObject::StaticClassInfo())

// FUNCTION: 0x006EAF40
void Journal::SetStoryText(LocString *tlkString)
{
    storyText.resolved = tlkString->resolved;
    storyText.stringId = tlkString->stringId;
    storyText.text.operator=(tlkString->text);
    storyText.tlkFlag = tlkString->tlkFlag;
    storyText.hasText = tlkString->hasText;
    storyText.isLiteral = tlkString->isLiteral;
}

// FUNCTION: 0x006EB4C0
ECBase::ECString Journal::GetActivePlotName()
{
    if (activePlot.Get())
    {
        return *activePlot.Get()->resRef.GetValueAddress();
    }
    return ECBase::ECString("");
}

// FUNCTION: 0x006EB520
unsigned int Journal::GetPlotGiverId(unsigned int index)
{
    ECBase::ECDynArray<CCObject *> *list = plotGivers.GetValueAddress();
    return (*list)[index]->CGameObject_data.Get();
}

// FUNCTION: 0x006EB570
unsigned int Journal::GetPlotDestinationObjectId(unsigned int index)
{
    ECBase::ECDynArray<PlotTip *> *list = plotDestinations.GetValueAddress();
    return (*list)[index]->object.Get();
}

// FUNCTION: 0x006EB850
bool Journal::HandleMessage_AcceptChantersQuestMessage(const AcceptChantersQuestMessage &message)
{
    unsigned int count = chanterBoard.Get()->field58.GetValueAddress()->InlineSize();
    unsigned int idx = message.questIndex;
    if (idx >= count)
    {
        return false;
    }
    ChanterEntry *entry = (*chanterBoard.Get()->field58.GetValueAddress())[idx];
    if (entry != 0)
    {
        entry->accepted.Set(true);
        CCParty *party = g_clientExoApp->GetParty();
        if (party != 0 && party->plotManager != 0)
        {
            PlotManager *pm = party->plotManager;
            ECBase::ECString guid;
            bool ok = pm->GetPlotGuidByResRef(entry->plotRef.GetValueAddress(), &guid);
            if (ok)
            {
                unsigned int owner = (unsigned int)g_clientExoApp->GetControlledCreatureId();
                pm->SetPlotFlag(&guid, entry->acceptFlag, true, true, owner);
            }
        }
    }
    return true;
}

// FUNCTION: 0x006EB9B0
int Journal::FindEntryIndexByName(
    LocString &key,
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup> &list)
{
    ECBase::ECDynArray<JournalEntry *> *arr = list.GetValueAddress();
    unsigned int count = arr->InlineSize();
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            JournalEntry **p = &(*arr)[i];
            if ((*p)->unk80.GetValueAddress()->operator==(key))
            {
                return (int)i;
            }
            i = i + 1;
        } while (i < count);
    }
    return -1;
}

// FUNCTION: 0x006EBA40
int Journal::FindEntryIndexByResRef(const ECBase::ECString &key, ECBase::ECDynArray<JournalEntry *> *__restrict list)
{
    unsigned int count = list->InlineSize();
    for (unsigned int i = 0; i < count; i++)
    {
        JournalEntry **p = &(*list)[i];
        if ((*p)->resRef.GetValueAddress()->operator==(key))
        {
            return (int)i;
        }
    }
    return -1;
}

// FUNCTION: 0x006EBAC0
bool Journal::IsInPlotGroups(ECBase::ECString *resref)
{
    unsigned int i = 0;
    ECBase::ECDynArray<PlotGroup *> *groups = plotGroups.GetValueAddress();
    for (; i < UncheckedBoundsSize(groups); ++i)
    {
        if (UncheckedBoundsAt(groups, i)->resRef.GetValueAddress()->EqualsNoCase(resref))
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x006EBB30
int Journal::GetPlotGiverCount()
{
    return (int)plotGivers.GetValueAddress()->InlineSize();
}

// FUNCTION: 0x006EBB50
int Journal::GetPlotDestinationCount()
{
    return (int)plotDestinations.GetValueAddress()->InlineSize();
}

// FUNCTION: 0x006EBB70
bool Journal::IsInPlotList(const ECBase::ECString &resref)
{
    ECBase::ECDynArray<JournalEntry *> *arr = plotList.GetValueAddress();
    int count = (int)arr->InlineSize();
    unsigned int i = 0;
    if (0 < count)
    {
        do
        {
            JournalEntry *entry = (*arr)[i];
            if (entry->resRef.GetValueAddress()->operator==(resref))
            {
                return true;
            }
            ++i;
        } while ((int)i < count);
    }
    return false;
}

// FUNCTION: 0x006EBBF0
bool Journal::IsInCompletedPlots(const ECBase::ECString &resref)
{
    ECBase::ECDynArray<JournalEntry *> *arr = completedPlots.GetValueAddress();
    int count = (int)arr->InlineSize();
    unsigned int i = 0;
    if (0 < count)
    {
        do
        {
            JournalEntry *entry = (*arr)[i];
            if (entry->resRef.GetValueAddress()->operator==(resref))
            {
                return true;
            }
            ++i;
        } while ((int)i < count);
    }
    return false;
}

// FUNCTION: 0x006EBC70
ECBase::ECString *Journal::GetPlotGroup(const ECBase::ECString *quest)
{
    ECBase::ECDynArray<JournalEntry *> *plots = plotList.GetValueAddress();
    for (;;)
    {
        JournalEntry *e;
        int idx = FindEntryIndexByResRef(*quest, plots);
        if (idx != -1)
        {
            ECBase::ECDynArray<JournalEntry *> *arr = plotList.GetValueAddress();
            e = (*arr)[idx];
        }
        else
        {
            idx = FindEntryIndexByResRef(*quest, completedPlots.GetValueAddress());
            if (idx == -1)
            {
                return &g_emptyString;
            }
            ECBase::ECDynArray<JournalEntry *> *arr = completedPlots.GetValueAddress();
            e = (*arr)[idx];
        }
        if (e)
        {
            if (e->name.GetValueAddress()->length() != 0 || e->parentPlot.GetValueAddress()->length() == 0)
            {
                return e->name.GetValueAddress();
            }
            quest = e->parentPlot.GetValueAddress();
        }
        else
        {
            return &g_emptyString;
        }
    }
}

// FUNCTION: 0x006ED380
void Journal::RegisterHandler_AcceptChantersQuestMessage()
{
    AcceptChantersQuestHandler *h = new AcceptChantersQuestHandler();
    if ((AcceptChantersQuestMessage::GetType::s_guard & 1) == 0)
    {
        AcceptChantersQuestMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcceptChantersQuestMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&AcceptChantersQuestMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x006ED620
bool Journal::HandleMessage_MarkAllCodexAsReadMessage(const MarkAllCodexAsReadMessage &message)
{
    (void)message;
    ECBase::ECDynArray<CodexGroup *> *v = codexGroups.GetValueAddress();
    unsigned int i = 0;
    if (v->size() > 0)
    {
        do
        {
            if ((*v)[i] != 0)
            {
                (*v)[i]->ClearUpdated();
            }
            i = i + 1;
        } while (i < v->size());
    }
    *codexUpdated.GetValueAddress() = false;
    codexUpdated.NotifyObservers();
    return true;
}

// FUNCTION: 0x006ED6C0
void Journal::RefreshCodexUpdated()
{
    bool flag = false;
    ECBase::ECDynArray<CodexGroup *> *groups = codexGroups.GetValueAddress();
    unsigned int i = 0;
    unsigned int count = (unsigned int)groups->size();
    if (count > 0)
    {
        do
        {
            (*groups)[i]->RefreshUpdated();
            bool b = (*groups)[i]->updated.Get();
            if (b != 0)
            {
                flag = true;
            }
            i = i + 1;
            count = (unsigned int)groups->size();
        } while (i < count);
    }
    *codexUpdated.GetValueAddress() = flag;
    codexUpdated.NotifyObservers();
}

#include "Gff4/BlockRef.h"

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() throw()
{
    return this->value;
}

static __forceinline void SetJournalStringField(Gff4::BlockRef *ref, unsigned int id, const ECBase::ECString &value)
{
    ref->SetStringById(id, const_cast<ECBase::ECString *>(&value));
}

// FUNCTION: 0x006ED770
void Journal::WriteToSave(Gff4::BlockRef *saveStruct)
{
    if (saveStruct->block == 0)
    {
        return;
    }

    Gff4::BlockRef plots;
    Gff4::BlockRef completed;
    Gff4::BlockRef destList;
    saveStruct->GetStructListField(&plots, 0x4079);
    saveStruct->GetStructListField(&completed, 0x407a);
    if (plots.block != 0 && completed.block != 0)
    {
        Gff4::BlockRef elem;
        elem.block = 0;
        elem.blockOffset = 0;
        elem.offset = 0;
        SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup> *attr =
            &plotList;
        ECBase::ECDynArray<JournalEntry *> *entries = attr->GetValueAddress();
        unsigned int count = entries->InlineSize();
        plots.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef tmp;
            elem = *static_cast<Gff4::BlockRef *>(plots.GetStructListElement(&tmp, i));
            JournalEntry *entry = (*entries)[i];
            elem.SetStringById(0x407e, entry->resRef.GetValueAddress());
            elem.SetTlkString(0x407b, entry->unk80.GetValueAddress());
            elem.SetTlkString(0x407c, entry->description.GetValueAddress());
            elem.SetStringById(0x407d, entry->parentPlot.GetValueAddress());
            elem.SetStringById(0x4080, entry->areaTag.GetValueAddress());
            elem.SetStringById(0x409d, entry->offerId.GetValueAddress());
            if (elem.HasField(0x408b))
            {
                bool value = entry->completed.Get();
                elem.SetUInt8(0x408b, &value);
            }
            if (elem.HasField(0x408c))
            {
                elem.SetStringById(0x408c, entry->name.GetValueAddress());
            }
            if (elem.HasField(0x409c))
            {
                bool value = entry->updated.Get();
                elem.SetUInt8(0x409c, &value);
            }
        }
        attr->NotifyObservers();

        entries = completedPlots.GetValueAddress();
        count = entries->InlineSize();
        completed.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef tmp;
            elem = *static_cast<Gff4::BlockRef *>(completed.GetStructListElement(&tmp, i));
            JournalEntry *entry = (*entries)[i];
            elem.SetStringById(0x407e, entry->resRef.GetValueAddress());
            elem.SetTlkString(0x407b, entry->unk80.GetValueAddress());
            elem.SetTlkString(0x407c, entry->description.GetValueAddress());
            elem.SetStringById(0x407d, entry->parentPlot.GetValueAddress());
            elem.SetStringById(0x4080, entry->areaTag.GetValueAddress());
            if (elem.HasField(0x408b))
            {
                bool value = entry->completed.Get();
                elem.SetUInt8(0x408b, &value);
            }
            if (elem.HasField(0x408c))
            {
                elem.SetStringById(0x408c, entry->name.GetValueAddress());
            }
        }
        completedPlots.NotifyObservers();
    }

    if (saveStruct->HasField(0x408a))
    {
        Gff4::BlockRef orphanList;
        saveStruct->GetStructListField(&orphanList, 0x408a);
        if (orphanList.block != 0)
        {
            Gff4::BlockRef elem;
            elem.block = 0;
            elem.blockOffset = 0;
            elem.offset = 0;
            unsigned int count = orphans.InlineSize();
            orphanList.ResizeList(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef tmp;
                elem = *static_cast<Gff4::BlockRef *>(orphanList.GetStructListElement(&tmp, i));
                JournalEntry *entry = orphans[i];
                elem.SetStringById(0x407e, entry->resRef.GetValueAddress());
                elem.SetTlkString(0x407b, entry->unk80.GetValueAddress());
                elem.SetTlkString(0x407c, entry->description.GetValueAddress());
                elem.SetStringById(0x407d, entry->parentPlot.GetValueAddress());
                elem.SetStringById(0x4080, entry->areaTag.GetValueAddress());
                if (elem.HasField(0x408b))
                {
                    bool value = entry->completed.Get();
                    elem.SetUInt8(0x408b, &value);
                }
                if (elem.HasField(0x408c))
                {
                    elem.SetStringById(0x408c, entry->name.GetValueAddress());
                }
            }
        }
    }

    saveStruct->GetStructListField(&destList, 0x4081);
    if (destList.block != 0)
    {
        typedef Map<PlotDestinationMap::Key, PlotDestinationMap::Value>::Iterator Iterator;
        PlotDestinationMap *destinations = &plotDestinationMap;
        Iterator cursor((Iterator::UninitTag()));
        destList.ResizeList(destinations->map.size());
        if (destinations->map.size() == 0)
        {
            cursor.valid = false;
        }
        else
        {
            cursor.it = destinations->map.begin();
            cursor.valid = true;
        }
        unsigned int i = 0;
        while (cursor.valid)
        {
            Gff4::BlockRef tmp;
            const Gff4::BlockRef *__restrict source =
                static_cast<const Gff4::BlockRef *>(destList.GetStructListElement(&tmp, i));
            Gff4::BlockRef dest = *source;
            ECBase::ECString tag(cursor.valid ? cursor.it->first : plotDestinationMap.defaultKey);
            dest.SetStringById(0x4082, &tag);
            Gff4::BlockRef guids;
            dest.GetStructFieldRef(&guids, 0x4083);
            PlotDestinationMap::Value &plotGuids = cursor.valid ? cursor.it->second : plotDestinationMap.defaultValue;
            unsigned int guidCount = plotGuids.InlineSize();
            guids.ResizeList(guidCount);
            for (unsigned int j = 0; j < guidCount; ++j)
            {
                guids.SetListElementString(j, &plotGuids[j]);
            }
            if (cursor.valid)
            {
                ++cursor.it;
                if (cursor.it == plotDestinationMap.map.end())
                {
                    cursor.valid = false;
                }
            }
            ++i;
        }
    }

    if (saveStruct->HasField(0x4084))
    {
        Gff4::BlockRef convList;
        saveStruct->GetStructListField(&convList, 0x4084);
        if (convList.block != 0)
        {
            ECBase::ECDynArray<ConversationRecord *> *records = conversations.GetValueAddress();
            Gff4::BlockRef elem;
            elem.block = 0;
            elem.blockOffset = 0;
            elem.offset = 0;
            unsigned int count = records->InlineSize();
            convList.ResizeList(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef tmp;
                elem = *static_cast<Gff4::BlockRef *>(convList.GetStructListElement(&tmp, i));
                if (elem.block != 0)
                {
                    Gff4::BlockRef lineList;
                    elem.GetStructListField(&lineList, 0x4085);
                    if (lineList.block != 0)
                    {
                        ECBase::ECDynArray<ConversationLine *> *lines = (*records)[i]->attr.GetValueAddress();
                        unsigned int lineCount = lines->InlineSize();
                        lineList.ResizeList(lineCount);
                        for (unsigned int j = 0; j < lineCount; ++j)
                        {
                            Gff4::BlockRef tmp2;
                            const Gff4::BlockRef *__restrict source =
                                static_cast<const Gff4::BlockRef *>(lineList.GetStructListElement(&tmp2, j));
                            Gff4::BlockRef line = *source;
                            if (line.block != 0)
                            {
                                unsigned int speaker = (*lines)[j]->attr58.Get();
                                unsigned int lineStrRef = (*lines)[j]->attr68.Get();
                                bool isPlayer = (*lines)[j]->attr78.Get();
                                line.SetUInt32(0x4086, &speaker);
                                line.SetUInt32(0x4087, &lineStrRef);
                                line.SetUInt8(0x4088, &isPlayer);
                            }
                        }
                    }
                }
            }
        }
    }

    if (saveStruct->HasField(0x408d))
    {
        Gff4::BlockRef groupList;
        saveStruct->GetStructListField(&groupList, 0x408d);
        if (groupList.block != 0)
        {
            ECBase::ECDynArray<PlotGroup *> *groups = plotGroups.GetValueAddress();
            unsigned int count = groups->InlineSize();
            groupList.ResizeList(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef group;
                groupList.GetStructListElement(&group, i);
                PlotGroup *g = (*groups)[i];
                group.SetStringById(0x408e, g->resRef.GetValueAddress());
                bool expanded = g->expandedInCurrentQuests.Get();
                group.SetUInt8(0x408f, &expanded);
                expanded = g->expandedInCompletedQuests.Get();
                group.SetUInt8(0x4090, &expanded);
                unsigned short priority = g->priority.Get();
                group.SetUInt16(0x4091, &priority);
            }
        }
    }

    saveStruct->SetTlkString(0x407f, &storyText);
    if (activePlot.Get() == 0)
    {
        SetJournalStringField(saveStruct, 0x407e, L"");
    }
    else
    {
        saveStruct->SetStringById(0x407e, activePlot.Get()->resRef.GetValueAddress());
    }
}

// FUNCTION: 0x006EE300
int Journal::GetCodexGroup(ECBase::ECString *entry)
{
    int result = 0;
    ECBase::ECDynArray<CodexGroup *> *v = codexGroups.GetValueAddress();
    for (unsigned int i = 0; i < (unsigned int)v->size(); ++i)
    {
        if ((*v)[i] != (CodexGroup *)result)
        {
            if ((*v)[i]->FindEntry(entry) != 0)
            {
                result = (*v)[i]->codexGroup.Get();
                break;
            }
        }
    }
    return result;
}

// FUNCTION: 0x006EE550
void Journal::RegisterHandler_MarkAllCodexAsReadMessage()
{
    MarkAllCodexAsReadHandler *handler = new MarkAllCodexAsReadHandler();
    if ((MarkAllCodexAsReadMessage::GetType::s_guard & 1) == 0)
    {
        MarkAllCodexAsReadMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MarkAllCodexAsReadMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&MarkAllCodexAsReadMessage::s_classInfo),
        reinterpret_cast<unsigned int>(handler));
}

// FUNCTION: 0x006EEA50
bool Journal::HandleMessage_MarkCodexAsReadMessage(const MarkCodexAsReadMessage &message)
{
    ECBase::ECDynArray<CodexGroup *> *v = codexGroups.GetValueAddress();
    for (unsigned int i = 0; i < v->size(); ++i)
    {
        if ((*v)[i] != 0)
        {
            CodexEntry *r = static_cast<CodexEntry *>((*v)[i]->FindEntry(const_cast<std::wstring *>(&message.name)));
            if (r != 0)
            {
                *r->updated.GetValueAddress() = false;
                r->updated.NotifyObservers();
                break;
            }
        }
    }
    RefreshCodexUpdated();
    return true;
}

// FUNCTION: 0x006EF340
void Journal::RegisterHandler_MarkCodexAsReadMessage()
{
    MarkCodexAsReadHandler *h = new MarkCodexAsReadHandler();
    if ((MarkCodexAsReadMessage::GetType::s_guard & 1) == 0)
    {
        MarkCodexAsReadMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        MarkCodexAsReadMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&MarkCodexAsReadMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x006EF5E0
unsigned char Journal::RemovePlot(const ECBase::ECString &plotResRef)
{
    ECBase::ECDynArray<JournalEntry *> *lists[3];
    lists[0] = plotList.GetValueAddress();
    lists[1] = completedPlots.GetValueAddress();
    lists[2] = &orphans;
    volatile unsigned char removed = 0;
    _ReadWriteBarrier();
    for (unsigned int i = 0; i < 3; ++i)
    {
        ECBase::ECDynArray<JournalEntry *> *list = lists[i];
        int idx = FindEntryIndexByResRef(plotResRef, list);
        if (idx != -1)
        {
            list->RemoveValue((*list)[idx]);
            removed = 1;
        }
    }
    return removed;
}

// FUNCTION: 0x006F0680
template <>
Journal::MapFindResult<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > Journal::MapTryFind<
    ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >(const ECBase::ECString &key)
{
    PlotDestinationMap::Map *m = reinterpret_cast<PlotDestinationMap::Map *>(this);
    MapFindResult<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > out;
    out.found = false;
    PlotDestinationMap::Map::iterator i = m->find(key);
    if (i != m->end())
    {
        out.found = true;
        out.it = i;
    }
    return out;
}

// FUNCTION: 0x006F13B0
PlotGroup *Journal::FindGroup(const ECBase::ECString &name)
{
    ECBase::ECDynArray<PlotGroup *> groups(*plotGroups.GetValueAddress());
    for (unsigned int i = 0; i < groups.InlineSize(); ++i)
    {
        bool eq = AtRef(groups, i)->resRef.GetValueAddress()->EqualsNoCase(name);
        if (eq)
        {
            return AtRef(groups, i);
        }
    }
    return 0;
}

// FUNCTION: 0x006F1CF0
void Journal::AddEntry(const ECBase::ECString &resRef, const LocString &name, const LocString &description,
                       const ECBase::ECString &parentPlot, const ECBase::ECString &areaTag,
                       const ECBase::ECString &offerId)
{
    JournalEntry *const entry = new JournalEntry();
    entry->resRef.Set(resRef);
    entry->unk80.Set(name);
    entry->description.Set(description);
    entry->parentPlot.Set(parentPlot);
    entry->areaTag.Set(areaTag);
    entry->offerId.Set(offerId);
    orphans.push_back(entry);
}

// FUNCTION: 0x006F1EE0
void Journal::GetUnreadCodexEntryNames(std::vector<ECBase::ECString> &outNames)
{
    ECBase::ECDynArray<CodexGroup *> &groups = *codexGroups.GetValueAddress();
    for (unsigned int i = 0; i < groups.size(); ++i)
    {
        ECBase::ECDynArray<CodexEntry *> &entries = *groups[i]->codexList.GetValueAddress();
        for (unsigned int j = 0; j < entries.size(); ++j)
        {
            if (entries[j]->updated.Get())
            {
                outNames.push_back(*entries[j]->resRef.GetValueAddress());
            }
        }
    }
}

// FUNCTION: 0x006F1FE0
void Journal::RebuildPlotGivers()
{
    ECBase::ECDynArray<CCObject *> *givers = plotGivers.GetValueAddress();
    givers->Clear(false);
    if (g_ClientOptions->attrA8.Get() != 0)
    {
        CCPlayer *player = g_clientExoApp->player;
        if (player != 0)
        {
            unsigned int areaId = player->GetControlledCreatureAreaId();
            unsigned int count = plotGiverIds.InlineSize();
            for (unsigned int i = 0; i < count; ++i)
            {
                CCObject *obj = g_clientExoApp->GetObjectById(plotGiverIds[i]);
                if (obj != 0 && obj->areaId == areaId && static_cast<unsigned char>(obj->IsActive()) != 0)
                {
                    givers->push_back(obj);
                }
            }
        }
    }
    plotGivers.NotifyObservers();
}

// FUNCTION: 0x006F20E0
void Journal::RebuildPlotDestinations()
{
    ECBase::ECDynArray<PlotTip *> *tips = plotDestinations.GetValueAddress();
    tips->DestroyAll(false);
    if (g_ClientOptions->attrA8.Get())
    {
        ECBase::ECString activeName = GetActivePlotName();
        PlotManager *plots = 0;
        CCParty *party = g_clientExoApp->GetParty();
        if (party)
            plots = party->plotManager;
        CCPlayer *player = g_clientExoApp->player;
        if (player && plots)
        {
            unsigned area = player->GetControlledCreatureAreaId();
            typedef Map<PlotDestinationMap::Key, PlotDestinationMap::Value>::Iterator Iterator;
            Iterator cursor((Iterator::UninitTag()));
            const PlotDestinationMap::Map &tree = plotDestinationMap.map;
            if (!tree.empty())
            {
                cursor.it = plotDestinationMap.map.begin();
                cursor.valid = true;
            }
            else
            {
                cursor.valid = false;
            }
            while (cursor.valid)
            {
                PlotDestinationMap::Map::iterator it = cursor.it;
                const ECBase::ECString &tag = cursor.valid ? it->first : plotDestinationMap.defaultKey;
                PlotDestinationMap::Value &guids = cursor.valid ? it->second : plotDestinationMap.defaultValue;
                ECBase::ECString text;
                bool active = false;
                for (unsigned i = 0; i < guids.size(); ++i)
                {
                    ECBase::ECString resRef = plots->GetRootPlotResRef(&guids[i]);
                    if (i == 0)
                        text = *plots->GetRootPlotName(&guids[i]).GetText();
                    if (resRef == activeName)
                    {
                        text = *plots->GetRootPlotName(&guids[i]).GetText();
                        active = true;
                        break;
                    }
                }
                for (int index = 0;; ++index)
                {
                    unsigned id = g_clientExoApp->GetModule()->ForScript_GetObjectByTag(
                        const_cast<ECBase::ECString *>(&tag), index);
                    if (id == ~0u)
                        break;
                    CCObject *object = g_clientExoApp->GetObjectById(id);
                    if (object)
                    {
                        object->SetPlotDestination(true);
                        if ((unsigned char)object->IsActive() && object->areaId == area)
                            tips->push_back(new PlotTip(&text, ObjectIdOf(object), active));
                    }
                }
                if (cursor.valid)
                {
                    ++cursor.it;
                    if (cursor.it == tree.end())
                        cursor.valid = false;
                }
            }
        }
    }
    plotDestinations.NotifyObservers();
}

// FUNCTION: 0x006F2580
void Journal::ClearChanterBoard()
{
    if (chanterBoard.Get() != 0)
    {
        chanterBoard.Get()->field58.GetValueAddress()->DestroyAll(0);
        ChanterBoard *board = chanterBoard.Get();
        if (board != 0)
        {
            delete board;
        }
        *chanterBoard.GetValueAddress() = 0;
        chanterBoard.NotifyObservers();
    }
}

// FUNCTION: 0x006F25E0
void Journal::AddConversationLine(unsigned int speaker_name_strref, unsigned int line_strref)
{
    int *arr = reinterpret_cast<int *>(conversations.GetValueAddress());
    if (arr[1] != 0)
    {
        int n = (arr[2] - arr[1]) >> 2;
        if (n != 0)
        {
            unsigned int cl = reinterpret_cast<unsigned int>(new ConversationLine(speaker_name_strref, line_strref));
            int first = arr[1];
            line_strref = cl;
            ConversationRecord **p;
            if (first == 0 || (n = (arr[2] - first) >> 2) == 0)
            {
                p = &ECBase::ECDynArray<ConversationRecord *>::s_default;
            }
            else
            {
                unsigned int idx = 0;
                if (!(idx < (unsigned int)n))
                {
                    _invalid_parameter_noinfo();
                }
                p = reinterpret_cast<ConversationRecord **>(arr[1]);
            }
            (*p)->attr.GetValueAddress()->push_back(*reinterpret_cast<ConversationLine **>(&line_strref));
        }
    }
}

// FUNCTION: 0x006F26B0
void Journal::AddPlayerConversationLine(unsigned int line_strref)
{
    ECBase::ECDynArray<ConversationRecord *> *arr = conversations.GetValueAddress();
    int *raw = reinterpret_cast<int *>(arr);
    if (raw[1] != 0)
    {
        int n = (raw[2] - raw[1]) >> 2;
        if (n != 0)
        {
            LocString local;
            CCCreature *creature = g_clientExoApp->GetControlledCreature();
            if (creature != 0)
            {
                unsigned char *src = reinterpret_cast<unsigned char *>(creature->nameAttribute.GetValueAddress());
                local.resolved = src[0];
                local.stringId = *reinterpret_cast<unsigned int *>(src + 4);
                local.text.operator=(*reinterpret_cast<ECBase::ECString *>(src + 8));
                local.tlkFlag = src[0x24];
                local.hasText = src[0x25];
                local.isLiteral = src[0x26];
            }
            AppendConversationLine(arr, new ConversationLine(line_strref));
        }
    }
}

// FUNCTION: 0x006F3BC0
bool Journal::HandleMessage_ClearChanterBoardMessage(const ClearChanterBoardMessage &message)
{
    (void)message;
    ClearChanterBoard();
    return true;
}

// FUNCTION: 0x006F3BD0
unsigned int Journal::DefineSaveStruct(Gff4::RootedFile *file)
{
    Gff4::Template d0(0x54534551);
    AddFieldInline(d0, 0x407e, 0xe);
    AddFieldInline(d0, 0x407b, 0x11);
    AddFieldInline(d0, 0x407c, 0x11);
    AddFieldInline(d0, 0x407d, 0xe);
    AddFieldInline(d0, 0x4080, 0xe);
    AddFieldInline(d0, 0x408b, 0);
    AddFieldInline(d0, 0x408c, 0xe);
    AddFieldInline(d0, 0x409c, 0);
    AddFieldInline(d0, 0x409d, 0xe);
    unsigned int id0 = (unsigned int)file->AddTemplate(&d0);

    Gff4::Template d1(0x54534450);
    AddFieldInline(d1, 0x4082, 0xe);
    AddFieldInline(d1, 0x4083, 0x8000000e);
    unsigned int id1 = (unsigned int)file->AddTemplate(&d1);

    Gff4::Template d2(0x4e494c43);
    AddFieldInline(d2, 0x4086, 4);
    AddFieldInline(d2, 0x4087, 4);
    AddFieldInline(d2, 0x4088, 0);
    unsigned int id2 = (unsigned int)file->AddTemplate(&d2);

    Gff4::Template d3(0x564e4f43);
    AddFieldInline(d3, 0x4085, id2 | 0xc0000000);
    unsigned int id3 = (unsigned int)file->AddTemplate(&d3);

    Gff4::Template d4(0x554f5247);
    AddFieldInline(d4, 0x408e, 0xe);
    AddFieldInline(d4, 0x408f, 0);
    AddFieldInline(d4, 0x4090, 0);
    AddFieldInline(d4, 0x4091, 2);
    unsigned int id4 = (unsigned int)file->AddTemplate(&d4);

    Gff4::Template d5(0x4c4e524a);
    AddFieldInline(d5, 0x4079, id0 | 0xc0000000);
    AddFieldInline(d5, 0x407a, id0 | 0xc0000000);
    AddFieldInline(d5, 0x408a, id0 | 0xc0000000);
    AddFieldInline(d5, 0x4081, id1 | 0xc0000000);
    AddFieldInline(d5, 0x4084, id3 | 0xc0000000);
    AddFieldInline(d5, 0x407f, 0x11);
    AddFieldInline(d5, 0x407e, 0xe);
    AddFieldInline(d5, 0x408d, id4 | 0xc0000000);
    return (unsigned int)file->AddTemplate(&d5);
}

// FUNCTION: 0x006F4080
void Journal::SetActivePlot(ECBase::ECString *plotResRef)
{
    SmartData::IAttribute *attr = &activePlot;
    JournalEntry **active = activePlot.GetValueAddress();
    *active = 0;
    if (plotResRef->size() != 0)
    {
        ECBase::ECDynArray<JournalEntry *> &plots = *plotList.GetValueAddress();
        for (unsigned int i = 0; i < (unsigned int)plots.size(); ++i)
        {
            if (*plotResRef == *plots[i]->resRef.GetValueAddress())
            {
                *active = plots[i];
                break;
            }
        }
    }
    RebuildPlotDestinations();
    attr->NotifyObservers();
}

// FUNCTION: 0x006F4150
void Journal::AddCodexEntry(int groupId, const ECBase::ECString &entryName, const TlkString &text)
{
    ECBase::ECDynArray<CodexGroup *> *groups = codexGroups.GetValueAddress();
    for (unsigned int i = 0; i < groups->size(); ++i)
    {
        if ((*groups)[i]->codexGroup.Get() == groupId)
        {
            CodexGroup *g = (*groups)[i];
            if (g)
            {
                CodexEntry *entry = new CodexEntry(entryName, text);
                AppendCodexEntry(g->codexList, entry);
            }
            break;
        }
    }
}

// FUNCTION: 0x006F42D0
void Journal::UpdateCodexEntry(ECBase::ECString *resref, unsigned int flag, const TlkString *text, bool updated,
                               bool notify, bool uber)
{
    ECBase::ECString *entryResRef = resref;
    const TlkString *description = text;
    ECBase::ECDynArray<CodexGroup *> *list = codexGroups.GetValueAddress();
    for (unsigned int i = 0; i < list->size(); i++)
    {
        if ((*list)[i] != 0)
        {
            CodexEntry *entry = static_cast<CodexEntry *>((*list)[i]->FindEntry(entryResRef));
            if (entry != 0)
            {
                bool locked = entry->locked.Get();
                entry->SetDescription(flag, *description, updated);
                if (updated)
                {
                    *(*list)[i]->updated.GetValueAddress() = true;
                    *codexUpdated.GetValueAddress() = true;
                }
                if (notify)
                {
                    CCParty *party = g_clientExoApp->GetParty();
                    if (party != 0)
                    {
                        if (!locked)
                        {
                            goto normalAlert;
                        }
                        {
                            ECBase::ECString copy(*entry->resRef.GetValueAddress());
                            ECBase::ECString::size_type pos;
                            {
                                ECBase::ECString tmp("cod_aow_spellcombo");
                                pos = copy.find(tmp, 0);
                            }
                            if (pos != ECBase::ECString::npos)
                            {
                                ECBase::ECString sub = copy.CheckedSubstring(0x12, 0xffffffff);
                                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x43445343,
                                                                                             &sub, 0);
                            }
                        }
                        if (uber)
                        {
                            party = g_clientExoApp->GetParty();
                            LocString *ls = entry->name.GetValueAddress();
                            ECBase::ECString *lt = ls->GetText();
                            party->notifications.AddUberCodexAlert(entryResRef, lt);
                        }
                        else
                        {
                        normalAlert:
                            party = g_clientExoApp->GetParty();
                            party->notifications.AddCodexAlert(reinterpret_cast<unsigned int>(entryResRef), 0);
                        }

                        AIMaster *ai;
                        if (g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0 &&
                            (ai = g_clientExoApp->aiMaster) != 0)
                        {
                            CCModule *mod = g_clientExoApp->GetModule();
                            unsigned int attr = mod->CGameObject_data.Get();
                            CScriptEvent *ev = new CScriptEvent();
                            ev->type = 0x64;
                            ev->creator = attr;
                            ev->SetString(0, entryResRef);
                            if (locked && !entry->locked.Get())
                            {
                                ev->SetInteger(0, 1);
                            }
                            else
                            {
                                ev->SetInteger(0, 0);
                            }
                            LocString *name = entry->name.GetValueAddress();
                            ev->SetInteger(1, (int)name->stringId);
                            ev->SetInteger(2, (int)description->stringId);
                            ai->AddEventDeltaTime(0, 0, (int)attr, (int)attr, 10, (int)ev);
                        }
                    }
                }
                break;
            }
        }
    }
}

// FUNCTION: 0x006F4640
void Journal::AddPlotGiver(unsigned int objectId)
{
    ECBase::ECDynArray<unsigned int> *list = &plotGiverIds;
    if (list->IndexOf(objectId) == -1)
    {
        list->push_back(objectId);
    }
    RebuildPlotGivers();
}

// FUNCTION: 0x006F4680
void Journal::RemovePlotGiver(unsigned int objectId)
{
    plotGiverIds.RemoveValue(objectId);
    RebuildPlotGivers();
}

// FUNCTION: 0x006F46A0
void Journal::BuildChanterBoard(int requestedBoardId)
{
    ClearChanterBoard();
    ChanterBoard **slot;
    ChanterBoard *board = new ChanterBoard;
    slot = chanterBoard.GetValueAddress();
    *slot = board;
    chanterBoard.NotifyObservers();
    C2DASource *table = g_rules->gdaStore->FindTable(0x73);
    if (table != 0)
    {
        ECBase::ECString boardName;
        ECBase::ECString description;
        int descriptionId = 0;
        int row = requestedBoardId;
        bool validBoard;
        if (table->GetStringByRowId(row, 0xdd5e6f00, &boardName) &&
            table->GetStringByRowId(row, 0xb49ca166, &description) &&
            table->GetIntByRowId(row, 0x46e25c69, &descriptionId))
        {
            validBoard = true;
        }
        else
        {
            validBoard = false;
        }
        table = g_rules->gdaStore->FindTable(0x74);
        if (validBoard && table != 0)
        {
            int value = descriptionId;
            if (value != 0)
            {
                int *p = reinterpret_cast<int *>(chanterBoard.Get()->field74.GetValueAddress());
                p[1] = value;
            }
            else
            {
                chanterBoard.Get()->field74.GetValueAddress()->AssignText(DAT_00AEC7B4 + description);
            }
            chanterBoard.Get()->fieldA8.GetValueAddress()->operator=(boardName);
            chanterBoard.Get()->field58.GetValueAddress()->DestroyAll(0);
            if (EclipseGame::Get() != 0)
            {
                OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
                if (f->offerMgr != 0)
                {
                    reinterpret_cast<Stub *>(EclipseGame::Get()->GetOnlineFeatures()->offerMgr)->GetAddress_0x30();
                }
            }
            int rowCount = table->vf14();
            int i = 0;
            if (rowCount > 0)
            {
                do
                {
                    int rowId = 0;
                    int boardId = 0;
                    table->GetIntByIndices(i, 0, &rowId);
                    if (table->GetIntByRowId(rowId, 0xe24463ff, &boardId) && boardId == row)
                    {
                        int visibleFlag = 0;
                        int acceptedFlag = 0;
                        ECBase::ECString plotRef;
                        if (table->GetIntByRowId(rowId, 0x9623699d, &visibleFlag))
                        {
                            if (table->GetIntByRowId(rowId, 0x861798a2, &acceptedFlag))
                            {
                                if (table->GetStringByRowId(rowId, 0x67cf4c46, &plotRef))
                                {
                                    if (!IsInCompletedPlots(plotRef))
                                    {
                                        (*slot)->AddEntry(&plotRef, visibleFlag, acceptedFlag, IsInPlotList(plotRef));
                                    }
                                }
                            }
                        }
                    }
                    i = i + 1;
                } while (i < rowCount);
            }
        }
    }
}

// FUNCTION: 0x006F4A40
void Journal::BeginConversationRecord()
{
    ECBase::ECDynArray<ConversationRecord *> *arr = InsertConversationRecord(this, new ConversationRecord);
    ECBase::ECDynArray<ConversationRecord *> *cur = conversations.GetValueAddress();
    while (cur->InlineSize() > (unsigned int)maxConversationRecords)
    {
        ConversationRecord *p = *arr->GetLast();
        if (arr->RawFirst() != 0)
        {
            ConversationRecord **&last = arr->RawLastRef();
            int n = (int)(last - arr->RawFirst());
            if ((unsigned int)n > 0)
            {
                --last;
            }
        }
        delete p;
    }
}

// FUNCTION: 0x006F4F30
void Journal::RegisterHandler_ClearChanterBoardMessage()
{
    ClearChanterBoardHandler *h;
    void *mem = ::operator new(0x10);
    if (mem != 0)
    {
        h = new (mem) ClearChanterBoardHandler;
    }
    else
    {
        h = 0;
    }
    if (!(ClearChanterBoardMessage::GetType::s_guard & 1))
    {
        ClearChanterBoardMessage::GetType::s_guard |= 1;
        if (!(Messages::GameMessage::GetType::s_guard & 1))
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ClearChanterBoardMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&ClearChanterBoardMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x006F4FB0
bool Journal::HandleMessage_SetActiveQuestMessage(const SetActiveQuestMessage &message)
{
    ECBase::ECString local(*reinterpret_cast<const ECBase::ECString *>(&message.name));
    SetActivePlot(&local);
    return true;
}

static __forceinline void AppendEntry(
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup> &attr,
    JournalEntry *const &value)
{
    ECBase::ECDynArray<JournalEntry *> *vec = attr.GetValueAddressForChange();
    if (vec->InlineSize() < vec->capacity())
    {
        JournalEntry **last = vec->RawLast();
        *last = value;
        vec->RawLastRef() = last + 1;
    }
    else
    {
        vec->insert(vec->end(), value);
    }
    attr.NotifyObservers();
}

static __forceinline void SetBoolAttr(SmartData::Attribute<bool> &attr, bool value)
{
    *attr.GetValueAddress() = value;
    attr.NotifyObservers();
}

static __forceinline void CallSetActivePlot(Journal *self, const ECBase::ECString &name)
{
    self->SetActivePlot(const_cast<ECBase::ECString *>(&name));
}

// FUNCTION: 0x006F5380
void Journal::CompletePlot(const ECBase::ECString &resref, bool fireEvent)
{
    ECBase::ECDynArray<JournalEntry *> *list = plotList.GetValueAddress();
    int index = FindEntryIndexByResRef(resref, list);
    if (index == -1)
    {
        return;
    }
    JournalEntry *entry = (*list)[index];
    SetBoolAttr(entry->completed, true);
    if (!entry->parentPlot.GetValueAddress()->empty())
    {
        return;
    }
    ECBase::ECDynArray<JournalEntry *> entries(0);
    for (unsigned int i = 0; i < list->InlineSize(); ++i)
    {
        // The vector's own range check runs before the defaulting accessor: its
        // dead _invalid_parameter path is removed, but the accessor's range test
        // (the same test as the loop's) stays in the exe (+0xcb..+0xd9).
        list->CheckedAt(i);
        JournalEntry *item = (*list)[i];
        JournalEntry *root = item;
        int parentIndex;
        do
        {
            parentIndex = FindEntryIndexByResRef(*root->parentPlot.GetValueAddress(), list);
            if (parentIndex != -1)
            {
                root = (*list)[parentIndex];
            }
        } while (parentIndex != -1);
        if (root->resRef.GetValueAddress()->EqualsNoCase(resref) && entries.IndexOf(item) == -1)
        {
            entries.push_back(item);
        }
    }
    for (unsigned int i = 0; i < entries.InlineSize(); ++i)
    {
        *entries[i]->updated.GetValueAddress() = false;
        entries[i]->updated.NotifyObservers();
        plotList.GetValueAddressForChange()->RemoveValue(entries[i]);
        plotList.NotifyObservers();
        AppendEntry(completedPlots, entries[i]);
    }
    if (*activePlot.GetValueAddress() == entry)
    {
        CallSetActivePlot(this, L"");
    }
    AIMaster *ai;
    if (fireEvent && g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0 && (ai = g_clientExoApp->aiMaster) != 0)
    {
        CCModule *module = g_clientExoApp->GetModule();
        unsigned int id = module->CGameObject_data.Get();
        CScriptEvent *event = new CScriptEvent;
        event->type = 0x62;
        event->creator = id;
        event->SetString(0, entry->unk80.GetValueAddress()->GetText());
        ai->AddEventDeltaTime(0, 0, id, id, 10, reinterpret_cast<int>(event));
    }
}

// FUNCTION: 0x006F5750
void Journal::SortCodexEntries()
{
    int index = 1;
    ECBase::ECDynArray<CodexGroup *> *groups = codexGroups.GetValueAddress();
    unsigned int g = 0;
    if (groups->size() > 0U)
    {
        do
        {
            CodexGroup **gp = &(*groups)[g];
            ECBase::ECDynArray<CodexEntry *> *ents = (*gp)->codexList.GetValueAddress();
            if (ents->InlineSize() == 0)
            {
                delete (*groups)[g];
                groups->RemoveValue((*groups)[g]);
                g--;
            }
            else
            {
                CodexEntry **last = ents->RawLast();
                CodexEntryNameLess pred;
                if (ents->RawFirst() > last)
                {
                    _invalid_parameter_noinfo();
                }
                CodexEntry **first = ents->RawFirst();
                if (first > ents->RawLast())
                {
                    _invalid_parameter_noinfo();
                }
                std::_Sort(first, last, (int)(last - first), pred);
                unsigned int i = 0;
                if (ents->size() > 0U)
                {
                    do
                    {
                        CodexEntry **ep = &(*ents)[i];
                        (*ep)->index.Set(index);
                        index = index + 1;
                        i = i + 1;
                    } while (i < ents->size());
                }
            }
            g = g + 1;
        } while (g < groups->size());
    }
}

// FUNCTION: 0x006F58E0
void Journal::RemovePlotDestination(ECBase::ECString *tag, ECBase::ECString *plotGuid)
{
    MapFindResult<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > r =
        reinterpret_cast<Journal *>(&plotDestinationMap)
            ->MapTryFind<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >(*tag);
    if (r.found)
    {
        ECBase::ECDynArray<ECBase::ECString> *list = &r.it->second;
        list->Vector_RemoveValue(*plotGuid);
        if (list->InlineSize() == 0)
        {
            plotDestinationMap.map.erase(r.it);
            int count = 0;
            unsigned int id = (unsigned int)g_clientExoApp->GetModule()->ForScript_GetObjectByTag(tag, count);
            while (id != 0xffffffff)
            {
                CCObject *obj = g_clientExoApp->GetObjectById(id);
                if (obj != 0)
                {
                    obj->SetPlotDestination(false);
                }
                ++count;
                id = (unsigned int)g_clientExoApp->GetModule()->ForScript_GetObjectByTag(tag, count);
            }
        }
    }
    RebuildPlotDestinations();
}

// FUNCTION: 0x006F5D20
void Journal::RegisterHandler_SetActiveQuestMessage()
{
    SetActiveQuestHandler *h = new SetActiveQuestHandler();
    if ((SetActiveQuestMessage::GetType::s_guard & 1) == 0)
    {
        SetActiveQuestMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetActiveQuestMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry *>(this)->Register(
        reinterpret_cast<unsigned int *>(StaticClassInfo()),
        reinterpret_cast<unsigned int *>(&SetActiveQuestMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// FUNCTION: 0x006F5DA0
void Journal::CompletePlotGroup(const ECBase::ECString &groupName, bool postEvent)
{
    ECBase::ECDynArray<JournalEntry *> ids(*plotList.GetValueAddress());
    unsigned int count = ids.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        JournalEntry **p;
        if (ids.RawFirst() != 0 && i < (unsigned int)(ids.RawLast() - ids.RawFirst()))
        {
            p = ids.RawFirst() + i;
        }
        else
        {
            p = &ECBase::ECDynArray<JournalEntry *>::s_default;
        }
        if (*(*p)->name.GetValueAddress() == groupName)
        {
            if (i < ids.InlineSize())
            {
                p = ids.RawFirst() + i;
            }
            else
            {
                p = &ECBase::ECDynArray<JournalEntry *>::s_default;
            }
            CompletePlot(*(*p)->resRef.GetValueAddress(), postEvent);
        }
    }
}

// FUNCTION: 0x006F6050
void Journal::RegisterMessageHandlers()
{
    Journal *self = reinterpret_cast<Journal *>(MessageRegistry::Get());
    self->RegisterHandler_SetActiveQuestMessage();
    self = reinterpret_cast<Journal *>(MessageRegistry::Get());
    self->RegisterHandler_AcceptChantersQuestMessage();
    self = reinterpret_cast<Journal *>(MessageRegistry::Get());
    self->RegisterHandler_ClearChanterBoardMessage();
    self = reinterpret_cast<Journal *>(MessageRegistry::Get());
    self->RegisterHandler_MarkCodexAsReadMessage();
    self = reinterpret_cast<Journal *>(MessageRegistry::Get());
    self->RegisterHandler_MarkAllCodexAsReadMessage();
}

// Journal::RegisterClass (0x006F6110) remains standalone in
// src/Game/0x006F6110_Journal_RegisterClass.cpp: defining it in this TU after
// Journal::StaticClassInfo (0x006EAEE0) lets VC8 omit `mov ecx, esi` before
// SmartObject::RegisterClass via intra-TU register preservation, and its void
// tail-call to RegisterMessageHandlers conflicts with MessageReceiver's int
// RegisterClass() declaration.

// FUNCTION: 0x006F6130
void Journal::AddPlotDestination(ECBase::ECString *tag, ECBase::ECString *plotGuid, bool refresh)
{
    if (tag->size() > 0)
    {
        MapFindResult<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > found =
            reinterpret_cast<Journal *>(&plotDestinationMap)
                ->MapTryFind<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >(*tag);
        if (found.found)
        {
            const PlotDestinationMap::Map::iterator &it = found.it;
            PlotDestinationMap::Value *__restrict guids = &it->second;
            guids->push_back(*plotGuid);
        }
        else
        {
            ECBase::ECDynArray<ECBase::ECString> guids(0);
            guids.push_back(*plotGuid);
            plotDestinationMap.Insert(*tag, guids);
        }
        if (refresh)
            RebuildPlotDestinations();
    }
}

// FUNCTION: 0x006F6350
Journal::Journal()
    : plotList(ECBase::ECDynArray<JournalEntry *>(0)), completedPlots(ECBase::ECDynArray<JournalEntry *>(0)),
      orphans(0), plotGroups(ECBase::ECDynArray<PlotGroup *>(0)), codexGroups(ECBase::ECDynArray<CodexGroup *>(0)),
      activePlot((JournalEntry *)0), chanterBoard((ChanterBoard *)0), codexUpdated(false), plotGiverIds(0),
      plotDestinationMap(ECBase::ECDynArray<ECBase::ECString>(0)), plotGivers(ECBase::ECDynArray<CCObject *>(0)),
      plotDestinations(ECBase::ECDynArray<PlotTip *>(0)), conversations(ECBase::ECDynArray<ConversationRecord *>(0)),
      maxConversationRecords(25)
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        RegisterMessageHandlers();
    }
    MessageFactoryRegistry::Get()->RegisterText<SetActiveQuestMessage>(L"SetActiveQuestMessage");
    RegisterNamedMember(this, L"PlotList", &plotList);
    RegisterNamedMember(this, L"CompletedPlots", &completedPlots);
    RegisterNamedMember(this, L"PlotGroups", &plotGroups);
    RegisterNamedMember(this, L"CodexGroups", &codexGroups);
    RegisterNamedMember(this, L"Conversations", &conversations);
    RegisterNamedMember(this, L"PlotGivers", &plotGivers);
    RegisterNamedMember(this, L"PlotDestinations", &plotDestinations);
    RegisterNamedMember(this, L"ActivePlot", &activePlot);
    RegisterNamedMember(this, L"ChanterBoard", &chanterBoard);
    RegisterNamedMember(this, L"CodexUpdated", &codexUpdated);
    RegisterTokenObject(L"Journal", this);
    C2DASource *table = g_rules->gdaStore->FindTable(0x6c);
    if (table)
    {
        ECBase::ECDynArray<CodexGroup *> *groups = codexGroups.GetValueAddress();
        int n = table->vf14();
        for (int i = 0; i < n; ++i)
        {
            int enabled, id;
            bool a = table->GetIntByRowIndex((unsigned int)i, 0xeb84ee4d, &enabled);
            a &= table->GetIntByRowIndex((unsigned int)i, 0xa4227c06, &id);
            if (a && enabled)
            {
                CodexGroup *g = new CodexGroup(LocString((unsigned int)id), i);
                groups->push_back(g);
            }
        }
        codexGroups.NotifyObservers();
    }
}

// FUNCTION: 0x006F6B30
Messages::ClassInfo *Journal::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x006F7070
Journal::~Journal()
{
    codexGroups.GetValueAddress()->DestroyAll(0);
    plotDestinations.GetValueAddress()->DestroyAll(0);
    completedPlots.GetValueAddress()->DestroyAll(0);
    plotList.GetValueAddress()->DestroyAll(0);
    plotGroups.GetValueAddress()->DestroyAll(0);
    plotGivers.GetValueAddress()->Clear(false);
    ClearTokenObject(L"Journal");
    conversations.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x006F8320
Journal::Journal(const Journal &source)
    : SmartData::SmartObject(source), plotList(source.plotList), completedPlots(source.completedPlots),
      orphans(source.orphans), plotGroups(source.plotGroups), codexGroups(source.codexGroups),
      activePlot(source.activePlot), chanterBoard(source.chanterBoard), codexUpdated(source.codexUpdated),
      plotGiverIds(source.plotGiverIds), plotDestinationMap(source.plotDestinationMap), plotGivers(source.plotGivers),
      plotDestinations(source.plotDestinations), conversations(source.conversations), storyText(source.storyText),
      storyPlot(source.storyPlot), maxConversationRecords(source.maxConversationRecords)
{
}

// FUNCTION: 0x006F8530
SmartData::SmartObject *Journal::Clone()
{
    return new Journal(*this);
}

// FUNCTION: 0x0075BC10
ECBase::ECString Journal::GetStoryPlotResRef()
{
    return storyPlot;
}

static __forceinline unsigned int JournalEntryCount(const ECBase::ECDynArray<JournalEntry *> &entries)
{
    JournalEntry **first = entries.RawFirst();
    const ECBase::ECDynArray<JournalEntry *> *range = 0;
    if (first)
    {
        range = &entries;
    }
    return first ? static_cast<unsigned int>(range->RawLast() - first) : 0;
}

// FUNCTION: 0x006F5040
void Journal::UpdateEntry(const ECBase::ECString &resRef, const LocString &name, const LocString &description,
                          const ECBase::ECString &parentPlot, const ECBase::ECString &areaTag,
                          const ECBase::ECString &offerId, const ECBase::ECString &areaName, const bool &completed,
                          const bool &updated)
{
    LocString &key = const_cast<LocString &>(name);
    if (FindEntryIndexByName(key, completedPlots) != -1)
        return;

    unsigned int index = FindEntryIndexByName(key, plotList);
    if (index != static_cast<unsigned int>(-1))
    {
        JournalEntry *entry = (*plotList.GetValueAddress())[index];
        entry->description.Set(description);
        entry->updated.Set(true);
    }
    else
    {
        JournalEntry *entry = new JournalEntry();
        entry->resRef.Set(resRef);
        entry->unk80.Set(name);
        entry->description.Set(description);
        entry->areaTag.Set(areaTag);
        entry->name.Set(areaName);
        entry->completed.Set(completed);
        entry->updated.Set(updated);
        entry->offerId.Set(offerId);
        if (!parentPlot.empty())
        {
            if (IsInPlotGroups(const_cast<ECBase::ECString *>(&parentPlot)))
            {
                entry->name.Set(parentPlot);
                FindGroup(*entry->name.GetValueAddress())->AssignIdIfUnset();
            }
            else
            {
                entry->parentPlot.Set(parentPlot);
            }
        }
        ECBase::ECDynArray<JournalEntry *> *plots = plotList.GetValueAddress();
        plots->push_back(entry);
        if (!activePlot.Get())
            SetActivePlot(const_cast<ECBase::ECString *>(&resRef));

        for (unsigned int i = 0; i < JournalEntryCount(orphans); ++i)
        {
            JournalEntry *orphan = orphans[i];
            JournalEntry *removal = orphan;
            ECBase::ECString *parent = orphan->parentPlot.GetValueAddress();
            if (parent->EqualsNoCase(resRef))
            {
                UpdateEntry(*orphan->resRef.GetValueAddress(), *orphan->unk80.GetValueAddress(),
                            *orphan->description.GetValueAddress(), *parent, *orphan->areaTag.GetValueAddress(),
                            *orphan->offerId.GetValueAddress(), L"", false, true);
                orphans.RemoveValue(removal);
                delete orphan;
                --i;
            }
        }
    }
    plotList.NotifyObservers();
}

template <class T> int ECBase::ECDynArray<T>::IndexOf(const T &value)
{
    typename std::vector<T>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end())
    {
        return -1;
    }
    return it - this->begin();
}

static __forceinline PlotGroup *AppendPlotGroup(
    SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup> &attr,
    PlotGroup *value)
{
    ECBase::ECDynArray<PlotGroup *> *arr = attr.GetValueAddress();
    if (arr->IndexOf(value) == -1)
    {
        arr->push_back(value);
        attr.NotifyObservers();
        return value;
    }
    attr.NotifyObservers();
    return value;
}

// FUNCTION: 0x006F1DF0
PlotGroup *Journal::AddPlotGroup(const ECBase::ECString &groupName, const LocString &groupData)
{
    PlotGroup *found = FindGroup(groupName);
    if (found == 0)
    {
        PlotGroup *created =
            new PlotGroup(const_cast<ECBase::ECString *>(&groupName), const_cast<LocString *>(&groupData));
        return AppendPlotGroup(plotGroups, created ? created : found);
    }
    found->name.Set(groupData);
    return found;
}
