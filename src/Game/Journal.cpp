// The original translation unit of the object 0x006EACE0..0x006F87A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <new>
#include <cstddef>
#include <cstring>
#include <algorithm>
#include <functional>
#include <utility>
#include <string>
#include <vector>
#include <map>
#include <list>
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
#include "Gff4/Field.h"
#include "Gff4/TypeWord.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "SmartData/Attribute.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "TlkString.h"

// Out-of-line specializations already defined in other plain .objs (verified in measure.map).
template <> SmartData::Attribute<ECBase::ECString>::Attribute(const ECBase::ECString &);
template <> SmartData::Attribute<bool>::Attribute(const bool &) throw();
template <> SmartData::Attribute<bool>::Attribute(const Attribute &) throw();
template <> SmartData::Attribute<TlkString>::Attribute(const LocString &);
template <> SmartData::Attribute<unsigned int>::Attribute(const unsigned int &) throw();
template <> SmartData::Attribute<int>::Attribute(const int &) throw();
template <> SmartData::Attribute<unsigned int>::~Attribute();
template <> SmartData::Attribute<bool>::~Attribute();
template <> SmartData::Attribute<int>::~Attribute();
template <> SmartData::Attribute<ECBase::ECString>::~Attribute();
template <> SmartData::Attribute<TlkString>::~Attribute();
template <> ECBase::ECDynArray<ECBase::ECString>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<ECBase::ECString>::ECDynArray(const ECDynArray &);
template <> ECBase::ECDynArray<ECBase::ECString> &ECBase::ECDynArray<ECBase::ECString>::operator=(const ECDynArray &);
template <> void ECBase::ECDynArray<ECBase::ECString>::Vector_RemoveValue(const ECBase::ECString &);
template <>
std::vector<ECBase::ECString>::iterator std::remove<std::vector<ECBase::ECString>::iterator, ECBase::ECString>(
    std::vector<ECBase::ECString>::iterator, std::vector<ECBase::ECString>::iterator, const ECBase::ECString &);
template <>
std::vector<ECBase::ECString>::iterator std::vector<ECBase::ECString>::erase(std::vector<ECBase::ECString>::iterator,
                                                                             std::vector<ECBase::ECString>::iterator);
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(const ECDynArray &);
template <> ECBase::ECDynArray<unsigned int>::~ECDynArray() throw();
template <> int ECBase::ECDynArray<unsigned int>::IndexOf(const unsigned int &);
template <> void ECBase::ECDynArray<unsigned int>::RemoveValue(const unsigned int &);
template <> void std::vector<unsigned int>::push_back(const unsigned int &);

#include "CRules.h"
#include "CCParty.h"
#include "CreatureAbilities.h"
#include "CodexEntry.h"
#include "NoWinClassMacros.h"
#include "SetActiveQuestMessage.h"
#include "Messages/DataStream.h"

Messages::ClassInfo SetActiveQuestMessage::s_classInfo = {-1, 0};

unsigned int SetActiveQuestMessage::GetType::s_guard;

#include "Journal.h"
#include <string.h>
#include "LocString.h"
#include "JournalEntry.h"
#include "PlotGroup.h"
#include "CodexGroup.h"
#include "ChanterBoard.h"
#include "ChanterEntry.h"
#include "PlotTip.h"
#include "ConversationRecord.h"
#include "ConversationLine.h"
#include "PlotDestinationMap.h"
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
typedef stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> JournalMessageFactoryMap;
template <> Messages::MessageFactoryEntry &JournalMessageFactoryMap::operator[](const unsigned int &);
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "AcceptChantersQuestMessage.h"
#include "ClearChanterBoardMessage.h"
#include "MarkAllCodexAsReadMessage.h"
#include "MarkCodexAsReadMessage.h"
#include "Gff4/BlockRef.h"

// Defined out of line in src/Data/Attribute.cpp (0x006EB390, 152 bytes).
template <> SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::Attribute(const Attribute &);

// Defined in src/Game/CCCreatureTextHelpers.cpp (folds with 0x006BFB00).
template <> ECBase::ECString SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::GetText();
template <> ECBase::ECString SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::GetText();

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

template <class T> static __forceinline typename std::vector<T>::size_type CallVectorSize(const std::vector<T> *v)
{
    __pragma(inline_depth(0)) typename std::vector<T>::size_type n = v->size();
    __pragma(inline_depth()) return n;
}

template <>
inline __declspec(noinline) ECBase::ECDynArray<CodexEntry *> *SmartData::Attribute<
    ECBase::ECDynArray<CodexEntry *> >::GetValueAddress()
{
    return &this->value;
}

