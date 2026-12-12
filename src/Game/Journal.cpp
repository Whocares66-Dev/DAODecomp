// The original translation unit of the object 0x006EACE0..0x006F87A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <new>
#include <cstddef>
#include <algorithm>
#include <string>
#include <vector>
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "Map.h"
#include "Messages/ClassInfo.h"
#include "Messages/IObservable.h"
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include "Gff4/FieldIds.h"
#include "Gff4/TemplateView.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerArrayTraits.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "TlkString.h"
#include "CRules.h"
#include "CCParty.h"
#include "CreatureAbilities.h"
#include "CodexEntry.h"
#include "NoWinClassMacros.h"
#include "SetActiveQuestMessage.h"
#include "Messages/DataStream.h"
#include "Journal.h"
#include "LocString.h"
#include "JournalEntry.h"
#include "PlotGroup.h"
#include "CodexGroup.h"
#include "ChanterBoard.h"
#include "ChanterEntry.h"
#include "PlotTip.h"
#include "ConversationRecord.h"
#include "ConversationLine.h"
#include "PlotManager.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCPlayer.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "C2DASource.h"
#include "AIMaster.h"
#include "CScriptEvent.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "OfferManager.h"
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
#include "Gff4/BlockRef.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include <sstream>
#include "IGUISystem.h"
#include "GUI/GUILoading.h"

extern template ECBase::ECDynArray<ECBase::ECString> &ECBase::ECDynArray<ECBase::ECString>::operator=(
    const ECDynArray &);

Messages::ClassInfo SetActiveQuestMessage::s_classInfo = {-1, 0};

typedef stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> JournalMessageFactoryMap;

Messages::ClassInfo Journal::s_classInfo = {-1, 0};

extern CClientOptions *g_ClientOptions;

extern CRules *g_rules;

extern ECBase::ECString g_emptyString;

template <>
inline __declspec(noinline) ECBase::ECDynArray<CodexEntry *> *SmartData::Attribute<
    ECBase::ECDynArray<CodexEntry *> >::GetValueAddress()
{
    return &this->value;
}

typedef Map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > PlotDestinations;

static inline unsigned ObjectIdOf(CCObject *object)
{
    return object->CGameObject_data.Get();
}

#undef GetClassInfo
#undef RegisterClass

using ECBase::ECDynArray;

using ECBase::ECString;

using SmartData::Attribute;

unsigned short g_plotGroupLastId = 65535;

template <> inline __declspec(noinline) unsigned short SmartData::Attribute<unsigned short>::Get() const throw()
{
    return this->value;
}

// GOG passes the address of one zero word, including for the string fields
// (0x006F7554 and 0x006F757E). A missing string field would make the getter
// copy a full object from that slot, reading past the word.
template <class T> static inline const T &ZeroDefault(const unsigned int &word = 0)
{
    return reinterpret_cast<const T &>(word);
}

// FUNCTION: 0x006EACE0
void Gff4::Block::WriteUInt16(unsigned int offset, const unsigned short *value)
{
    memcpy(data + offset, value, sizeof(*value));
}

// FUNCTION: 0x006EAD00
SetActiveQuestMessage::SetActiveQuestMessage()
{
}

// FUNCTION: 0x006EAD60
Messages::ClassInfo *SetActiveQuestMessage::GetType() const
{
    return StaticClassInfo();
}

// FUNCTION: 0x006EADA0
void SetActiveQuestMessage::InitType()
{
    if (StaticClassInfo()->id == -1)
    {
        Messages::GameMessage::StaticClassInfo();
    }
}

// FUNCTION: 0x006EAE00
ECBase::ECString *SetActiveQuestMessage::GetName()
{
    static ECBase::ECString s_name(L"SetActiveQuestMessage");
    return &s_name;
}

// From
// src/Messaging/0x006EAE70_SetActiveQuestMessage_SetActiveQuestMessage_constSetActiveQuestMessage.cpp
// FUNCTION: 0x006EAE70
SetActiveQuestMessage::SetActiveQuestMessage(const SetActiveQuestMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// FUNCTION: 0x006EAEE0
inline DAO_IMPLEMENT_CLASS_INFO(Journal, SmartData::SmartObject::StaticClassInfo());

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

// FUNCTION: 0x006EAFE0 SmartData::Attribute<unsigned short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006EB020 [thunk]:SmartData::Attribute<unsigned short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EB030 SmartData::Attribute<unsigned short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EB090 SmartData::Attribute<unsigned short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetNumber
// FUNCTION: 0x006EB0B0 SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromAttribute
// FUNCTION: 0x006EB100 SmartData::Attribute<JournalEntry *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006EB130 [thunk]:SmartData::Attribute<JournalEntry *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EB140 SmartData::Attribute<JournalEntry *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EB1A0 SmartData::Attribute<ChanterBoard *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006EB1D0 SmartData::Attribute<ChanterBoard *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::NotifyObservers
// FUNCTION: 0x006EB1E0 [thunk]:SmartData::Attribute<ChanterBoard *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EB1F0 SmartData::Attribute<ChanterBoard *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x006EB250
void Gff4::BlockRef::SetUInt16(unsigned int label, const unsigned short &value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(label);
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) != 2)
            return;
        block->WriteUInt16(GetFieldOffset(field) + blockOffset, &value);
    }
}

// FUNCTION: 0x006EB2C0 SmartData::Attribute<unsigned short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006EB2E0 SmartData::Attribute<JournalEntry *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006EB300 SmartData::Attribute<ChanterBoard *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'

// FUNCTION: 0x006EB320
Messages::Message *SetActiveQuestMessage::Create()
{
    return new SetActiveQuestMessage();
}

// FUNCTION: 0x006EB390
template <>
inline SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<TlkString>(other.value)
{
}

// FUNCTION: 0x006EB450
Messages::Message *SetActiveQuestMessage::Clone()
{
    return new SetActiveQuestMessage(*this);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SetActiveQuestMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void SetActiveQuestMessage::vf0C()
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetActiveQuestMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SetActiveQuestMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SetActiveQuestMessage::vf20(int, int, int, int)
{
}

// Read: the exe folds this body with GUI::GoToCodexMessage::Read (0x006092D0)
void SetActiveQuestMessage::Read(Messages::DataStream *stream)
{
    stream->ReadString(&name);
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

// FUNCTION: 0x006EB5C0
void PlotGroup::AssignIdIfUnset()
{
    if (priority.Get() == 0xffff)
    {
        g_plotGroupLastId = g_plotGroupLastId + 1;
        priority.Set(g_plotGroupLastId);
    }
}

// FUNCTION: 0x006EB600
ConversationLine::~ConversationLine()
{
}

// FUNCTION: 0x006EB690 [thunk]:ConversationLine::`vector deleting destructor'
// FUNCTION: 0x006EB6A0 [thunk]:ConversationLine::`vector deleting destructor'
// FUNCTION: 0x006EB6B0 [thunk]:ConversationLine::`vector deleting destructor'

// FUNCTION: 0x006EB700
unsigned short Gff4::Block::ReadUInt16Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 2 <= this->size)
    {
        return ReadUInt16(this, offset);
    }
    return 0;
}

// FUNCTION: 0x006EB850
bool Journal::HandleMessage(const AcceptChantersQuestMessage &message)
{
    unsigned int count = chanterBoard.Get()->chanterEntries.GetValueAddress()->InlineSize();
    unsigned int idx = message.questIndex;
    if (idx >= count)
    {
        return false;
    }
    ChanterEntry *entry = (*chanterBoard.Get()->chanterEntries.GetValueAddress())[idx];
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
                unsigned int owner = g_clientExoApp->GetControlledCreatureId();
                pm->SetPlotFlag(guid, entry->acceptFlag, true, true, owner);
            }
        }
    }
    return true;
}

// FUNCTION: 0x006EB9B0
int Journal::FindEntryIndexByName(
    const LocString &key,
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup> &list)
{
    ECBase::ECDynArray<JournalEntry *> *arr = list.GetValueAddress();
    unsigned int count = arr->InlineSize();
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            if (*(*arr)[i]->title.GetValueAddress() == key)
            {
                return i;
            }
            ++i;
        } while (i < count);
    }
    return -1;
}

// FUNCTION: 0x006EBA40
int Journal::FindEntryIndexByResRef(const ECBase::ECString &key, ECBase::ECDynArray<JournalEntry *> *list)
{
    unsigned int count = list->InlineSize();
    for (unsigned int i = 0; i < count; i++)
    {
        if (*(*list)[i]->resRef.GetValueAddress() == key)
        {
            return i;
        }
    }
    return -1;
}