inline Messages::Private::MessageHandler::MessageHandler()
{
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

static __forceinline MessageRegistry *AsRegistry(Journal *self)
{
    return reinterpret_cast<MessageRegistry *>(self);
}

static __forceinline Journal *AsJournalRegistry()
{
    return reinterpret_cast<Journal *>(MessageRegistry::Get());
}

static __forceinline Journal *AsDestinationMap(PlotDestinationMap &map)
{
    return reinterpret_cast<Journal *>(&map);
}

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

#include "TintBlock.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "Quaternion.h"
#include <xmmintrin.h>

static __forceinline unsigned int GetFieldOffset(const Gff4::Field *field)
{
    return field->offset;
}

static __forceinline unsigned int GetFieldOffset(const volatile Gff4::Field *field)
{
    return field->offset;
}

static __forceinline Gff4::Field *Find(Gff4::BlockRef *ref, Gff4::TemplateView *out, unsigned int id)
{
    Gff4::File *file = ref->block->file;
    return file->GetTemplateViewRef(out, ref->offset)->FindFieldById(id);
}

static __forceinline unsigned int AddOffset(unsigned int a, unsigned int b)
{
    return a + b;
}

static __forceinline Gff4::File *PrepareListLayout(Gff4::Block *block, unsigned int &size, unsigned int &padding,
                                                   unsigned int &alignment)
{
    Gff4::File *file = block->file;
    alignment = padding = size = 0;
    return file;
}

static __forceinline void SetStructListRef(Gff4::BlockRef *result, Gff4::Block *block, unsigned int offset,
                                           unsigned int type)
{
    result->blockOffset = offset;
    result->block = block;
    result->offset = type;
}

static __forceinline Gff4::TypeWord SelectListCountType(Gff4::Block *&selected, Gff4::Block *child)
{
    selected = child;
    return Gff4::TypeWord(4);
}

#include "Messages/Observer.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"

extern unsigned short g_plotGroupLastId;

class PlotMemberName
{
    unsigned int storage[sizeof(ECBase::ECString) / sizeof(unsigned int)];
    PlotMemberName(const PlotMemberName &);
    PlotMemberName &operator=(const PlotMemberName &);

  public:
    __forceinline ECBase::ECString &get()
    {
        return *reinterpret_cast<ECBase::ECString *>(storage);
    }
    __forceinline PlotMemberName(const wchar_t *text)
    {
        get().ECBase::ECString::ECString(text);
    }
    __forceinline ~PlotMemberName()
    {
        get().~ECString();
    }
};

#include "CBWCBlowFish/Block.h"
#include "Data/StructAccessor.h"
#include "ECMemory/Pools.h"
#include "dao_vc8_intrin.h"
#include <stdlib.h>
#include <wchar.h>

// GFF4 primitive field type codes (low 16 bits of a type word).

namespace
{
enum FieldTypeCode
{
    kFieldTypeUint8 = 0,
    kFieldTypeSint8 = 1,
    kFieldTypeUint16 = 2,
    kFieldTypeSint16 = 3,
    kFieldTypeUint32 = 4,
    kFieldTypeSint32 = 5,
    kFieldTypeUint64 = 6,
    kFieldTypeSint64 = 7,
    kFieldTypeFloat32 = 8,
    kFieldTypeFloat64 = 9,
    kFieldTypeVector3f = 10,
    kFieldTypeVector4f = 12,
    kFieldTypeQuaternionf = 13,
    kFieldTypeString = 14,
    kFieldTypeColor4f = 15,
    kFieldTypeMatrix4x4f = 16,
    kFieldTypeTlkString = 17
};

} // namespace

namespace Data
{
float __cdecl ReadFloatAtOffset(void *buffer, unsigned int offset);

} // namespace Data

namespace Gff4
{
ECBase::ECString __cdecl ReadChildString(void *block, unsigned int offset);

void *__cdecl CopyFloatVector4At(void *out, void *data, int offset);

void *__cdecl CopyVector3(void *out, void *block, unsigned int offset);

unsigned int __cdecl ReadUint32(void *block, unsigned int offset);

} // namespace Gff4
template __declspec(noinline) Map<unsigned int, Gff4::Block *>::Map(Gff4::Block *); // 0x004DC000

#include "Animation/KeyTrack.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <math.h>
#include "Graphics/IRenderableNode.h"

extern float g_lookDistanceLimitsSquared[4];

namespace
{
__forceinline float InverseRoot(float value)
{
    float result;
    _mm_store_ss(&result, _mm_rsqrt_ss(_mm_load_ss(&value)));
    return result;
}

} // namespace
#include "ECBase/ECDynArrayOps.h"
#include "SaveGame.h"
#include "Resources.h"

using ECBase::ECDynArray;

using ECBase::ECString;

using SmartData::Attribute;

static __forceinline void RegisterConversationLines(SmartData::SmartObject *object, const ECBase::ECString &name,
                                                    SmartData::IAttribute *member)
{
    unsigned key = Crc32Wide(name.c_str(), name.size());
    object->AddMember(key, member);
    object->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

#include <sstream>
template <> std::basic_stringstream<wchar_t>::basic_stringstream(std::ios_base::openmode);
template <> std::basic_stringstream<wchar_t>::~basic_stringstream();
template <> std::wstring std::basic_stringstream<wchar_t>::str() const;

namespace Convert
{
void StringToUint16(const ECBase::ECString &text, unsigned short *value);

void Uint16ToString(unsigned short *value, ECBase::ECString *outString);

} // namespace Convert
#include "TutorialControl.h"
#include "Store.h"
#include "IGUISystem.h"
#include "GUI/GUILoading.h"

unsigned short g_plotGroupLastId = 65535;

template <> inline __declspec(noinline) unsigned short SmartData::Attribute<unsigned short>::Get() const throw()
{
    return this->value;
}

template <class T> static __forceinline const T &NullDefault(void *const &slot)
{
    return *reinterpret_cast<const T *>(&slot);
}

// FUNCTION: 0x006EACE0
void Gff4::Block::WriteUInt16(unsigned int offset, unsigned short *value)
{
    *(unsigned short *)((unsigned char *)this->data + offset) = *value;
}

// From src/Messaging/0x006EAD00_SetActiveQuestMessage_SetActiveQuestMessage.cpp
// FUNCTION: 0x006EAD00
SetActiveQuestMessage::SetActiveQuestMessage()
{
}

// From src/Messaging/0x006EAD60_SetActiveQuestMessage_GetType.cpp
// FUNCTION: 0x006EAD60
void *SetActiveQuestMessage::GetType()
{
    if ((SetActiveQuestMessage::GetType::s_guard & 1) == 0)
    {
        SetActiveQuestMessage::GetType::s_guard = SetActiveQuestMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x006EADA0_SetActiveQuestMessage_InitType.cpp
// FUNCTION: 0x006EADA0
void SetActiveQuestMessage::InitType()
{
    if ((SetActiveQuestMessage::GetType::s_guard & 1) == 0)
    {
        SetActiveQuestMessage::GetType::s_guard = SetActiveQuestMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x006EAE00_SetActiveQuestMessage_GetName.cpp
// FUNCTION: 0x006EAE00
void *SetActiveQuestMessage::GetName()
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
// FUNCTION: 0x006EB030 SmartData::Attribute<unsigned short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EB090 SmartData::Attribute<unsigned short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetNumber
// FUNCTION: 0x006EB0B0 SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromAttribute
// FUNCTION: 0x006EB100 SmartData::Attribute<JournalEntry *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006EB140 SmartData::Attribute<JournalEntry *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EB1A0 SmartData::Attribute<ChanterBoard *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006EB1D0 SmartData::Attribute<ChanterBoard *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::NotifyObservers
// FUNCTION: 0x006EB1F0 SmartData::Attribute<ChanterBoard *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// From src/Resources/0x006EB250_Gff4_BlockRef_SetUInt16.cpp
// FUNCTION: 0x006EB250
void Gff4::BlockRef::SetUInt16(unsigned int label, unsigned short *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(label));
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
        block->WriteUInt16(GetFieldOffset(field) + blockOffset, value);
    }
}

// From src/Messaging/0x006EB320_SetActiveQuestMessage_Create.cpp
// FUNCTION: 0x006EB320
void *SetActiveQuestMessage::Create()
{
    return new SetActiveQuestMessage();
}

// FUNCTION: 0x006EB390
template <>
inline SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<TlkString>(other.value)
{
}

// From src/Messaging/0x006EB450_SetActiveQuestMessage_Clone.cpp
// FUNCTION: 0x006EB450
void *SetActiveQuestMessage::Clone()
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
void SetActiveQuestMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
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

// From src/Game/0x006EB5C0_PlotGroup_AssignIdIfUnset.cpp
// FUNCTION: 0x006EB5C0
void PlotGroup::AssignIdIfUnset()
{
    if (priority.Get() == 0xffff)
    {
        g_plotGroupLastId = g_plotGroupLastId + 1;
        priority.Set(g_plotGroupLastId);
    }
}

// From src/Conversation/0x006EB600_ConversationLine_ConversationLine.cpp
// FUNCTION: 0x006EB600
ConversationLine::~ConversationLine()
{
}

// FUNCTION: 0x006EB700
unsigned short Gff4::Block::ReadUInt16Checked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 2 <= this->size)
    {
        return ReadUInt16(this, offset);
    }
    return 0;
}

struct BlockChildMap : Map<unsigned int, Gff4::Block *>
{
    __declspec(noinline) void BeginInto(Iterator &first) const;

    __declspec(noinline) Iterator Erase(Iterator &current)
    {
        Iterator next;
        if (current.valid)
        {
            current.valid = false;
            next.it = entries.erase(current.it);
            if (next.it != entries.end())
                next.valid = true;
        }
        return next;
    }
};

template <class I> static __forceinline void AssignBlockMapIterator(I &dst, const I &src)
{
    dst.it = src.it;
    dst.valid = src.valid;
}

// FUNCTION: 0x006EB850
bool Journal::HandleMessage_AcceptChantersQuestMessage(const AcceptChantersQuestMessage &message)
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
            if ((*p)->title.GetValueAddress()->operator==(key))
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
        if (UncheckedBoundsAt(groups, i)->resRef.GetValueAddress()->EqualsNoCase(*resref))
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

// FUNCTION: 0x006EC320 JournalEntry::~JournalEntry
// From src/Game/0x006EC420_PlotGroup_PlotGroup.cpp
// FUNCTION: 0x006EC420
PlotGroup::PlotGroup(void *resRefIn, void *nameIn)
    : resRef(*(const ECBase::ECString *)resRefIn), name(*(const TlkString *)nameIn),
      expandedInCurrentQuests((*(bool *)&resRefIn = true, *(bool *)&resRefIn)),
      expandedInCompletedQuests((*(bool *)&resRefIn = true, *(bool *)&resRefIn)),
      priority((resRefIn = (void *)0xffff, *(unsigned short *)&resRefIn))
{
    {
        PlotMemberName temporary(L"ResRef");
        ECBase::ECString &s = temporary.get();
        unsigned int &key = *(unsigned int *)&resRefIn;
        // Crc32Wide has a legacy void* declaration; it only reads the text.
        key = Crc32Wide(const_cast<wchar_t *>(s.c_str()), s.size());
        static_cast<SmartData::Attribute<
            ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
            SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> *>(this)
            ->AddMember(key, &resRef);
        static_cast<SmartData::Attribute<
            ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
            SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> *>(this)
            ->SetMemberName(&s, key);
    }
    {
        PlotMemberName temporary(L"Name");
        ECBase::ECString &s = temporary.get();
        unsigned int key = Crc32Wide(const_cast<wchar_t *>(s.c_str()), s.size());
        static_cast<SmartData::Attribute<
            ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
            SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> *>(this)
            ->AddMember(key, &name);
        static_cast<SmartData::Attribute<
            ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
            SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> *>(this)
            ->SetMemberName(&s, key);
    }
    {
        PlotMemberName temporary(L"ExpandedInCurrentQuests");
        ECBase::ECString &s = temporary.get();
        unsigned int key = Crc32Wide(const_cast<wchar_t *>(s.c_str()), s.size());
        static_cast<SmartData::Attribute<
            ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
            SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> *>(this)
            ->AddMember(key, &expandedInCurrentQuests);
        static_cast<SmartData::Attribute<
            ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
            SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> *>(this)
            ->SetMemberName(&s, key);
    }
    {
        PlotMemberName temporary(L"ExpandedInCompletedQuests");
        ECBase::ECString &s = temporary.get();
        unsigned int key = Crc32Wide(const_cast<wchar_t *>(s.c_str()), s.size());
        static_cast<SmartData::Attribute<
            ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
            SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> *>(this)
            ->AddMember(key, &expandedInCompletedQuests);
        static_cast<SmartData::Attribute<
            ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
            SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> *>(this)
            ->SetMemberName(&s, key);
    }
    {
        PlotMemberName temporary(L"Priority");
        ECBase::ECString &s = temporary.get();
        unsigned int key = Crc32Wide(const_cast<wchar_t *>(s.c_str()), s.size());
        static_cast<SmartData::Attribute<
            ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
            SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> *>(this)
            ->AddMember(key, &priority);
        static_cast<SmartData::Attribute<
            ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
            SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> *>(this)
            ->SetMemberName(&s, key);
    }
}

// From src/Game/0x006EC710_PlotGroup_PlotGroup.cpp
// FUNCTION: 0x006EC710 PlotGroup::~PlotGroup
// FUNCTION: 0x006EC7D0
void *CodexGroup::FindEntry(void *resRef)
{
    CodexEntry *result = 0;
    ECBase::ECDynArray<CodexEntry *> *list = codexList.GetValueAddress();
    unsigned int i = 0;
    if (CallVectorSize(list) > 0)
    {
        do
        {
            if (*(*list)[i]->resRef.GetValueAddress() == *static_cast<const ECBase::ECString *>(resRef))
            {
                result = (*list)[i];
                break;
            }
            ++i;
        } while (i < CallVectorSize(list));
    }
    return result;
}

// FUNCTION: 0x006EC880
void CodexGroup::RefreshUpdated()
{
    bool any = false;
    ECBase::ECDynArray<CodexEntry *> *list = codexList.GetValueAddress();
    unsigned int i = 0;
    if (CallVectorSize(list) > 0)
    {
        do
        {
            if ((*list)[i]->updated.Get())
            {
                any = true;
            }
            ++i;
        } while (i < CallVectorSize(list));
    }
    *updated.GetValueAddress() = any;
    updated.NotifyObservers();
}

// FUNCTION: 0x006EC900
void CodexGroup::ClearUpdated()
{
    ECBase::ECDynArray<CodexEntry *> *list = codexList.GetValueAddress();
    unsigned int i = 0;
    if (CallVectorSize(list) > 0)
    {
        do
        {
            *(*list)[i]->updated.GetValueAddress() = false;
            CodexEntry *entry = (*list)[i];
            entry->updated.NotifyObservers();
            ++i;
        } while (i < CallVectorSize(list));
    }
    *updated.GetValueAddress() = false;
    updated.NotifyObservers();
}

// FUNCTION: 0x006EC9B0
PlotTip::PlotTip(void *tip, unsigned int objectId, bool active)
    : object(objectId), tooltip(*static_cast<const ECBase::ECString *>(tip)), activeQuest(active)
{
    AddNamedMember(L"Object", &object);
    AddNamedMember(L"Tooltip", &tooltip);
    AddNamedMember(L"ActiveQuest", &activeQuest);
}

// FUNCTION: 0x006ECBA0 PlotTip::~PlotTip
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

// FUNCTION: 0x006ECF20 ChanterEntry::~ChanterEntry
// From src/Conversation/0x006ECFE0_ConversationLine_ConversationLine.cpp
// FUNCTION: 0x006ECFE0
ConversationLine::ConversationLine(unsigned int speaker_name_strref, unsigned int line_strref)
    : attr58(speaker_name_strref), attr68(line_strref), attr78(*(bool *)&speaker_name_strref = false)
{
    AddNamedMember(L"Speaker", &attr58);
    AddNamedMember(L"Line", &attr68);
    AddNamedMember(L"Player", &attr78);
}

// From src/Conversation/0x006ED1C0_ConversationLine_ConversationLine.cpp
// FUNCTION: 0x006ED1C0
ConversationLine::ConversationLine(unsigned int line_strref)
    : SmartData::SmartObject(), attr58(0u), attr68(line_strref), attr78(*(bool *)&line_strref = true)
{
    AddNamedMember(L"Speaker", &attr58);
    AddNamedMember(L"Line", &attr68);
    AddNamedMember(L"Player", &attr78);
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, AcceptChantersQuestMessage, &Journal::HandleMessage>
    AcceptChantersQuestHandler;

template <> inline AcceptChantersQuestHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Journal::HandleMessage_AcceptChantersQuestMessage);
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
    AsRegistry(this)->Register(StaticClassInfo(), &AcceptChantersQuestMessage::s_classInfo, h);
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
bool Journal::HandleMessage_MarkAllCodexAsReadMessage(const MarkAllCodexAsReadMessage &message)
{
    (void)message;
    ECBase::ECDynArray<CodexGroup *> *v = codexGroups.GetValueAddress();
    unsigned int i = 0;
    if (CallVectorSize(v) > 0)
    {
        do
        {
            if ((*v)[i] != 0)
            {
                (*v)[i]->ClearUpdated();
            }
            i = i + 1;
        } while (i < CallVectorSize(v));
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
    unsigned int count = (unsigned int)CallVectorSize(groups);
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
            count = (unsigned int)CallVectorSize(groups);
        } while (i < count);
    }
    *codexUpdated.GetValueAddress() = flag;
    codexUpdated.NotifyObservers();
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
            elem.SetTlkString(0x407b, entry->title.GetValueAddress());
            elem.SetTlkString(0x407c, entry->description.GetValueAddress());
            elem.SetStringById(0x407d, entry->parentPlot.GetValueAddress());
            elem.SetStringById(0x4080, entry->areaTag.GetValueAddress());
            elem.SetStringById(0x409d, entry->offerId.GetValueAddress());
            bool value;
            if (elem.HasField(0x408b))
            {
                value = entry->completed.Get();
                elem.SetUInt8(0x408b, &value);
            }
            if (elem.HasField(0x408c))
            {
                elem.SetStringById(0x408c, entry->name.GetValueAddress());
            }
            if (elem.HasField(0x409c))
            {
                value = entry->updated.Get();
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
            elem.SetTlkString(0x407b, entry->title.GetValueAddress());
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
                elem.SetTlkString(0x407b, entry->title.GetValueAddress());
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

typedef Messages::Private::MemberFunctionMessageHandler<Journal, MarkAllCodexAsReadMessage, &Journal::HandleMessage>
    MarkAllCodexAsReadHandler;

template <> inline MarkAllCodexAsReadHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Journal::HandleMessage_MarkAllCodexAsReadMessage);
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
    AsRegistry(this)->Register(StaticClassInfo(), &MarkAllCodexAsReadMessage::s_classInfo, handler);
}

// FUNCTION: 0x006EEA50
bool Journal::HandleMessage_MarkCodexAsReadMessage(const MarkCodexAsReadMessage &message)
{
    ECBase::ECDynArray<CodexGroup *> *v = codexGroups.GetValueAddress();
    for (unsigned int i = 0; i < v->size(); ++i)
    {
        if ((*v)[i] != 0)
        {
            CodexEntry *r =
                static_cast<CodexEntry *>((*v)[i]->FindEntry(const_cast<ECBase::ECString *>(&message.name)));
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

// FUNCTION: 0x006EEB10
void __fastcall Vector_RemoveValue(std::vector<ECBase::ECString> *self, int, const ECBase::ECString *value)
{
    self->erase(std::remove(self->begin(), self->end(), *value), self->end());
}

template <class A> void *SmartData::IndexedPointerMemberLookup<A>::GetMemberName(A *array, unsigned int index)
{
    (void)array;
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x006EEB80 SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EEC00 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<JournalEntry *> >::GetMemberName
// FUNCTION: 0x006EEC80 SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EECA0 SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EECD0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry *> >::GetValue()
{
    JournalEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return static_cast<SmartData::IAttribute *>(*p);
    return (void *)0;
}
template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x006EED10 SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EED90 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotGroup *> >::GetMemberName
// FUNCTION: 0x006EEE10 SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EEE30 SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EEE60
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup *> >::GetValue()
{
    PlotGroup **p = view->GetOrDefault(index);
    if (*p != 0)
        return static_cast<SmartData::IAttribute *>(*p);
    return (void *)0;
}
template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x006EEEA0 SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EEF20 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexGroup *> >::GetMemberName
// FUNCTION: 0x006EEFA0 SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EEFC0 SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EEFF0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup *> >::GetValue()
{
    CodexGroup **p = view->GetOrDefault(index);
    if (*p != 0)
        return static_cast<SmartData::IAttribute *>(*p);
    return (void *)0;
}
template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x006EF030 ECBase::ECDynArray<ConversationRecord *>::GetLast
// FUNCTION: 0x006EF090 SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EF120 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationRecord *> >::GetMemberName
// FUNCTION: 0x006EF1A0 SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EF1C0 SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EF1F0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord *> >::GetValue()
{
    ConversationRecord **p = view->GetOrDefault(index);
    if (*p != 0)
        return static_cast<SmartData::IAttribute *>(*p);
    return (void *)0;
}
template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, MarkCodexAsReadMessage, &Journal::HandleMessage>
    MarkCodexAsReadHandler;

template <> inline MarkCodexAsReadHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Journal::HandleMessage_MarkCodexAsReadMessage);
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
    AsRegistry(this)->Register(StaticClassInfo(), &MarkCodexAsReadMessage::s_classInfo, h);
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

// FUNCTION: 0x006EF6F0 SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EF770 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ChanterEntry *> >::GetMemberName
// FUNCTION: 0x006EF7F0 SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EF810 SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EF840
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ChanterEntry *> >::GetValue()
{
    ChanterEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return static_cast<SmartData::IAttribute *>(*p);
    return (void *)0;
}
template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ChanterEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x006EF880 SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EF900 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexEntry *> >::GetMemberName
// FUNCTION: 0x006EF980 SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EF9A0 SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EF9D0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexEntry *> >::GetValue()
{
    CodexEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return static_cast<SmartData::IAttribute *>(*p);
    return (void *)0;
}
template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x006EFA10 SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EFA90 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationLine *> >::GetMemberName
// FUNCTION: 0x006EFB10 SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EFB30 SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EFB60
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationLine *> >::GetValue()
{
    ConversationLine **p = view->GetOrDefault(index);
    if (*p != 0)
        return static_cast<SmartData::IAttribute *>(*p);
    return (void *)0;
}
template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationLine *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x006EFBA0 SmartData::Attribute<ECBase::ECDynArray<CCObject *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EFC20 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCObject *> >::GetMemberName
// FUNCTION: 0x006EFCA0 SmartData::Attribute<ECBase::ECDynArray<CCObject *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EFCC0 SmartData::Attribute<ECBase::ECDynArray<CCObject *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EFCF0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> >::GetValue()
{
    CCObject **p = view->GetOrDefault(index);
    if (*p != 0)
        return static_cast<SmartData::IAttribute *>(*p);
    return (void *)0;
}
template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

// FUNCTION: 0x006EFD30 SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006EFDB0 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PlotTip *> >::GetMemberName
// FUNCTION: 0x006EFE30 SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x006EFE50 SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x006EFE80
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip *> >::GetValue()
{
    PlotTip **p = view->GetOrDefault(index);
    if (*p != 0)
        return static_cast<SmartData::IAttribute *>(*p);
    return (void *)0;
}
template <> bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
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

template <class T> bool SmartData::ArrayMemberIteratorImpl<T>::IsValid()
{
    return index >= 0 && index < (int)container->size();
}

template <class T> void *SmartData::ArrayMemberIteratorImpl<T>::GetValue()
{
    return (void *)&(*container)[index];
}

// FUNCTION: 0x006F0BD0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x006F0C40 SmartData::operator==<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>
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
// FUNCTION: 0x006F11F0 ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray
// FUNCTION: 0x006F1250 ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator=

// FUNCTION: 0x006F12C0
template <>
void ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >::Resize(unsigned int count)
{
    resize(count, LocString());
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

namespace ECBase
{
// Defined out of line in src/Core/ECDynArray_AttrTlkString.cpp (0x006F12C0).
template <> void ECDynArray<SmartData::Attribute<TlkString> >::Resize(unsigned int count);

// FUNCTION: 0x006F15E0 SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x006F1660 ECBase::ECDynArray<Attribute<TlkString> >::ECDynArray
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

template <> __forceinline void ECDynArrayResizeDefault(std::vector<Attribute<TlkString> > &v, unsigned int n)
{
    static_cast<ECDynArray<Attribute<TlkString> > &>(v).Resize(n);
}

} // namespace ECBase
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
        ConversationRecord **first = arr->RawFirst();
        int n;
        ConversationRecord **p;
        if (first == 0 || (n = static_cast<int>(arr->RawLast() - first)) == 0)
        {
            p = &ECBase::ECDynArray<ConversationRecord *>::s_default;
        }
        else
        {
            unsigned int idx = 0;
            if (!(idx < static_cast<unsigned int>(n)))
            {
                _invalid_parameter_noinfo();
            }
            p = arr->RawFirst();
        }
        (*p)->attr.GetValueAddress()->push_back(cl);
    }
}

static __forceinline void AppendConversationLine(ECBase::ECDynArray<ConversationRecord *> *arr, ConversationLine *line)
{
    ConversationRecord **p;
    unsigned int m;
    if (arr->RawFirst() == 0 || (m = static_cast<unsigned int>(arr->RawLast() - arr->RawFirst())) == 0)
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

// From src/Game/0x006F2810_CodexEntry_CodexEntry.cpp
// FUNCTION: 0x006F2810
CodexEntry::CodexEntry(const ECBase::ECString &rr, const TlkString &nm)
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

// From src/Game/0x006F2B80_CodexEntry_CodexEntry.cpp
// FUNCTION: 0x006F2B80 CodexEntry::~CodexEntry
// FUNCTION: 0x006F2C50
void CodexEntry::SetDescription(unsigned int index, const TlkString &text, bool markUpdated)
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

// FUNCTION: 0x006F32D0 ChanterBoard::~ChanterBoard
// FUNCTION: 0x006F3370
void ChanterBoard::AddEntry(void *plotRef, int visibleFlag, int acceptedFlag, bool accepted)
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
                entry->plotRef.Set(*static_cast<const ECBase::ECString *>(plotRef));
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
    RegisterConversationLines(this, L"ConversationLines", &attr);
}

// FUNCTION: 0x006F3650
ConversationRecord::~ConversationRecord()
{
    attr.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x006F39D0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x006F3BC0
bool Journal::HandleMessage_ClearChanterBoardMessage(const ClearChanterBoardMessage &message)
{
    (void)message;
    ClearChanterBoard();
    return true;
}

static __forceinline void AddFieldInline(Gff4::Template &t, unsigned int id, unsigned int v)
{
    t.AddField(id, Gff4::FieldType(v));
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
                            ai->AddEventDeltaTime(0, 0, (int)attr, (int)attr, 10, ev);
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
                    i = i + 1;
                } while (i < rowCount);
            }
        }
    }
}

static __forceinline ECBase::ECDynArray<ConversationRecord *> *InsertConversationRecord(Journal *self,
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

// FUNCTION: 0x006F4CD0 MessageFactoryRegistry::RegisterText<SetActiveQuestMessage>

// From src/Core/0x006F4D90_Convert_StringToUint16.cpp
// FUNCTION: 0x006F4D90
void Convert::StringToUint16(const ECBase::ECString &text, unsigned short *value)
{
    std::wstringstream stream;
    text.WriteTo(stream);
    stream >> *value;
}

// From src/Core/0x006F4E40_Convert_Uint16ToString.cpp
// FUNCTION: 0x006F4E40
void Convert::Uint16ToString(unsigned short *value, ECBase::ECString *outString)
{
    std::wstringstream ss;
    ss << *value;
    outString->Assign(ss.str().c_str());
}

typedef Messages::Private::MemberFunctionMessageHandler<Journal, ClearChanterBoardMessage, &Journal::HandleMessage>
    ClearChanterBoardHandler;

template <> inline ClearChanterBoardHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Journal::HandleMessage_ClearChanterBoardMessage);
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
    AsRegistry(this)->Register(StaticClassInfo(), &ClearChanterBoardMessage::s_classInfo, h);
}

// FUNCTION: 0x006F4FB0
bool Journal::HandleMessage_SetActiveQuestMessage(const SetActiveQuestMessage &message)
{
    ECBase::ECString local(*reinterpret_cast<const ECBase::ECString *>(&message.name));
    SetActivePlot(&local);
    return true;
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
        entry->title.Set(name);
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

__forceinline bool CodexEntryNameLess::operator()(CodexEntry *const &a, CodexEntry *const &b) const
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
    unsigned int g = 0;
    if (CallVectorSize(groups) > 0U)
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
                if (CallVectorSize(ents) > 0U)
                {
                    do
                    {
                        CodexEntry **ep = &(*ents)[i];
                        (*ep)->index.Set(index);
                        index = index + 1;
                        i = i + 1;
                    } while (i < CallVectorSize(ents));
                }
            }
            g = g + 1;
        } while (g < CallVectorSize(groups));
    }
}