// FUNCTION: 0x006EBAC0
bool Journal::IsInPlotGroups(const ECBase::ECString *resref)
{
    for (unsigned int i = 0; i < plotGroups.GetValueAddress()->size(); ++i)
    {
        if ((*plotGroups.GetValueAddress())[i]->resRef.GetValueAddress()->EqualsNoCase(*resref))
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x006EBB30
int Journal::GetPlotGiverCount()
{
    return plotGivers.GetValueAddress()->InlineSize();
}

// FUNCTION: 0x006EBB50
int Journal::GetPlotDestinationCount()
{
    return plotDestinations.GetValueAddress()->InlineSize();
}

// FUNCTION: 0x006EBB70
bool Journal::IsInPlotList(const ECBase::ECString &resref)
{
    ECBase::ECDynArray<JournalEntry *> *arr = plotList.GetValueAddress();
    int count = arr->InlineSize();
    int i = 0;
    if (0 < count)
    {
        do
        {
            JournalEntry *entry = (*arr)[i];
            if (*entry->resRef.GetValueAddress() == resref)
            {
                return true;
            }
            ++i;
        } while (i < count);
    }
    return false;
}

// FUNCTION: 0x006EBBF0
bool Journal::IsInCompletedPlots(const ECBase::ECString &resref)
{
    ECBase::ECDynArray<JournalEntry *> *arr = completedPlots.GetValueAddress();
    int count = arr->InlineSize();
    int i = 0;
    if (0 < count)
    {
        do
        {
            JournalEntry *entry = (*arr)[i];
            if (*entry->resRef.GetValueAddress() == resref)
            {
                return true;
            }
            ++i;
        } while (i < count);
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
            ECBase::ECDynArray<JournalEntry *> *arr = plotList.GetValueAddressForChange();
            e = (*arr)[idx];
        }
        else
        {
            idx = FindEntryIndexByResRef(*quest, completedPlots.GetValueAddress());
            if (idx == -1)
            {
                return &g_emptyString;
            }
            ECBase::ECDynArray<JournalEntry *> *arr = completedPlots.GetValueAddressForChange();
            e = (*arr)[idx];
        }
        if (e)
        {
            if (e->name.GetValueAddress()->length() != 0 || e->parentPlot.Get()->length() == 0)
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

// FUNCTION: 0x006EBD60
JournalEntry::JournalEntry()
    : resRef(ECBase::ECString()), title(LocString()), description(LocString()), parentPlot(ECBase::ECString()),
      areaTag(ECBase::ECString()), completed(false), name(L""), updated(false), offerId(ECBase::ECString())
{
    AddNamedMember(L"ResRef", &resRef);
    AddNamedMember(L"Name", &this->title);
    AddNamedMember(L"Description", &description);
    AddNamedMember(L"ParentPlot", &parentPlot);
    AddNamedMember(L"AreaTag", &areaTag);
    AddNamedMember(L"Completed", &completed);
    AddNamedMember(L"PlotGroup", &name);
    AddNamedMember(L"Updated", &updated);
    AddNamedMember(L"OfferId", &offerId);
}

// FUNCTION: 0x006EC2F0 [thunk]:JournalEntry::`vector deleting destructor'
// FUNCTION: 0x006EC300 [thunk]:JournalEntry::`vector deleting destructor'
// FUNCTION: 0x006EC310 [thunk]:JournalEntry::`vector deleting destructor'
// FUNCTION: 0x006EC320 JournalEntry::~JournalEntry
// FUNCTION: 0x006EC400 JournalEntry::`scalar deleting destructor'

// FUNCTION: 0x006EC420
PlotGroup::PlotGroup(const ECBase::ECString &resRefIn, const LocString &nameIn)
    : resRef(resRefIn), name(nameIn), expandedInCurrentQuests(true), expandedInCompletedQuests(true), priority(0xffff)
{
    AddNamedMember(L"ResRef", &resRef);
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"ExpandedInCurrentQuests", &expandedInCurrentQuests);
    AddNamedMember(L"ExpandedInCompletedQuests", &expandedInCompletedQuests);
    AddNamedMember(L"Priority", &priority);
}

// FUNCTION: 0x006EC6E0 [thunk]:PlotGroup::`vector deleting destructor'
// FUNCTION: 0x006EC6F0 [thunk]:PlotGroup::`vector deleting destructor'
// FUNCTION: 0x006EC700 [thunk]:PlotGroup::`vector deleting destructor'

// FUNCTION: 0x006EC710 PlotGroup::~PlotGroup
// FUNCTION: 0x006EC7B0 PlotGroup::`scalar deleting destructor'

// FUNCTION: 0x006EC7D0
CodexEntry *CodexGroup::FindEntry(const ECBase::ECString *resRef)
{
    CodexEntry *result = 0;
    ECBase::ECDynArray<CodexEntry *> *list = codexList.GetValueAddress();
    for (unsigned int i = 0; i < list->size(); ++i)
    {
        if (*(*list)[i]->resRef.GetValueAddress() == *resRef)
        {
            result = (*list)[i];
            break;
        }
    }
    return result;
}

// FUNCTION: 0x006EC880
void CodexGroup::RefreshUpdated()
{
    bool any = false;
    ECBase::ECDynArray<CodexEntry *> *list = codexList.GetValueAddress();
    for (unsigned int i = 0; i < list->size(); ++i)
    {
        if ((*list)[i]->updated.Get())
        {
            any = true;
        }
    }
    *updated.GetValueAddress() = any;
    updated.NotifyObservers();
}

// FUNCTION: 0x006EC900
void CodexGroup::ClearUpdated()
{
    ECBase::ECDynArray<CodexEntry *> *list = codexList.GetValueAddress();
    for (unsigned int i = 0; i < list->size(); ++i)
    {
        *(*list)[i]->updated.GetValueAddress() = false;
        CodexEntry *entry = (*list)[i];
        entry->updated.NotifyObservers();
    }
    *updated.GetValueAddress() = false;
    updated.NotifyObservers();
}

// FUNCTION: 0x006EC9B0
PlotTip::PlotTip(ECBase::ECString *tip, unsigned int objectId, bool active)
    : object(objectId), tooltip(*tip), activeQuest(active)
{
    AddNamedMember(L"Object", &object);
    AddNamedMember(L"Tooltip", &tooltip);
    AddNamedMember(L"ActiveQuest", &activeQuest);
}

// FUNCTION: 0x006ECB70 [thunk]:PlotTip::`vector deleting destructor'
// FUNCTION: 0x006ECB80 [thunk]:PlotTip::`vector deleting destructor'
// FUNCTION: 0x006ECB90 [thunk]:PlotTip::`vector deleting destructor'
// FUNCTION: 0x006ECBA0 PlotTip::~PlotTip
// FUNCTION: 0x006ECC20 PlotTip::`scalar deleting destructor'

// FUNCTION: 0x006ECC40
ChanterEntry::ChanterEntry()
    : name(LocString()), journalText(LocString()), accepted(false), plotRef(ECBase::ECString()),
      field_FC(ECBase::ECString())
{
    AddNamedMember(L"PlotName", &name);
    AddNamedMember(L"JournalText", &journalText);
    AddNamedMember(L"PlotResRef", &plotRef);
    AddNamedMember(L"Accepted", &accepted);
    acceptFlag = 0;
}

// FUNCTION: 0x006ECEF0 [thunk]:ChanterEntry::`vector deleting destructor'
// FUNCTION: 0x006ECF00 [thunk]:ChanterEntry::`vector deleting destructor'
// FUNCTION: 0x006ECF10 [thunk]:ChanterEntry::`vector deleting destructor'
// FUNCTION: 0x006ECF20 ChanterEntry::~ChanterEntry
// FUNCTION: 0x006ECFC0 ChanterEntry::`scalar deleting destructor'

// FUNCTION: 0x006ECFE0
ConversationLine::ConversationLine(unsigned int speaker_name_strref, unsigned int line_strref)
    : attr58(speaker_name_strref), attr68(line_strref), attr78(false)
{
    AddNamedMember(L"Speaker", &attr58);
    AddNamedMember(L"Line", &attr68);
    AddNamedMember(L"Player", &attr78);
}

// FUNCTION: 0x006ED1A0 ConversationLine::`scalar deleting destructor'

// FUNCTION: 0x006ED1C0
ConversationLine::ConversationLine(unsigned int line_strref)
    : SmartData::SmartObject(), attr58(0u), attr68(line_strref), attr78(true)
{
    AddNamedMember(L"Speaker", &attr58);
    AddNamedMember(L"Line", &attr68);
    AddNamedMember(L"Player", &attr78);
}

// Memberwise assignment (0x006ED4B0); visible inline here so _Copy_opt (0x006ED520)
// inlines it and unchecked_copy (0x006EF3C0) / vector::erase (0x006EFF60) /
// vector::operator= (0x006F0FC0) match the exe.
// FUNCTION: 0x006ED4B0 SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::operator=
template <>
inline SmartData::Attribute<TlkString, SmartData::NoMemberLookup> &SmartData::Attribute<
    TlkString, SmartData::NoMemberLookup>::operator=(const Attribute &other)
{
    const TlkString *value = &other ? &other.value : 0;
    value->CopyTo(&this->value);
    const ObserverNotification *notification = &other ? &other : 0;
    observers = notification->observers;
    return *this;
}

// FUNCTION: 0x006ED620
bool Journal::HandleMessage(const MarkAllCodexAsReadMessage &message)
{
    (void)message;
    ECBase::ECDynArray<CodexGroup *> *v = codexGroups.GetValueAddress();
    for (unsigned int i = 0; i < v->size(); ++i)
    {
        if ((*v)[i] != 0)
        {
            (*v)[i]->ClearUpdated();
        }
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
    for (unsigned int i = 0; i < groups->size(); ++i)
    {
        (*groups)[i]->RefreshUpdated();
        bool b = (*groups)[i]->updated.Get();
        if (b != 0)
        {
            flag = true;
        }
    }
    *codexUpdated.GetValueAddress() = flag;
    codexUpdated.NotifyObservers();
}

static inline void SetJournalStringField(Gff4::BlockRef *ref, unsigned int id, const ECBase::ECString &value)
{
    ref->SetStringById(id, &value);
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
    saveStruct->GetStructListField(&plots, Gff4::FieldId::SavegameJournalActiveList);
    saveStruct->GetStructListField(&completed, Gff4::FieldId::SavegameJournalCompleteList);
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
            elem = *plots.GetStructListElement(&tmp, i);
            JournalEntry *entry = (*entries)[i];
            elem.SetStringById(Gff4::FieldId::SavegameJournalResRef, entry->resRef.GetValueAddress());
            elem.SetTlkString(Gff4::FieldId::SavegameJournalTitle, entry->title.GetValueAddress());
            elem.SetTlkString(Gff4::FieldId::SavegameJournalText, entry->description.GetValueAddress());
            elem.SetStringById(Gff4::FieldId::SavegameJournalParentPlot, entry->parentPlot.GetValueAddress());
            elem.SetStringById(Gff4::FieldId::SavegameJournalAreaTag, entry->areaTag.GetValueAddress());
            elem.SetStringById(Gff4::FieldId::SavegameJournalOfferID, entry->offerId.GetValueAddress());
            unsigned char value;
            if (elem.HasField(Gff4::FieldId::SavegameJournalQuestCompleted))
            {
                value = entry->completed.Get();
                elem.SetUInt8(Gff4::FieldId::SavegameJournalQuestCompleted, value);
            }
            if (elem.HasField(Gff4::FieldId::SavegameJournalQuestGroup))
            {
                elem.SetStringById(Gff4::FieldId::SavegameJournalQuestGroup, entry->name.GetValueAddress());
            }
            if (elem.HasField(Gff4::FieldId::SavegameJournalQuestUpdated))
            {
                value = entry->updated.Get();
                elem.SetUInt8(Gff4::FieldId::SavegameJournalQuestUpdated, value);
            }
        }
        attr->NotifyObservers();

        entries = completedPlots.GetValueAddress();
        count = entries->InlineSize();
        completed.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef tmp;
            elem = *completed.GetStructListElement(&tmp, i);
            JournalEntry *entry = (*entries)[i];
            elem.SetStringById(Gff4::FieldId::SavegameJournalResRef, entry->resRef.GetValueAddress());
            elem.SetTlkString(Gff4::FieldId::SavegameJournalTitle, entry->title.GetValueAddress());
            elem.SetTlkString(Gff4::FieldId::SavegameJournalText, entry->description.GetValueAddress());
            elem.SetStringById(Gff4::FieldId::SavegameJournalParentPlot, entry->parentPlot.GetValueAddress());
            elem.SetStringById(Gff4::FieldId::SavegameJournalAreaTag, entry->areaTag.GetValueAddress());
            if (elem.HasField(Gff4::FieldId::SavegameJournalQuestCompleted))
            {
                unsigned char value = entry->completed.Get();
                elem.SetUInt8(Gff4::FieldId::SavegameJournalQuestCompleted, value);
            }
            if (elem.HasField(Gff4::FieldId::SavegameJournalQuestGroup))
            {
                elem.SetStringById(Gff4::FieldId::SavegameJournalQuestGroup, entry->name.GetValueAddress());
            }
        }
        completedPlots.NotifyObservers();
    }

    if (saveStruct->HasField(Gff4::FieldId::SavegameJournalOrphanList))
    {
        Gff4::BlockRef orphanList;
        saveStruct->GetStructListField(&orphanList, Gff4::FieldId::SavegameJournalOrphanList);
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
                elem = *orphanList.GetStructListElement(&tmp, i);
                JournalEntry *entry = orphans[i];
                elem.SetStringById(Gff4::FieldId::SavegameJournalResRef, entry->resRef.GetValueAddress());
                elem.SetTlkString(Gff4::FieldId::SavegameJournalTitle, entry->title.GetValueAddress());
                elem.SetTlkString(Gff4::FieldId::SavegameJournalText, entry->description.GetValueAddress());
                elem.SetStringById(Gff4::FieldId::SavegameJournalParentPlot, entry->parentPlot.GetValueAddress());
                elem.SetStringById(Gff4::FieldId::SavegameJournalAreaTag, entry->areaTag.GetValueAddress());
                if (elem.HasField(Gff4::FieldId::SavegameJournalQuestCompleted))
                {
                    unsigned char value = entry->completed.Get();
                    elem.SetUInt8(Gff4::FieldId::SavegameJournalQuestCompleted, value);
                }
                if (elem.HasField(Gff4::FieldId::SavegameJournalQuestGroup))
                {
                    elem.SetStringById(Gff4::FieldId::SavegameJournalQuestGroup, entry->name.GetValueAddress());
                }
            }
        }
    }

    saveStruct->GetStructListField(&destList, Gff4::FieldId::SavegameJournalPlotDestinationList);
    if (destList.block != 0)
    {
        typedef PlotDestinations::Iterator Iterator;
        PlotDestinations *destinations = &plotDestinationMap;
        Iterator cursor((Iterator::UninitTag()));
        destList.ResizeList(destinations->entries.size());
        if (destinations->entries.size() == 0)
        {
            cursor.valid = false;
        }
        else
        {
            cursor.it = destinations->entries.begin();
            cursor.valid = true;
        }
        unsigned int i = 0;
        while (cursor.valid)
        {
            Gff4::BlockRef tmp;
            const Gff4::BlockRef *__restrict source = destList.GetStructListElement(&tmp, i);
            Gff4::BlockRef dest = *source;
            ECBase::ECString tag(cursor.valid ? cursor.it->first : plotDestinationMap.key);
            dest.SetStringById(Gff4::FieldId::SavegameJournalPlotDestinationTag, &tag);
            Gff4::BlockRef guids;
            dest.GetStructFieldRef(&guids, Gff4::FieldId::SavegameJournalPlotDestinationGuidList);
            ECBase::ECDynArray<ECBase::ECString> &plotGuids = cursor.valid ? cursor.it->second : plotDestinationMap.defaultValue;
            unsigned int guidCount = plotGuids.InlineSize();
            guids.ResizeList(guidCount);
            for (unsigned int j = 0; j < guidCount; ++j)
            {
                guids.SetListElementString(j, &plotGuids[j]);
            }
            if (cursor.valid)
            {
                ++cursor.it;
                if (cursor.it == plotDestinationMap.entries.end())
                {
                    cursor.valid = false;
                }
            }
            ++i;
        }
    }

    if (saveStruct->HasField(Gff4::FieldId::SavegameJournalConversationList))
    {
        Gff4::BlockRef convList;
        saveStruct->GetStructListField(&convList, Gff4::FieldId::SavegameJournalConversationList);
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
                elem = *convList.GetStructListElement(&tmp, i);
                if (elem.block != 0)
                {
                    Gff4::BlockRef lineList;
                    elem.GetStructListField(&lineList, Gff4::FieldId::SavegameJournalConversationLineList);
                    if (lineList.block != 0)
                    {
                        ECBase::ECDynArray<ConversationLine *> *lines = (*records)[i]->attr.GetValueAddress();
                        unsigned int lineCount = lines->InlineSize();
                        lineList.ResizeList(lineCount);
                        for (unsigned int j = 0; j < lineCount; ++j)
                        {
                            Gff4::BlockRef tmp2;
                            const Gff4::BlockRef *__restrict source = lineList.GetStructListElement(&tmp2, j);
                            Gff4::BlockRef line = *source;
                            if (line.block != 0)
                            {
                                unsigned int speaker = (*lines)[j]->attr58.Get();
                                unsigned int lineStrRef = (*lines)[j]->attr68.Get();
                                unsigned char isPlayer = (*lines)[j]->attr78.Get();
                                line.SetUInt32(Gff4::FieldId::SavegameJournalConversationLineSpeaker, speaker);
                                line.SetUInt32(Gff4::FieldId::SavegameJournalConversationLineText, lineStrRef);
                                line.SetUInt8(Gff4::FieldId::SavegameJournalConversationLineReply, isPlayer);
                            }
                        }
                    }
                }
            }
        }
    }

    if (saveStruct->HasField(Gff4::FieldId::SavegameJournalGroupList))
    {
        Gff4::BlockRef groupList;
        saveStruct->GetStructListField(&groupList, Gff4::FieldId::SavegameJournalGroupList);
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
                group.SetStringById(Gff4::FieldId::SavegameJournalGroupResRef, g->resRef.GetValueAddress());
                unsigned char expanded = g->expandedInCurrentQuests.Get();
                group.SetUInt8(Gff4::FieldId::SavegameJournalGroupOpenInCurrent, expanded);
                expanded = g->expandedInCompletedQuests.Get();
                group.SetUInt8(Gff4::FieldId::SavegameJournalGroupOpenInCompleted, expanded);
                unsigned short priority = g->priority.Get();
                group.SetUInt16(Gff4::FieldId::SavegameJournalGroupPriority, priority);
            }
        }
    }

    saveStruct->SetTlkString(Gff4::FieldId::SavegameJournalStoryText, &storyText);
    if (activePlot.Get() == 0)
    {
        SetJournalStringField(saveStruct, Gff4::FieldId::SavegameJournalResRef, L"");
    }
    else
    {
        saveStruct->SetStringById(Gff4::FieldId::SavegameJournalResRef, activePlot.Get()->resRef.GetValueAddress());
    }
}

// FUNCTION: 0x006EE300
int Journal::GetCodexGroup(ECBase::ECString *entry)
{
    int result = 0;
    ECBase::ECDynArray<CodexGroup *> *v = codexGroups.GetValueAddress();
    for (unsigned int i = 0; i < v->size(); ++i)
    {
        if ((*v)[i] != 0)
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

// FUNCTION: 0x006EEA50
bool Journal::HandleMessage(const MarkCodexAsReadMessage &message)
{
    ECBase::ECDynArray<CodexGroup *> *v = codexGroups.GetValueAddress();
    for (unsigned int i = 0; i < v->size(); ++i)
    {
        if ((*v)[i] != 0)
        {
            CodexEntry *r =
                (*v)[i]->FindEntry(&message.name);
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

// FUNCTION: 0x006EEB10 ECBase::ECDynArray<ECBase::ECString>::Vector_RemoveValue

// FUNCTION: 0x006EEB80 SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EEBF0 [thunk]:SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EEC00 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<JournalEntry *> >::GetMemberName
// FUNCTION: 0x006EEC80 SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EECA0 SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EECD0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry *> >::GetValue
template SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<
    ECBase::ECDynArray<JournalEntry *> >::GetValue();
template bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry *> >::IsValid();

// FUNCTION: 0x006EED10 SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EED80 [thunk]:SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EED90 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotGroup *> >::GetMemberName
// FUNCTION: 0x006EEE10 SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EEE30 SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EEE60 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup *> >::GetValue
template SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup *> >::GetValue();
template bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup *> >::IsValid();

// FUNCTION: 0x006EEEA0 SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EEF10 [thunk]:SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EEF20 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexGroup *> >::GetMemberName
// FUNCTION: 0x006EEFA0 SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EEFC0 SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EEFF0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup *> >::GetValue
template SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<
    ECBase::ECDynArray<CodexGroup *> >::GetValue();
template bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup *> >::IsValid();

// FUNCTION: 0x006EF030 ECBase::ECDynArray<ConversationRecord *>::GetLast
// FUNCTION: 0x006EF090 SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EF110 [thunk]:SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EF120 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationRecord *> >::GetMemberName
// FUNCTION: 0x006EF1A0 SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EF1C0 SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EF1F0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord *> >::GetValue
template SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<
    ECBase::ECDynArray<ConversationRecord *> >::GetValue();
template bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord *> >::IsValid();

// FUNCTION: 0x006EF5E0
unsigned char Journal::RemovePlot(const ECBase::ECString &plotResRef)
{
    ECBase::ECDynArray<JournalEntry *> *lists[3];
    lists[0] = plotList.GetValueAddress();
    lists[1] = completedPlots.GetValueAddress();
    lists[2] = &orphans;
    unsigned char removed = 0;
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

// FUNCTION: 0x006EF6F0 SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EF760 [thunk]:SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EF770 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ChanterEntry *> >::GetMemberName
// FUNCTION: 0x006EF7F0 SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EF810 SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EF840 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ChanterEntry *> >::GetValue
template SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<
    ECBase::ECDynArray<ChanterEntry *> >::GetValue();
template bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ChanterEntry *> >::IsValid();

// FUNCTION: 0x006EF880 SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EF8F0 [thunk]:SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EF900 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexEntry *> >::GetMemberName
// FUNCTION: 0x006EF980 SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EF9A0 SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EF9D0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexEntry *> >::GetValue
template SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<
    ECBase::ECDynArray<CodexEntry *> >::GetValue();
template bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexEntry *> >::IsValid();

// FUNCTION: 0x006EFA10 SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EFA80 [thunk]:SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EFA90 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationLine *> >::GetMemberName
// FUNCTION: 0x006EFB10 SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EFB30 SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EFB60 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationLine *> >::GetValue
template SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<
    ECBase::ECDynArray<ConversationLine *> >::GetValue();
template bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationLine *> >::IsValid();

// FUNCTION: 0x006EFBA0 SmartData::Attribute<ECBase::ECDynArray<CCObject *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EFC10 [thunk]:SmartData::Attribute<ECBase::ECDynArray<CCObject *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EFC20 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCObject *> >::GetMemberName
// FUNCTION: 0x006EFCA0 SmartData::Attribute<ECBase::ECDynArray<CCObject *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EFCC0 SmartData::Attribute<ECBase::ECDynArray<CCObject *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EFCF0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> >::GetValue
template SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> >::GetValue();
template bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> >::IsValid();

// FUNCTION: 0x006EFD30 SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EFDA0 [thunk]:SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006EFDB0 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotTip *> >::GetMemberName
// FUNCTION: 0x006EFE30 SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EFE50 SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EFE80 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip *> >::GetValue
template SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip *> >::GetValue();
template bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip *> >::IsValid();

// FUNCTION: 0x006EFEC0 SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006EFEE0 SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006EFF00 SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006EFF20 SmartData::Attribute<ECBase::ECDynArray<CCObject *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006EFF40 SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006F0680 Map<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>::TryFind

// FUNCTION: 0x006F0740 ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::~ECDynArray
// FUNCTION: 0x006F0750 SmartData::InternalStorage<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::~InternalStorage
// FUNCTION: 0x006F0BD0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006F0C40 SmartData::operator==<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>
// FUNCTION: 0x006F0C60 [thunk]:SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'
// FUNCTION: 0x006F0C70 SmartData::IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::GetMemberName
// FUNCTION: 0x006F0D30 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006F0D50 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006F0D80 SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::IsValid
// FUNCTION: 0x006F0DC0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::FindMember
// FUNCTION: 0x006F0E10 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::HasMember
// FUNCTION: 0x006F0E50 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberCount
// FUNCTION: 0x006F0E70 SmartData::ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >::GetValue
// FUNCTION: 0x006F0F30 std::operator==<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>,std::allocator<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >
// FUNCTION: 0x006F0FE0 ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator==
// FUNCTION: 0x006F1000 ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator!=
// FUNCTION: 0x006F1020 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006F11F0 ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray
// FUNCTION: 0x006F1250 ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator=

// FUNCTION: 0x006F12C0 std::vector<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::resize

// FUNCTION: 0x006F13B0
PlotGroup *Journal::FindGroup(const ECBase::ECString &name)
{
    ECBase::ECDynArray<PlotGroup *> groups(*plotGroups.GetValueAddress());
    for (unsigned int i = 0; i < groups.size(); ++i)
    {
        bool eq = groups[i]->resRef.GetValueAddress()->EqualsNoCase(name);
        if (eq)
        {
            return groups[i];
        }
    }
    return 0;
}

// FUNCTION: 0x006F15E0 SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F1660
template <> ECBase::ECDynArray<SmartData::Attribute<TlkString> >::ECDynArray(unsigned int count)
{
    if (count > 0)
        resize(count);
}

// FUNCTION: 0x006F16C0 ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::Resize
// FUNCTION: 0x006F16D0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F1750 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set
// FUNCTION: 0x006F1790 SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F1810 SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F1890 SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F1910 SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F1990 SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F1A10 SmartData::Attribute<ECBase::ECDynArray<CCObject *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F1A90 SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F1B10 SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F1B90 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x006F1CF0
void Journal::AddEntry(const ECBase::ECString &resRef, const LocString &name, const LocString &description,
                       const ECBase::ECString &parentPlot, const ECBase::ECString &areaTag,
                       const ECBase::ECString &offerId)
{
    JournalEntry *const entry = new JournalEntry();
    entry->resRef.Set(resRef);
    entry->title.Set(name);
    entry->description.Set(description);
    entry->parentPlot.Set(parentPlot);
    entry->areaTag.Set(areaTag);
    entry->offerId.Set(offerId);
    orphans.push_back(entry);
}

static inline PlotGroup *AppendPlotGroup(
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
        PlotGroup *created = new PlotGroup(groupName, groupData);
        return AppendPlotGroup(plotGroups, created ? created : found);
    }
    found->name.Set(groupData);
    return found;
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
                if (obj != 0 && obj->areaId == areaId && obj->IsActive())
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
            typedef PlotDestinations::Iterator Iterator;
            Iterator cursor((Iterator::UninitTag()));
            const PlotDestinations::Tree &tree = plotDestinationMap.entries;
            if (!tree.empty())
            {
                cursor.it = plotDestinationMap.entries.begin();
                cursor.valid = true;
            }
            else
            {
                cursor.valid = false;
            }
            while (cursor.valid)
            {
                PlotDestinations::Tree::iterator it = cursor.it;
                const ECBase::ECString &tag = cursor.valid ? it->first : plotDestinationMap.key;
                ECBase::ECDynArray<ECBase::ECString> &guids = cursor.valid ? it->second : plotDestinationMap.defaultValue;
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
                    unsigned id = g_clientExoApp->GetModule()->ForScript_GetObjectByTag(&tag, index);
                    if (id == ~0u)
                        break;
                    CCObject *object = g_clientExoApp->GetObjectById(id);
                    if (object)
                    {
                        object->SetPlotDestination(true);
                        if (object->IsActive() && object->areaId == area)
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
        chanterBoard.Get()->chanterEntries.GetValueAddress()->DestroyAll(0);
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
    ECBase::ECDynArray<ConversationRecord *> *arr = conversations.GetValueAddress();
    if (arr->InlineSize() != 0)
    {
        ConversationLine *cl = new ConversationLine(speaker_name_strref, line_strref);
        (*arr)[0]->attr.GetValueAddress()->push_back(cl);
    }
}

static inline void AppendConversationLine(ECBase::ECDynArray<ConversationRecord *> *arr, ConversationLine *line)
{
    ECBase::ECDynArray<ConversationLine *> *vec = (*arr)[0]->attr.GetValueAddress();
    vec->push_back(line);
}

// FUNCTION: 0x006F26B0
void Journal::AddPlayerConversationLine(unsigned int line_strref)
{
    ECBase::ECDynArray<ConversationRecord *> *arr = conversations.GetValueAddress();
    if (arr->InlineSize() != 0)
    {
        LocString local;
        CCCreature *creature = g_clientExoApp->GetControlledCreature();
        if (creature != 0)
        {
            local = *creature->nameAttribute.GetValueAddress();
        }
        AppendConversationLine(arr, new ConversationLine(line_strref));
    }
}

// FUNCTION: 0x006F2810
CodexEntry::CodexEntry(const ECBase::ECString &rr, const LocString &nm)
    : resRef(rr), name(nm), index(0), locked(true), updated(false),
      descriptions(ECBase::ECDynArray<SmartData::Attribute<TlkString> >(0))
{
    AddNamedMember(L"ResRef", &resRef);
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Locked", &locked);
    AddNamedMember(L"Updated", &updated);
    AddNamedMember(L"Index", &index);
    AddNamedMember(L"Descriptions", &descriptions);
}

// FUNCTION: 0x006F2B50 [thunk]:CodexEntry::`vector deleting destructor'
// FUNCTION: 0x006F2B60 [thunk]:CodexEntry::`vector deleting destructor'
// FUNCTION: 0x006F2B70 [thunk]:CodexEntry::`vector deleting destructor'

// FUNCTION: 0x006F2B80 CodexEntry::~CodexEntry
// FUNCTION: 0x006F2C30 CodexEntry::`scalar deleting destructor'

// FUNCTION: 0x006F2C50
void CodexEntry::SetDescription(unsigned int index, const LocString &text, bool markUpdated)
{
    ECBase::ECDynArray<SmartData::Attribute<TlkString> > *array = descriptions.GetValueAddress();
    if (array->InlineSize() <= index)
    {
        array->Resize(index + 1);
    }
    text.CopyTo((*array)[index].GetValueAddress());
    *locked.GetValueAddress() = false;
    if (markUpdated)
    {
        *updated.GetValueAddress() = true;
    }
}

// FUNCTION: 0x006F2D20
CodexGroup::CodexGroup(const LocString &nameValue, int id)
    : name(nameValue), updated(false), codexList(ECBase::ECDynArray<CodexEntry *>(0)), codexGroup(id)
{
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Updated", &updated);
    AddNamedMember(L"CodexList", &codexList);
    AddNamedMember(L"CodexGroup", &codexGroup);
}

// FUNCTION: 0x006F2F80 [thunk]:CodexGroup::`vector deleting destructor'
// FUNCTION: 0x006F2F90 [thunk]:CodexGroup::`vector deleting destructor'
// FUNCTION: 0x006F2FA0 [thunk]:CodexGroup::`vector deleting destructor'

// FUNCTION: 0x006F2FB0
CodexGroup::~CodexGroup()
{
    codexList.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x006F3070
ChanterBoard::ChanterBoard()
    : chanterEntries(ECBase::ECDynArray<ChanterEntry *>(0)), header(LocString()), texture(ECBase::ECString())
{
    AddNamedMember(L"ChanterEntries", &chanterEntries);
    AddNamedMember(L"Header", &header);
    AddNamedMember(L"Texture", &texture);
}

// FUNCTION: 0x006F32A0 [thunk]:ChanterBoard::`vector deleting destructor'
// FUNCTION: 0x006F32B0 [thunk]:ChanterBoard::`vector deleting destructor'
// FUNCTION: 0x006F32C0 [thunk]:ChanterBoard::`vector deleting destructor'
// FUNCTION: 0x006F32D0 ChanterBoard::~ChanterBoard
// FUNCTION: 0x006F3350 ChanterBoard::`scalar deleting destructor'

// FUNCTION: 0x006F3370
void ChanterBoard::AddEntry(ECBase::ECString *plotRef, int visibleFlag, int acceptedFlag, bool accepted)
{
    ECBase::ECString guid;
    PlotManager *pm = g_clientExoApp->GetParty()->plotManager;
    if (pm != 0)
    {
        if (pm->GetPlotGuidByResRef(plotRef, &guid))
        {
            if (pm->GetPlotFlag(&guid, visibleFlag, 0, -1))
            {
                ChanterEntry *entry = new ChanterEntry();
                entry->name.Set(pm->GetPlotName(&guid));
                entry->journalText.Set(pm->GetFlagJournalText(&guid, visibleFlag));
                entry->plotRef.Set(*plotRef);
                entry->accepted.Set(accepted);
                entry->acceptFlag = acceptedFlag;
                ECBase::ECDynArray<ChanterEntry *> *entries = chanterEntries.GetValueAddress();
                entries->push_back(entry);
                chanterEntries.NotifyObservers();
            }
        }
    }
}

// FUNCTION: 0x006F3530
ConversationRecord::ConversationRecord() : attr(ECBase::ECDynArray<ConversationLine *>(0))
{
    AddNamedMember(L"ConversationLines", &attr);
}

// FUNCTION: 0x006F3620 [thunk]:ConversationRecord::`vector deleting destructor'
// FUNCTION: 0x006F3630 [thunk]:ConversationRecord::`vector deleting destructor'
// FUNCTION: 0x006F3640 [thunk]:ConversationRecord::`vector deleting destructor'

// FUNCTION: 0x006F3650
ConversationRecord::~ConversationRecord()
{
    attr.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x006F39D0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x006F3BC0
bool Journal::HandleMessage(const ClearChanterBoardMessage &message)
{
    (void)message;
    ClearChanterBoard();
    return true;
}

// FUNCTION: 0x006F3BD0
unsigned int Journal::DefineSaveStruct(Gff4::RootedFile *file)
{
    Gff4::Template d0(0x54534551);
    AddField(d0, Gff4::FieldId::SavegameJournalResRef, 0xe);
    AddField(d0, Gff4::FieldId::SavegameJournalTitle, 0x11);
    AddField(d0, Gff4::FieldId::SavegameJournalText, 0x11);
    AddField(d0, Gff4::FieldId::SavegameJournalParentPlot, 0xe);
    AddField(d0, Gff4::FieldId::SavegameJournalAreaTag, 0xe);
    AddField(d0, Gff4::FieldId::SavegameJournalQuestCompleted, 0);
    AddField(d0, Gff4::FieldId::SavegameJournalQuestGroup, 0xe);
    AddField(d0, Gff4::FieldId::SavegameJournalQuestUpdated, 0);
    AddField(d0, Gff4::FieldId::SavegameJournalOfferID, 0xe);
    unsigned int id0 = file->AddTemplate(&d0);

    Gff4::Template d1(0x54534450);
    AddField(d1, Gff4::FieldId::SavegameJournalPlotDestinationTag, 0xe);
    AddField(d1, Gff4::FieldId::SavegameJournalPlotDestinationGuidList, 0x8000000e);
    unsigned int id1 = file->AddTemplate(&d1);

    Gff4::Template d2(0x4e494c43);
    AddField(d2, Gff4::FieldId::SavegameJournalConversationLineSpeaker, 4);
    AddField(d2, Gff4::FieldId::SavegameJournalConversationLineText, 4);
    AddField(d2, Gff4::FieldId::SavegameJournalConversationLineReply, 0);
    unsigned int id2 = file->AddTemplate(&d2);

    Gff4::Template d3(0x564e4f43);
    AddField(d3, Gff4::FieldId::SavegameJournalConversationLineList, id2 | 0xc0000000);
    unsigned int id3 = file->AddTemplate(&d3);

    Gff4::Template d4(0x554f5247);
    AddField(d4, Gff4::FieldId::SavegameJournalGroupResRef, 0xe);
    AddField(d4, Gff4::FieldId::SavegameJournalGroupOpenInCurrent, 0);
    AddField(d4, Gff4::FieldId::SavegameJournalGroupOpenInCompleted, 0);
    AddField(d4, Gff4::FieldId::SavegameJournalGroupPriority, 2);
    unsigned int id4 = file->AddTemplate(&d4);

    Gff4::Template d5(0x4c4e524a);
    AddField(d5, Gff4::FieldId::SavegameJournalActiveList, id0 | 0xc0000000);
    AddField(d5, Gff4::FieldId::SavegameJournalCompleteList, id0 | 0xc0000000);
    AddField(d5, Gff4::FieldId::SavegameJournalOrphanList, id0 | 0xc0000000);
    AddField(d5, Gff4::FieldId::SavegameJournalPlotDestinationList, id1 | 0xc0000000);
    AddField(d5, Gff4::FieldId::SavegameJournalConversationList, id3 | 0xc0000000);
    AddField(d5, Gff4::FieldId::SavegameJournalStoryText, 0x11);
    AddField(d5, Gff4::FieldId::SavegameJournalResRef, 0xe);
    AddField(d5, Gff4::FieldId::SavegameJournalGroupList, id4 | 0xc0000000);
    return file->AddTemplate(&d5);
}

// FUNCTION: 0x006F4080
void Journal::SetActivePlot(const ECBase::ECString &plotResRef)
{
    SmartData::IAttribute *attr = &activePlot;
    JournalEntry **active = activePlot.GetValueAddress();
    *active = 0;
    if (plotResRef.size() != 0)
    {
        ECBase::ECDynArray<JournalEntry *> &plots = *plotList.GetValueAddress();
        for (unsigned int i = 0; i < plots.size(); ++i)
        {
            if (plotResRef == *plots[i]->resRef.GetValueAddress())
            {
                *active = plots[i];
                break;
            }
        }
    }
    RebuildPlotDestinations();
    attr->NotifyObservers();
}

static __forceinline void AppendCodexEntry(
    SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup> &attr,
    CodexEntry *entry)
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

// FUNCTION: 0x006F4150
void Journal::AddCodexEntry(int groupId, const ECBase::ECString &entryName, const LocString &text)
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
void Journal::UpdateCodexEntry(ECBase::ECString *resref, unsigned int flag, const LocString *text, bool updated,
                               bool notify, bool uber)
{
    ECBase::ECString *entryResRef = resref;
    const LocString *description = text;
    ECBase::ECDynArray<CodexGroup *> *list = codexGroups.GetValueAddress();
    for (unsigned int i = 0; i < list->size(); i++)
    {
        if ((*list)[i] != 0)
        {
            CodexEntry *entry = (*list)[i]->FindEntry(entryResRef);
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
                                                                                             sub, 0);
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
                            party->notifications.AddCodexAlert(entryResRef, 0);
                        }

                        AIMaster *ai;
                        if (g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0 &&
                            (ai = g_clientExoApp->aiMaster) != 0)
                        {
                            CCModule *mod = g_clientExoApp->GetModule();
                            unsigned int moduleId = mod->CGameObject_data.Get();
                            CScriptEvent *ev = new CScriptEvent();
                            ev->type = 0x64;
                            ev->creator = moduleId;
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
                            ev->SetInteger(1, name->stringId);
                            ev->SetInteger(2, description->stringId);
                            ai->AddEventDeltaTime(0, 0, moduleId, moduleId, 10, ev);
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
                LocString *p = chanterBoard.Get()->header.GetValueAddress();
                p->stringId = value;
            }
            else
            {
                chanterBoard.Get()->header.GetValueAddress()->AssignText(L"?" + description);
            }
            chanterBoard.Get()->texture.GetValueAddress()->operator=(boardName);
            chanterBoard.Get()->chanterEntries.GetValueAddress()->DestroyAll(0);
            if (EclipseGame::Get() != 0)
            {
                OnlineFeatures *f = EclipseGame::Get()->GetOnlineFeatures();
                if (f->offerMgr != 0)
                {
                    EclipseGame::Get()->GetOnlineFeatures()->offerMgr->GetU30();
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
                    ++i;
                } while (i < rowCount);
            }
        }
    }
}

static inline ECBase::ECDynArray<ConversationRecord *> *InsertConversationRecord(Journal *self,
                                                                                        ConversationRecord *r)
{
    ECBase::ECDynArray<ConversationRecord *> *a = self->conversations.GetValueAddressForChange();
    a->InsertAt(r, 0);
    return a;
}

// FUNCTION: 0x006F4A40
void Journal::BeginConversationRecord()
{
    ECBase::ECDynArray<ConversationRecord *> *arr = InsertConversationRecord(this, new ConversationRecord);
    ECBase::ECDynArray<ConversationRecord *> *cur = conversations.GetValueAddress();
    while (cur->InlineSize() > static_cast<unsigned int>(maxConversationRecords))
    {
        ConversationRecord *p = *arr->GetLast();
        if (arr->RawFirst() != 0)
        {
            ConversationRecord **&last = arr->RawLastRef();
            unsigned int n = last - arr->RawFirst();
            if (n > 0)
            {
                --last;
            }
        }
        delete p;
    }
}

// FUNCTION: 0x006F4B20 CodexGroup::`scalar deleting destructor'
// FUNCTION: 0x006F4B40 ConversationRecord::`scalar deleting destructor'
// FUNCTION: 0x006F4CD0 MessageFactoryRegistry::RegisterText<SetActiveQuestMessage>

// FUNCTION: 0x006F4D90
void Convert::StringToUint16(const ECBase::ECString &text, unsigned short *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// FUNCTION: 0x006F4E40
void Convert::Uint16ToString(unsigned short *value, ECBase::ECString *outString)
{
    std::wstringstream ss;
    ss << *value;
    outString->Assign(ss.str().c_str());
}

// FUNCTION: 0x006F4FB0
bool Journal::HandleMessage(const SetActiveQuestMessage &message)
{
    ECBase::ECString local(message.name);
    SetActivePlot(local);
    return true;
}

// FUNCTION: 0x006F5040
void Journal::UpdateEntry(const ECBase::ECString &resRef, const LocString &name, const LocString &description,
                          const ECBase::ECString &parentPlot, const ECBase::ECString &areaTag,
                          const ECBase::ECString &offerId, const ECBase::ECString &areaName, const bool &completed,
                          const bool &updated)
{
    if (FindEntryIndexByName(name, completedPlots) != -1)
        return;

    int index = FindEntryIndexByName(name, plotList);
    if (index != -1)
    {
        JournalEntry *entry = (*plotList.GetValueAddress())[index];
        entry->description.Set(description);
        entry->updated.Set(true);
    }
    else
    {
        JournalEntry *entry = new JournalEntry();
        entry->resRef.Set(resRef);
        entry->title.Set(name);
        entry->description.Set(description);
        entry->areaTag.Set(areaTag);
        entry->name.Set(areaName);
        entry->completed.Set(completed);
        entry->updated.Set(updated);
        entry->offerId.Set(offerId);
        if (!parentPlot.empty())
        {
            if (IsInPlotGroups(&parentPlot))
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
            SetActivePlot(resRef);

        for (unsigned int i = 0; i < orphans.InlineSize(); ++i)
        {
            JournalEntry *orphan = orphans[i];
            JournalEntry *removal = orphan;
            ECBase::ECString *parent = orphan->parentPlot.GetValueAddress();
            if (parent->EqualsNoCase(resRef))
            {
                UpdateEntry(*orphan->resRef.GetValueAddress(), *orphan->title.GetValueAddress(),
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
    *entry->completed.GetValueAddress() = true;
    entry->completed.NotifyObservers();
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
        completedPlots.GetValueAddressForChange()->push_back(entries[i]);
        completedPlots.NotifyObservers();
    }
    if (*activePlot.GetValueAddress() == entry)
    {
        SetActivePlot(L"");
    }
    AIMaster *ai;
    if (fireEvent && g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0 && (ai = g_clientExoApp->aiMaster) != 0)
    {
        CCModule *module = g_clientExoApp->GetModule();
        unsigned int id = module->CGameObject_data.Get();
        CScriptEvent *event = new CScriptEvent;
        event->type = 0x62;
        event->creator = id;
        event->SetString(0, entry->title.GetValueAddress()->GetText());
        ai->AddEventDeltaTime(0, 0, id, id, 10, event);
    }
}

struct CodexEntryNameLess
{
    char unused;
    CodexEntryNameLess() : unused(0)
    {
    }
    bool operator()(CodexEntry *const &a, CodexEntry *const &b) const;
};

inline bool CodexEntryNameLess::operator()(CodexEntry *const &a, CodexEntry *const &b) const
{
    const ECBase::ECString &y = *b->resRef.GetValueAddress();
    const ECBase::ECString &x = *a->resRef.GetValueAddress();
    return x < y;
}

// FUNCTION: 0x006F5750
void Journal::SortCodexEntries()
{
    int index = 1;
    ECBase::ECDynArray<CodexGroup *> *groups = codexGroups.GetValueAddress();
    for (unsigned int g = 0; g < groups->size(); ++g)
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
            std::_Sort(first, last, (last - first), pred);
            for (unsigned int i = 0; i < ents->size(); ++i)
            {
                CodexEntry **ep = &(*ents)[i];
                (*ep)->index.Set(index);
                index = index + 1;
            }
        }
    }
}

// FUNCTION: 0x006F58E0
void Journal::RemovePlotDestination(ECBase::ECString *tag, ECBase::ECString *plotGuid)
{
    PlotDestinations::Iterator r = plotDestinationMap.TryFind(*tag);
    if (r.valid)
    {
        ECBase::ECDynArray<ECBase::ECString> *list = &r.it->second;
        list->Vector_RemoveValue(*plotGuid);
        if (list->InlineSize() == 0)
        {
            plotDestinationMap.entries.erase(r.it);
            int count = 0;
            unsigned int id = g_clientExoApp->GetModule()->ForScript_GetObjectByTag(tag, count);
            while (id != 0xffffffff)
            {
                CCObject *obj = g_clientExoApp->GetObjectById(id);
                if (obj != 0)
                {
                    obj->SetPlotDestination(false);
                }
                ++count;
                id = g_clientExoApp->GetModule()->ForScript_GetObjectByTag(tag, count);
            }
        }
    }
    RebuildPlotDestinations();
}

// FUNCTION: 0x006F5C20 SmartData::Attribute<unsigned short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText
// FUNCTION: 0x006F5C60 SmartData::Attribute<unsigned short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetTextInto

// FUNCTION: 0x006F5C90
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::GetText()
{
    ECBase::ECString text;
    unsigned short value = Get();
    Convert::Uint16ToString(&value, &text);
    return text;
}

// FUNCTION: 0x006F5DA0
void Journal::CompletePlotGroup(const ECBase::ECString &groupName, bool postEvent)
{
    ECBase::ECDynArray<JournalEntry *> ids(*plotList.GetValueAddress());
    unsigned int count = ids.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
    {
        if (*ids[i]->name.GetValueAddress() == groupName)
        {
            CompletePlot(*ids[i]->resRef.GetValueAddress(), postEvent);
        }
    }
}

// FUNCTION: 0x006ED380 MessageRegistry::RegisterHandler<Journal,AcceptChantersQuestMessage,{Journal::HandleMessage,0}>

// FUNCTION: 0x006EE550 MessageRegistry::RegisterHandler<Journal,MarkAllCodexAsReadMessage,{Journal::HandleMessage,0}>

// FUNCTION: 0x006EF230 SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006EF250 SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006EF270 SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006EF290 SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'
// FUNCTION: 0x006EF340 MessageRegistry::RegisterHandler<Journal,MarkCodexAsReadMessage,{Journal::HandleMessage,0}>

// FUNCTION: 0x006F4F30 MessageRegistry::RegisterHandler<Journal,ClearChanterBoardMessage,{Journal::HandleMessage,0}>

// FUNCTION: 0x006F5D20 MessageRegistry::RegisterHandler<Journal,SetActiveQuestMessage,{Journal::HandleMessage,0}>

// FUNCTION: 0x006F6050
void Journal::RegisterMessageHandlers()
{
    MessageRegistry::Get()->RegisterHandler<Journal, SetActiveQuestMessage, &Journal::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<Journal, AcceptChantersQuestMessage, &Journal::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<Journal, ClearChanterBoardMessage, &Journal::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<Journal, MarkCodexAsReadMessage, &Journal::HandleMessage>();
    MessageRegistry::Get()->RegisterHandler<Journal, MarkAllCodexAsReadMessage, &Journal::HandleMessage>();
}

// FUNCTION: 0x006F6090
template <> bool PlotDestinations::Insert(const ECBase::ECString &tag, const ECBase::ECDynArray<ECBase::ECString> &plots)
{
    return entries.insert(Tree::value_type(tag, plots)).second;
}

// FUNCTION: 0x006F6110
void Journal::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        Journal::RegisterMessageHandlers();
    }
}

// FUNCTION: 0x006F6130
void Journal::AddPlotDestination(ECBase::ECString *tag, ECBase::ECString *plotGuid, bool refresh)
{
    if (tag->size() > 0)
    {
        PlotDestinations::Iterator found = plotDestinationMap.TryFind(*tag);
        if (found.valid)
        {
            const PlotDestinations::Tree::iterator &it = found.it;
            ECBase::ECDynArray<ECBase::ECString> *__restrict guids = &it->second;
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

// FUNCTION: 0x006F6210 Map<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>::Map
template <>
__declspec(noinline) Map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >::Map(
    ECBase::ECDynArray<ECBase::ECString> v0) : defaultValue(0)
{
    defaultValue = v0;
}

// FUNCTION: 0x006F62C0 Map<ECBase::ECString,ECBase::ECDynArray<ECBase::ECString>>::~Map

static inline void RegisterTokenObject(const ECBase::ECString &name, Journal *object)
{
    SmartData::TokenManager *t = SmartData::TokenManager::Get();
    unsigned int key = Crc32Wide(name.c_str(), name.size());
    t->SetObject(key, object);
    t->tokens.SetMemberName(&name, key);
}

// FUNCTION: 0x006F6350
Journal::Journal()
    : plotList(ECBase::ECDynArray<JournalEntry *>(0)), completedPlots(ECBase::ECDynArray<JournalEntry *>(0)),
      orphans(0), plotGroups(ECBase::ECDynArray<PlotGroup *>(0)), codexGroups(ECBase::ECDynArray<CodexGroup *>(0)),
      activePlot(0), chanterBoard(0), codexUpdated(false), plotGiverIds(0),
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
            bool a = table->GetIntByRowIndex(i, 0xeb84ee4d, &enabled);
            a &= table->GetIntByRowIndex(i, 0xa4227c06, &id);
            if (a && enabled)
            {
                CodexGroup *g = new CodexGroup(LocString(id), i);
                groups->push_back(g);
            }
        }
        codexGroups.NotifyObservers();
    }
}

// FUNCTION: 0x006F6B00 [thunk]:Journal::`vector deleting destructor'
// FUNCTION: 0x006F6B10 [thunk]:Journal::`vector deleting destructor'
// FUNCTION: 0x006F6B20 [thunk]:Journal::`vector deleting destructor'

// FUNCTION: 0x006F6B30
inline Messages::ClassInfo *Journal::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x006F6B40 SmartData::Attribute<JournalEntry *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F6B70 SmartData::Attribute<ChanterBoard *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F6BA0 SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F6C20 SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F6CA0 SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F6D20 SmartData::Attribute<ECBase::ECDynArray<CCObject *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F6DA0 SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F6E20 SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x006F7070
Journal::~Journal()
{
    codexGroups.GetValueAddress()->DestroyAll(0);
    plotDestinations.GetValueAddress()->DestroyAll(0);
    completedPlots.GetValueAddress()->DestroyAll(0);
    plotList.GetValueAddress()->DestroyAll(0);
    plotGroups.GetValueAddress()->DestroyAll(0);
    plotGivers.GetValueAddress()->Clear(false);
    ClearToken(L"Journal");
    conversations.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x006F7290
void Journal::ReadFromSave(Gff4::BlockRef *save)
{
    if (save->block == 0)
    {
        return;
    }

    if (save->HasField(Gff4::FieldId::SavegameJournalGroupList))
    {
        Gff4::BlockRef groupList;
        save->GetStructListField(&groupList, Gff4::FieldId::SavegameJournalGroupList);
        if (groupList.block != 0)
        {
            unsigned int count = groupList.GetListCount();
            g_plotGroupLastId = 0xFFFF;
            Gff4::BlockRef elem;
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef tmp;
                const Gff4::BlockRef *__restrict source = groupList.GetStructListElement(&tmp, i);
                elem = *source;
                if (elem.block != 0)
                {
                    ECBase::ECString name =
                        elem.GetStringById(Gff4::FieldId::SavegameJournalGroupResRef, ZeroDefault<ECBase::ECString>());
                    PlotGroup *group = AddPlotGroup(name, LocString());
                    if (group != 0)
                    {
                        unsigned short priorityDefault = 0;
                        group->priority.Set(
                            elem.GetUInt16(Gff4::FieldId::SavegameJournalGroupPriority, priorityDefault));
                        unsigned char currentExpandedDefault = 0;
                        group->expandedInCurrentQuests.Set(
                            elem.GetUInt8(Gff4::FieldId::SavegameJournalGroupOpenInCurrent, currentExpandedDefault) !=
                            0);
                        unsigned char completedExpandedDefault = 0;
                        group->expandedInCompletedQuests.Set(
                            elem.GetUInt8(Gff4::FieldId::SavegameJournalGroupOpenInCompleted,
                                          completedExpandedDefault) != 0);
                        if (g_plotGroupLastId == 0xFFFF ||
                            (group->priority.Get() != 0xFFFF && group->priority.Get() > g_plotGroupLastId))
                        {
                            g_plotGroupLastId = group->priority.Get();
                        }
                    }
                }
            }
        }
    }

    Gff4::BlockRef activeList;
    save->GetStructListField(&activeList, Gff4::FieldId::SavegameJournalActiveList);
    if (activeList.block != 0)
    {
        Gff4::BlockRef elem;
        elem.block = 0;
        elem.blockOffset = 0;
        elem.offset = 0;
        unsigned int count = activeList.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef tmp;
            elem = *activeList.GetStructListElement(&tmp, i);
            if (elem.block != 0)
            {
                ECBase::ECString resRef =
                    elem.GetStringById(Gff4::FieldId::SavegameJournalResRef, ZeroDefault<ECBase::ECString>());
                LocString name = elem.GetTlkString(Gff4::FieldId::SavegameJournalTitle, ZeroDefault<LocString>());
                LocString description = elem.GetTlkString(Gff4::FieldId::SavegameJournalText, ZeroDefault<LocString>());
                ECBase::ECString parentPlot =
                    elem.GetStringById(Gff4::FieldId::SavegameJournalParentPlot, ZeroDefault<ECBase::ECString>());
                ECBase::ECString areaTag =
                    elem.GetStringById(Gff4::FieldId::SavegameJournalAreaTag, ZeroDefault<ECBase::ECString>());
                ECBase::ECString offerId("");
                if (!elem.IsFieldUnset(Gff4::FieldId::SavegameJournalOfferID))
                {
                    offerId =
                        elem.GetStringById(Gff4::FieldId::SavegameJournalOfferID, ZeroDefault<ECBase::ECString>());
                }
                bool completed = false;
                if (elem.HasField(Gff4::FieldId::SavegameJournalQuestCompleted))
                {
                    completed = elem.GetUInt8(Gff4::FieldId::SavegameJournalQuestCompleted, completed) != 0;
                }
                ECBase::ECString areaName("");
                if (elem.HasField(Gff4::FieldId::SavegameJournalQuestGroup))
                {
                    areaName = elem.GetStringById(Gff4::FieldId::SavegameJournalQuestGroup, L"");
                }
                bool updated = false;
                if (elem.HasField(Gff4::FieldId::SavegameJournalQuestUpdated))
                {
                    updated = elem.GetUInt8(Gff4::FieldId::SavegameJournalQuestUpdated, updated) != 0;
                }
                UpdateEntry(resRef, name, description, parentPlot, areaTag, offerId, areaName, completed, updated);
            }
        }
    }

    Gff4::BlockRef completedList;
    save->GetStructListField(&completedList, Gff4::FieldId::SavegameJournalCompleteList);
    if (completedList.block != 0)
    {
        Gff4::BlockRef elem;
        elem.block = 0;
        elem.blockOffset = 0;
        elem.offset = 0;
        unsigned int count = completedList.GetListCount();
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef tmp;
            elem = *completedList.GetStructListElement(&tmp, i);
            if (elem.block != 0)
            {
                ECBase::ECString resRef =
                    elem.GetStringById(Gff4::FieldId::SavegameJournalResRef, ZeroDefault<ECBase::ECString>());
                LocString name = elem.GetTlkString(Gff4::FieldId::SavegameJournalTitle, ZeroDefault<LocString>());
                LocString description = elem.GetTlkString(Gff4::FieldId::SavegameJournalText, ZeroDefault<LocString>());
                ECBase::ECString parentPlot =
                    elem.GetStringById(Gff4::FieldId::SavegameJournalParentPlot, ZeroDefault<ECBase::ECString>());
                ECBase::ECString areaTag =
                    elem.GetStringById(Gff4::FieldId::SavegameJournalAreaTag, ZeroDefault<ECBase::ECString>());
                ECBase::ECString offerId("");
                if (!elem.IsFieldUnset(Gff4::FieldId::SavegameJournalOfferID))
                {
                    offerId =
                        elem.GetStringById(Gff4::FieldId::SavegameJournalOfferID, ZeroDefault<ECBase::ECString>());
                }
                bool completed = false;
                if (elem.HasField(Gff4::FieldId::SavegameJournalQuestCompleted))
                {
                    completed = elem.GetUInt8(Gff4::FieldId::SavegameJournalQuestCompleted, completed) != 0;
                }
                ECBase::ECString areaName("");
                if (elem.HasField(Gff4::FieldId::SavegameJournalQuestGroup))
                {
                    areaName = elem.GetStringById(Gff4::FieldId::SavegameJournalQuestGroup, L"");
                }
                bool updated = true;
                UpdateEntry(resRef, name, description, parentPlot, areaTag, offerId, areaName, completed, updated);
                CompletePlot(resRef, false);
            }
        }
    }

    if (save->HasField(Gff4::FieldId::SavegameJournalOrphanList))
    {
        Gff4::BlockRef orphanList;
        save->GetStructListField(&orphanList, Gff4::FieldId::SavegameJournalOrphanList);
        if (orphanList.block != 0)
        {
            Gff4::BlockRef elem;
            elem.block = 0;
            elem.blockOffset = 0;
            elem.offset = 0;
            unsigned int count = orphanList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef tmp;
                elem = *orphanList.GetStructListElement(&tmp, i);
                if (elem.block != 0)
                {
                    ECBase::ECString resRef =
                        elem.GetStringById(Gff4::FieldId::SavegameJournalResRef, ZeroDefault<ECBase::ECString>());
                    LocString name = elem.GetTlkString(Gff4::FieldId::SavegameJournalTitle, ZeroDefault<LocString>());
                    LocString description =
                        elem.GetTlkString(Gff4::FieldId::SavegameJournalText, ZeroDefault<LocString>());
                    ECBase::ECString parentPlot =
                        elem.GetStringById(Gff4::FieldId::SavegameJournalParentPlot, ZeroDefault<ECBase::ECString>());
                    ECBase::ECString areaTag =
                        elem.GetStringById(Gff4::FieldId::SavegameJournalAreaTag, ZeroDefault<ECBase::ECString>());
                    ECBase::ECString offerId("");
                    if (!elem.IsFieldUnset(Gff4::FieldId::SavegameJournalOfferID))
                    {
                        offerId =
                            elem.GetStringById(Gff4::FieldId::SavegameJournalOfferID, ZeroDefault<ECBase::ECString>());
                    }
                    AddEntry(resRef, name, description, parentPlot, areaTag, offerId);
                }
            }
        }
    }

    Gff4::BlockRef destList;
    save->GetStructListField(&destList, Gff4::FieldId::SavegameJournalPlotDestinationList);
    if (destList.block != 0)
    {
        unsigned int count = destList.GetListCount();
        Gff4::BlockRef elem;
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef tmp;
            const Gff4::BlockRef *__restrict source = destList.GetStructListElement(&tmp, i);
            elem = *source;
            if (elem.block != 0)
            {
                ECBase::ECString tag = elem.GetStringById(Gff4::FieldId::SavegameJournalPlotDestinationTag,
                                                          ZeroDefault<ECBase::ECString>());
                Gff4::BlockRef guids;
                elem.GetStructFieldRef(&guids, Gff4::FieldId::SavegameJournalPlotDestinationGuidList);
                unsigned int guidCount = guids.GetListCount();
                for (unsigned int j = 0; j < guidCount; ++j)
                {
                    ECBase::ECString guid = guids.GetListElementString(j);
                    AddPlotDestination(&tag, &guid, false);
                }
            }
        }
    }

    if (save->HasField(Gff4::FieldId::SavegameJournalConversationList))
    {
        Gff4::BlockRef convList;
        save->GetStructListField(&convList, Gff4::FieldId::SavegameJournalConversationList);
        if (convList.block != 0)
        {
            Gff4::BlockRef elem;
            elem.block = 0;
            elem.blockOffset = 0;
            elem.offset = 0;
            unsigned int count = convList.GetListCount();
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef tmp;
                elem = *convList.GetStructListElement(&tmp, count - i - 1);
                if (elem.block != 0)
                {
                    Gff4::BlockRef lines;
                    elem.GetStructListField(&lines, Gff4::FieldId::SavegameJournalConversationLineList);
                    if (lines.block != 0)
                    {
                        unsigned int lineCount = lines.GetListCount();
                        if (lineCount > 0)
                        {
                            BeginConversationRecord();
                            Gff4::BlockRef lineElem;
                            for (unsigned int j = 0; j < lineCount; ++j)
                            {
                                Gff4::BlockRef tmp2;
                                const Gff4::BlockRef *__restrict source = lines.GetStructListElement(&tmp2, j);
                                lineElem = *source;
                                if (lineElem.block != 0)
                                {
                                    unsigned int lineStrRefDefault = 0;
                                    unsigned int lineStrRef = lineElem.GetRawDword(
                                        Gff4::FieldId::SavegameJournalConversationLineText, lineStrRefDefault);
                                    bool isPlayer =
                                        lineElem.GetUInt8(Gff4::FieldId::SavegameJournalConversationLineReply,
                                                          ZeroDefault<unsigned char>()) != 0;
                                    if (isPlayer)
                                    {
                                        AddPlayerConversationLine(lineStrRef);
                                    }
                                    else
                                    {
                                        unsigned int speakerDefault = 0;
                                        unsigned int speaker = lineElem.GetRawDword(
                                            Gff4::FieldId::SavegameJournalConversationLineSpeaker, speakerDefault);
                                        AddConversationLine(speaker, lineStrRef);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    save->GetTlkString(Gff4::FieldId::SavegameJournalStoryText, LocString()).CopyTo(&storyText);
    ECBase::ECString activePlotName = save->GetStringById(Gff4::FieldId::SavegameJournalResRef, L"");
    SetActivePlot(activePlotName);
    GUI::GUILoading *loading = static_cast<GUI::GUILoading *>(g_clientExoApp->guiSystem->Scene(0xe));
    if (loading != 0)
    {
        storyText.CopyTo(loading->loadingText.GetValueAddress());
        loading->loadingText.NotifyObservers();
    }
}

// From
// src/Game/0x006F82B0_PlotDestinationMap_PlotDestinationMap_constPlotDestinationMap.cpp
// FUNCTION: 0x006F82B0
template <>
__declspec(noinline) Map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >::Map(const PlotDestinations &source)
    : entries(source.entries), key(source.key), defaultValue(source.defaultValue)
{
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

// FUNCTION: 0x006F8510 Journal::`scalar deleting destructor'

// FUNCTION: 0x006F8530
SmartData::SmartObject *Journal::Clone()
{
    return new Journal(*this);
}

// FUNCTION: 0x00AD7300 `SetActiveQuestMessage::GetName'::`2'::`dynamic atexit destructor for 's_name''