// FUNCTION: 0x006F58E0
void Journal::RemovePlotDestination(ECBase::ECString *tag, ECBase::ECString *plotGuid)
{
    MapFindResult<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > r =
        AsDestinationMap(plotDestinationMap)->MapTryFind<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> >(*tag);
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

typedef Messages::Private::MemberFunctionMessageHandler<Journal, SetActiveQuestMessage, &Journal::HandleMessage>
    SetActiveQuestHandler;

template <> inline SetActiveQuestHandler::MemberFunctionMessageHandler()
{
    SetHandlerFn(&Journal::HandleMessage_SetActiveQuestMessage);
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
    AsRegistry(this)->Register(StaticClassInfo(), &SetActiveQuestMessage::s_classInfo, h);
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
    Journal *self = AsJournalRegistry();
    self->RegisterHandler_SetActiveQuestMessage();
    self = AsJournalRegistry();
    self->RegisterHandler_AcceptChantersQuestMessage();
    self = AsJournalRegistry();
    self->RegisterHandler_ClearChanterBoardMessage();
    self = AsJournalRegistry();
    self->RegisterHandler_MarkCodexAsReadMessage();
    self = AsJournalRegistry();
    self->RegisterHandler_MarkAllCodexAsReadMessage();
}

// From src/Game/0x006F6090_PlotDestinationMap_Insert.cpp
// FUNCTION: 0x006F6090
bool PlotDestinationMap::Insert(const Key &tag, const Value &plots)
{
    return map.insert(Map::value_type(tag, plots)).second;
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
        MapFindResult<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > found =
            AsDestinationMap(plotDestinationMap)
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

// From src/Game/0x006F6210_PlotDestinationMap_PlotDestinationMap.cpp
// FUNCTION: 0x006F6210
PlotDestinationMap::PlotDestinationMap(Value v0) : defaultValue(0)
{
    defaultValue = v0;
}

// From src/Game/0x006F62C0_PlotDestinationMap_PlotDestinationMap.cpp
// FUNCTION: 0x006F62C0
PlotDestinationMap::~PlotDestinationMap()
{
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
inline Messages::ClassInfo *Journal::GetClassInfo()
{
    return StaticClassInfo();
}

static __forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int hash =
        static_cast<SmartData::IAttribute *>(&tm->tokens)->GetMemberId(const_cast<ECBase::ECString *>(&name));
    tm->ClearObject(hash);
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
    ClearTokenObject(L"Journal");
    conversations.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x006F7290
void Journal::ReadFromSave(Gff4::BlockRef *save)
{
    if (save->block == 0)
    {
        return;
    }

    if (save->HasField(0x408d))
    {
        Gff4::BlockRef groupList;
        save->GetStructListField(&groupList, 0x408d);
        if (groupList.block != 0)
        {
            unsigned int count = groupList.GetListCount();
            g_plotGroupLastId = 0xFFFF;
            Gff4::BlockRef elem;
            for (unsigned int i = 0; i < count; ++i)
            {
                Gff4::BlockRef tmp;
                const Gff4::BlockRef *__restrict source =
                    static_cast<const Gff4::BlockRef *>(groupList.GetStructListElement(&tmp, i));
                elem = *source;
                if (elem.block != 0)
                {
                    void *const groupNameDefault = 0;
                    ECBase::ECString name = elem.GetStringById(0x408e, NullDefault<ECBase::ECString>(groupNameDefault));
                    PlotGroup *group = AddPlotGroup(name, LocString());
                    if (group != 0)
                    {
                        short priorityDefault = 0;
                        group->priority.Set(elem.GetUInt16(0x4091, &priorityDefault));
                        unsigned char currentExpandedDefault = 0;
                        group->expandedInCurrentQuests.Set(elem.GetUInt8(0x408f, &currentExpandedDefault) != 0);
                        unsigned char completedExpandedDefault = 0;
                        group->expandedInCompletedQuests.Set(elem.GetUInt8(0x4090, &completedExpandedDefault) != 0);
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
    save->GetStructListField(&activeList, 0x4079);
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
            elem = *static_cast<Gff4::BlockRef *>(activeList.GetStructListElement(&tmp, i));
            if (elem.block != 0)
            {
                void *const resRefDefault = 0;
                ECBase::ECString resRef = elem.GetStringById(0x407e, NullDefault<ECBase::ECString>(resRefDefault));
                void *nameDefault = 0;
                LocString name = elem.GetTlkString(0x407b, NullDefault<LocString>(nameDefault));
                void *descriptionDefault = 0;
                LocString description = elem.GetTlkString(0x407c, NullDefault<LocString>(descriptionDefault));
                void *const parentPlotDefault = 0;
                ECBase::ECString parentPlot =
                    elem.GetStringById(0x407d, NullDefault<ECBase::ECString>(parentPlotDefault));
                void *const areaTagDefault = 0;
                ECBase::ECString areaTag = elem.GetStringById(0x4080, NullDefault<ECBase::ECString>(areaTagDefault));
                ECBase::ECString offerId("");
                if (!elem.IsFieldUnset(0x409d))
                {
                    void *const offerIdDefault = 0;
                    offerId = elem.GetStringById(0x409d, NullDefault<ECBase::ECString>(offerIdDefault));
                }
                bool completed = false;
                if (elem.HasField(0x408b))
                {
                    completed = false;
                    completed = elem.GetUInt8(0x408b, reinterpret_cast<unsigned char *>(&completed)) != 0;
                }
                ECBase::ECString areaName("");
                if (elem.HasField(0x408c))
                {
                    areaName = elem.GetStringById(0x408c, L"");
                }
                bool updated = false;
                if (elem.HasField(0x409c))
                {
                    updated = false;
                    updated = elem.GetUInt8(0x409c, reinterpret_cast<unsigned char *>(&updated)) != 0;
                }
                UpdateEntry(resRef, name, description, parentPlot, areaTag, offerId, areaName, completed, updated);
            }
        }
    }

    Gff4::BlockRef completedList;
    save->GetStructListField(&completedList, 0x407a);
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
            elem = *static_cast<Gff4::BlockRef *>(completedList.GetStructListElement(&tmp, i));
            if (elem.block != 0)
            {
                void *const resRefDefault = 0;
                ECBase::ECString resRef = elem.GetStringById(0x407e, NullDefault<ECBase::ECString>(resRefDefault));
                void *nameDefault = 0;
                LocString name = elem.GetTlkString(0x407b, NullDefault<LocString>(nameDefault));
                void *descriptionDefault = 0;
                LocString description = elem.GetTlkString(0x407c, NullDefault<LocString>(descriptionDefault));
                void *const parentPlotDefault = 0;
                ECBase::ECString parentPlot =
                    elem.GetStringById(0x407d, NullDefault<ECBase::ECString>(parentPlotDefault));
                void *const areaTagDefault = 0;
                ECBase::ECString areaTag = elem.GetStringById(0x4080, NullDefault<ECBase::ECString>(areaTagDefault));
                ECBase::ECString offerId("");
                if (!elem.IsFieldUnset(0x409d))
                {
                    void *const offerIdDefault = 0;
                    offerId = elem.GetStringById(0x409d, NullDefault<ECBase::ECString>(offerIdDefault));
                }
                bool completed = false;
                if (elem.HasField(0x408b))
                {
                    completed = false;
                    completed = elem.GetUInt8(0x408b, reinterpret_cast<unsigned char *>(&completed)) != 0;
                }
                ECBase::ECString areaName("");
                if (elem.HasField(0x408c))
                {
                    areaName = elem.GetStringById(0x408c, L"");
                }
                bool updated = true;
                UpdateEntry(resRef, name, description, parentPlot, areaTag, offerId, areaName, completed, updated);
                CompletePlot(resRef, false);
            }
        }
    }

    if (save->HasField(0x408a))
    {
        Gff4::BlockRef orphanList;
        save->GetStructListField(&orphanList, 0x408a);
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
                elem = *static_cast<Gff4::BlockRef *>(orphanList.GetStructListElement(&tmp, i));
                if (elem.block != 0)
                {
                    void *const resRefDefault = 0;
                    ECBase::ECString resRef = elem.GetStringById(0x407e, NullDefault<ECBase::ECString>(resRefDefault));
                    void *nameDefault = 0;
                    LocString name = elem.GetTlkString(0x407b, NullDefault<LocString>(nameDefault));
                    void *descriptionDefault = 0;
                    LocString description = elem.GetTlkString(0x407c, NullDefault<LocString>(descriptionDefault));
                    void *const parentPlotDefault = 0;
                    ECBase::ECString parentPlot =
                        elem.GetStringById(0x407d, NullDefault<ECBase::ECString>(parentPlotDefault));
                    void *const areaTagDefault = 0;
                    ECBase::ECString areaTag =
                        elem.GetStringById(0x4080, NullDefault<ECBase::ECString>(areaTagDefault));
                    ECBase::ECString offerId("");
                    if (!elem.IsFieldUnset(0x409d))
                    {
                        void *const offerIdDefault = 0;
                        offerId = elem.GetStringById(0x409d, NullDefault<ECBase::ECString>(offerIdDefault));
                    }
                    AddEntry(resRef, name, description, parentPlot, areaTag, offerId);
                }
            }
        }
    }

    Gff4::BlockRef destList;
    save->GetStructListField(&destList, 0x4081);
    if (destList.block != 0)
    {
        unsigned int count = destList.GetListCount();
        Gff4::BlockRef elem;
        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::BlockRef tmp;
            const Gff4::BlockRef *__restrict source =
                static_cast<const Gff4::BlockRef *>(destList.GetStructListElement(&tmp, i));
            elem = *source;
            if (elem.block != 0)
            {
                void *const tagDefault = 0;
                ECBase::ECString tag = elem.GetStringById(0x4082, NullDefault<ECBase::ECString>(tagDefault));
                Gff4::BlockRef guids;
                elem.GetStructFieldRef(&guids, 0x4083);
                unsigned int guidCount = guids.GetListCount();
                for (unsigned int j = 0; j < guidCount; ++j)
                {
                    ECBase::ECString guid = guids.GetListElementString(j);
                    AddPlotDestination(&tag, &guid, false);
                }
            }
        }
    }

    if (save->HasField(0x4084))
    {
        Gff4::BlockRef convList;
        save->GetStructListField(&convList, 0x4084);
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
                elem = *static_cast<Gff4::BlockRef *>(convList.GetStructListElement(&tmp, count - i - 1));
                if (elem.block != 0)
                {
                    Gff4::BlockRef lines;
                    elem.GetStructListField(&lines, 0x4085);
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
                                const Gff4::BlockRef *__restrict source =
                                    static_cast<const Gff4::BlockRef *>(lines.GetStructListElement(&tmp2, j));
                                lineElem = *source;
                                if (lineElem.block != 0)
                                {
                                    unsigned int lineStrRefDefault = 0;
                                    unsigned int lineStrRef = lineElem.GetRawDword(0x4087, &lineStrRefDefault);
                                    unsigned int playerDefault = 0;
                                    bool isPlayer = lineElem.GetUInt8(
                                                        0x4088, reinterpret_cast<unsigned char *>(&playerDefault)) != 0;
                                    if (isPlayer)
                                    {
                                        AddPlayerConversationLine(lineStrRef);
                                    }
                                    else
                                    {
                                        unsigned int speakerDefault = 0;
                                        unsigned int speaker = lineElem.GetRawDword(0x4086, &speakerDefault);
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

    save->GetTlkString(0x407f, LocString()).CopyTo(&storyText);
    ECBase::ECString activePlotName = save->GetStringById(0x407e, L"");
    SetActivePlot(&activePlotName);
    GUI::GUILoading *loading = static_cast<GUI::GUILoading *>(g_clientExoApp->guiSystem->Scene(0xe));
    if (loading != 0)
    {
        storyText.CopyTo(loading->GUILoading_data.GetValueAddress());
        loading->GUILoading_data.NotifyObservers();
    }
}

// From
// src/Game/0x006F82B0_PlotDestinationMap_PlotDestinationMap_constPlotDestinationMap.cpp
// FUNCTION: 0x006F82B0
PlotDestinationMap::PlotDestinationMap(const PlotDestinationMap &source)
    : map(source.map), defaultKey(source.defaultKey), defaultValue(source.defaultValue)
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

// FUNCTION: 0x006F8530
SmartData::SmartObject *Journal::Clone()
{
    return new Journal(*this);
}

template <> ECBase::ECString SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}

template <> ECBase::ECString SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}
