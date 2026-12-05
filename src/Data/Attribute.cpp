#include "PCH/DataPCH.h"
#include "SmartData/TokenPath.h"
#include "SmartData/Attribute.h"

template <> inline __declspec(noinline) SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::~Attribute();

template <>
inline __declspec(noinline) SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Attribute(
    const SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> &) throw();

#include "AbilityGUIInfo.h"
#include "AbilityInstance.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCreatureAttribute.h"
#include "CClientExoApp.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Equipment.h"
#include "FilteredGroupedItemView.h"
#include "GUI/DragData.h"
#include "GUI/GUICommunityFeatures.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/GUIScreenshotInfo.h"
#include "GUI/HighlightInfo.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "GUIISOEntry.h"
#include "ItemLocation.h"
#include "JournalEntry.h"
#include "LocString.h"
#include "Money.h"
#include "ObjectIDArrayIteratorImpl.h"
#include "PartyPickerEntry.h"
#include "PartyTactics.h"
#include "String/String.h"
#include "SmartData/ArrayMemberIteratorImpl.h"
#include "SmartData/ExternalStorage.h"
#include "SmartData/MapMemberIteratorImpl.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include "TlkString.h"
#include "Convert.h"
#include <intrin.h>
#include <new>
#include <string>
#include <string.h>
#include <vector>
#include <windows.h>

template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return this->value;
}

extern ECBase::ECString g_emptyString;

void __cdecl ParseBoolFromWString(void *text, bool *out);

void __cdecl FormatBoolToWString(bool *value, void *out);

namespace SmartData
{
template <class T> void StringToValue(const ECBase::ECString &text, T *value);

template <class T> void ValueToString(T *value, ECBase::ECString *out);

void ConvertBoolFromString(void *string, unsigned char *out);

void ConvertBoolToString(const unsigned char *value, ECBase::ECString *outString);

typedef Attribute<ECBase::ECString> ECStringAttribute;

template <>
bool operator== <ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification>(const ECStringAttribute &a,
                                                                                          const ECStringAttribute &b);

template <> inline __declspec(noinline) short Attribute<short, NoMemberLookup>::Get() const throw()
{
    return this->value;
}

template <> inline __declspec(noinline) unsigned short Attribute<unsigned short, NoMemberLookup>::Get() const throw()
{
    return this->value;
}

template <> ECBase::ECString Attribute<short, NoMemberLookup>::GetText();

template <> ECBase::ECString Attribute<unsigned char, NoMemberLookup>::GetText();

template <> ECBase::ECString Attribute<AbilityInstance *, PointerMemberLookup>::GetText();

template <> ECBase::ECString Attribute<SmartObject *, PointerMemberLookup>::GetText();

template <> ECBase::ECString Attribute<GUI::DragData *, PointerMemberLookup>::GetText();

} // namespace SmartData
typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > AttributeMembers;

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage>
    ExternalStringAttribute;

typedef SmartData::Attribute<short> ShortAttribute;

typedef SmartData::Attribute<int> IntAttribute;

typedef ECBase::ECDynArray<IntAttribute> IntArray;

typedef SmartData::Attribute<bool> BoolAttribute;

typedef SmartData::Attribute<TlkString> TlkAttribute;

typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> CreatureAttribute;

typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup> ObjectIDAttribute;

typedef SmartData::Attribute<unsigned int> UnsignedAttribute;

typedef SmartData::Attribute<float> FloatAttribute;

typedef SmartData::Attribute<ECBase::ECDynArray<UnsignedAttribute>, SmartData::IndexedMemberLookup>
    UnsignedAttributeArray;

typedef SmartData::Attribute<ECBase::ECDynArray<FloatAttribute>, SmartData::IndexedMemberLookup> FloatAttributeArray;

template <> __forceinline ECBase::ECDynArray<UnsignedAttribute>::~ECDynArray()
{
}

template <> __forceinline ECBase::ECDynArray<FloatAttribute>::~ECDynArray()
{
}

typedef SmartData::Attribute<ECBase::ECDynArray<BoolAttribute>, SmartData::IndexedMemberLookup> BoolAttributeArray;

typedef SmartData::Attribute<ECBase::ECDynArray<ShortAttribute>, SmartData::IndexedMemberLookup> ShortAttributeArray;

typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> AbilityInstanceAttribute;

template <> bool ECBase::ECDynArray<IntAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<BoolAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<UnsignedAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<FloatAttribute>::operator!=(const ECDynArray &);

template <> bool ECBase::ECDynArray<AbilityInstanceAttribute>::operator==(const ECDynArray &);

template <> bool ECBase::ECDynArray<ShortAttribute>::operator==(const ECDynArray &);

template <> bool ECBase::ECDynArray<SmartData::Attribute<TlkString> >::operator==(const ECDynArray &);

#include "Ability.h"
#include "Alert.h"
#include "ArmyInfo.h"
#include "Backpack.h"
#include "CCWayPoint.h"
#include "ChanterBoard.h"
#include "ChanterEntry.h"
#include "ClassRank.h"
#include "CodexEntry.h"
#include "CodexGroup.h"
#include "ConversationLine.h"
#include "ConversationRecord.h"
#include "EffectGUIInfo.h"
#include "HeroInfo.h"
#include "Inventory.h"
#include "ItemRepository.h"
#include "MapLocation.h"
#include "MapObject.h"
#include "MapTravelPoint.h"
#include "ModuleInfo.h"
#include "PartyMemberApproval.h"
#include "PartyTacticEntry.h"
#include "PlotGroup.h"
#include "PlotItems.h"
#include "PlotTip.h"
#include "PortraitProperties.h"
#include "PRCDownloadingContent.h"
#include "PRCInstalledContent.h"
#include "PRCOffer.h"
#include "Response.h"
#include "SaveFileInfo.h"
#include "Tutorial.h"
#include "GUI/AppearanceSlider.h"
#include "GUI/AppearanceSliderGroup.h"
#include "GUI/ChampionshipScoreboardEntry.h"
#include "GUI/GeneralScoreboardEntry.h"
#include "GUI/Ingredient.h"
#include "GUI/Recipe.h"

namespace GUI
{
void ResetDynArray(int, ECBase::ECDynArray<HighlightInfo *> *);

} // namespace GUI
__forceinline void *operator new(size_t size, ECBase::ECDynArray<GUI::HighlightInfo *> *view) throw()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> > Iterator;
    Iterator *result = (Iterator *)::operator new(size);
    if (result)
    {
        result->view = view;
    }
    return result;
}

__forceinline void *operator new(size_t size, ECBase::ECDynArray<GUIISOEntry *> *owner) throw()
{
    void *storage = ::operator new(size);
    if (storage)
        ((SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> > *)storage)->view = owner;
    return storage;
}

__forceinline void *operator new(unsigned int size, ECBase::ECDynArray<ClassRank *> *owner)
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank *> > Iterator;
    Iterator *result = (Iterator *)::operator new(size);
    if (result)
        result->view = owner;
    return result;
}

__forceinline void *operator new(size_t size, ECBase::ECDynArray<CCObject *> *view)
{
    void *storage = ::operator new(size);
    if (storage)
        static_cast<SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> > *>(storage)->view = view;
    return storage;
}

static __forceinline void *MakeIterator(void *view)
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> > *result =
        new ((ECBase::ECDynArray<GUI::HighlightInfo *> *)view)
            SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo *> >;
    if (result)
        result->index = 0;
    return result;
}

template <> ECBase::ECDynArray<FloatAttribute>::ECDynArray(const ECDynArray &other);

template <> ECBase::ECDynArray<UnsignedAttribute>::ECDynArray(const ECDynArray &other);

template <> double SmartData::Attribute<int, SmartData::NoMemberLookup>::GetNumber();

template <> SmartData::Attribute<int, SmartData::NoMemberLookup>::~Attribute();

template <> ECBase::ECString SmartData::Attribute<ECBase::ECString>::GetText();

template <> void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::GetTextInto(void *out);

template <> void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> *SmartData::Attribute<
    ECBase::ECString, SmartData::NoMemberLookup>::Set(const ECBase::ECString &text);

template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::~Attribute();

template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(ECBase::ECString const &value);

// FUNCTION: 0x00401D80 SmartData::IAttribute::~IAttribute

// FUNCTION: 0x00403260 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>,SmartData::NamedMemberLookup>::GetText

// FUNCTION: 0x00403280
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(
    ECBase::ECString const &value)
    : InternalStorage<ECBase::ECString>(value)
{
}

// FUNCTION: 0x00403310
template <> inline __declspec(noinline) SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00403380
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> *SmartData::Attribute<
    ECBase::ECString, SmartData::NoMemberLookup>::Set(const ECBase::ECString &text)
{
    if (this->value != const_cast<ECBase::ECString *>(&text))
    {
        this->value = text;
        // the observers through Observable's slot 3 (NotifyObservers), called by
        // member pointer: the vcall thunk 0x00868040
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x004033C0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::SetFromText(
    void *text)
{
    ECBase::ECString local(*GetValueAddress());
    local = *(const ECBase::ECString *)text;
    Set(local);
}

// FUNCTION: 0x00403460
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::GetTextInto(
    void *out)
{
    ECBase::ECString *p = (ECBase::ECString *)this->GetValueAddress();
    ECBase::ECString &(ECBase::ECString::*copy)(const ECBase::ECString &) = &ECBase::ECString::operator=;
    (((ECBase::ECString *)out)->*copy)(*p);
    return out;
}

// FUNCTION: 0x00403480
template <> inline __declspec(noinline) ECBase::ECString SmartData::Attribute<ECBase::ECString>::GetText()
{
    ECBase::ECString result;
    result = *GetValueAddress();
    return result;
}

// FUNCTION: 0x004039F0
template <> inline __declspec(noinline) SmartData::Attribute<int, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00403A50
template <> inline __declspec(noinline) double SmartData::Attribute<int, SmartData::NoMemberLookup>::GetNumber()
{
    return (double)Get();
}

// FUNCTION: 0x00406000 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::GetMemberId

// FUNCTION: 0x00407230 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::HasMember

// FUNCTION: 0x00407290
void *SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup>::CreateMemberIterator()
{
    typedef ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > Map;
    typedef MapMemberIteratorImpl<Map> Iter;
    Iter *it = (Iter *)::operator new(0x14);
    if (it != 0)
    {
        it->MapMemberIteratorImpl<Map>::MapMemberIteratorImpl();
        _ReadWriteBarrier();
        it->map = (Map *)((char *)this + 0xc);
        it->it.owner = 0;
        it->it.node = 0;
        it->valid = false;
        _ReadWriteBarrier();
        char *m = *(char *volatile *)&it->map;
        if (*(int *)(m + 0xc) == 0)
        {
            it->valid = false;
            return it;
        }
        MapMemberNode *first = **(MapMemberNode ***)(m + 8);
        it->it.owner = (MapMemberTable *)(m + 4);
        it->it.node = first;
        it->valid = true;
        return it;
    }
    return 0;
}

// FUNCTION: 0x00408240
void *SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup>::FindMember(unsigned int id)
{
    return NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > >::
        FindMember(GetValueAddress(), id);
}

// FUNCTION: 0x00408260
void *SmartData::Attribute<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
    SmartData::NamedMemberLookup>::GetMemberName(unsigned int key)
{
    return NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> > >::
        GetMemberName(GetValueAddress(), key);
}

template <> void SmartData::Attribute<int, SmartData::NoMemberLookup>::SetFromText(void *text);

// VC8 emits this copy routine out of line for the named-member map.
typedef AttributeMembers::Base::_Mybase AttributeMemberHash;

// FUNCTION: 0x0040ABF0 stdext::_Hash::_Copy
template void AttributeMemberHash::_Copy(const AttributeMemberHash &);

// FUNCTION: 0x00413370
void SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup>::AddMember(unsigned int key, void *member)
{
    GetValueAddress()->Insert(key, static_cast<IAttribute *>(member));
    NotifyObservers();
}

// FUNCTION: 0x004133C0
template <>
inline __declspec(noinline) void SmartData::Attribute<int, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    int value = Get();
    String::TextToInt(*static_cast<const ECBase::ECString *>(text), &value);
    Set(value);
}

// FUNCTION: 0x004134C0
void SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup>::MembersFromString(void *,
                                                                                             AttributeMembers *out)
{
    AttributeMembers members;
    // Copy the table contents and preserve the destination map's defaults.
    out->Base::operator=(members);
}

// FUNCTION: 0x00413550
void *SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup>::Set(void *input)
{
    const AttributeMembers &members = *static_cast<const AttributeMembers *>(input);
    if (value != members)
    {
        value.Base::operator=(members);
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x00413590
void SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup>::SetFromText(void *text)
{
    AttributeMembers members(*GetValueAddress());
    MembersFromString(text, &members);
    Set(&members);
}

// FUNCTION: 0x00413630
void SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup>::RemoveMember(unsigned int key)
{
    unsigned int memberId = key;
    GetValueAddress()->erase(memberId);
    NotifyObservers();
}

// FUNCTION: 0x00478190
template <>
inline __declspec(noinline) SmartData::Attribute<bool, SmartData::NoMemberLookup>::Attribute(bool const &value) throw()
    : InternalStorage<bool>(value)
{
}

// FUNCTION: 0x004781D0
template <> inline __declspec(noinline) SmartData::Attribute<bool, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00478230
template <> inline __declspec(noinline) double SmartData::Attribute<bool, SmartData::NoMemberLookup>::GetNumber()
{
    char v = Get();
    if (v != 0)
    {
        return 1.0;
    }
    return 0.0;
}

// FUNCTION: 0x00489C40
template <>
inline __declspec(noinline) void SmartData::Attribute<bool, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    bool value = Get();
    ParseBoolFromWString(text, &value);
    Set(value);
}

// FUNCTION: 0x00489C80
template <>
inline __declspec(noinline) void *SmartData::Attribute<bool, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    unsigned char b = Get();
    FormatBoolToWString((bool *)&b, out);
    return out;
}

// FUNCTION: 0x0048D160
template <>
inline __declspec(noinline) SmartData::Attribute<bool, SmartData::NoMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<bool>(other.value)
{
}

// FUNCTION: 0x0048D190
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECString>(other.value)
{
}

// FUNCTION: 0x004984E0
template <>
inline __declspec(noinline) SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00498550
template <> inline __declspec(noinline) SmartData::Attribute<short, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004985C0
template <>
inline __declspec(noinline) SmartData::Attribute<short, SmartData::NoMemberLookup> *SmartData::Attribute<
    short, SmartData::NoMemberLookup>::Set(short value)
{
    if (this->value != value)
    {
        this->value = value;
        // the observers through Observable's slot 3 (NotifyObservers), called by
        // member pointer: the vcall thunk 0x00868040
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x004985F0
template <> inline __declspec(noinline) double SmartData::Attribute<short, SmartData::NoMemberLookup>::GetNumber()
{
    return (double)(int)Get();
}

// FUNCTION: 0x00498650
template <>
inline __declspec(noinline) SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::Attribute(
    AbilityInstance *const &value) throw()
    : InternalStorage<AbilityInstance *>(value)
{
}

// FUNCTION: 0x00498680
template <>
inline __declspec(noinline) SmartData::Attribute<short, SmartData::NoMemberLookup>::Attribute(
    short const &value) throw()
    : InternalStorage<short>(value)
{
}

// FUNCTION: 0x004A1D20
template <>
inline __declspec(noinline) void SmartData::Attribute<short, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    short value = Get();
    StringToValue<short>(*(const ECBase::ECString *)text, &value);
    Set(value);
}

// FUNCTION: 0x004A1D60
template <>
inline __declspec(noinline) void *SmartData::Attribute<short, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    short value = Get();
    ValueToString<short>(&value, (ECBase::ECString *)out);
    return out;
}

// FUNCTION: 0x004A9730
template <>
inline __declspec(noinline) SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Attribute(
    unsigned int const &value) throw()
    : InternalStorage<unsigned int>(value)
{
}

// FUNCTION: 0x004A9770
template <> inline __declspec(noinline) SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004A97D0
template <>
inline __declspec(noinline) SmartData::Attribute<int, SmartData::NoMemberLookup> *SmartData::Attribute<
    int, SmartData::NoMemberLookup>::Set(int value)
{
    if (this->value != value)
    {
        this->value = value;
        // the observers through Observable's slot 3 (NotifyObservers), called by
        // member pointer: the vcall thunk 0x00868040
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x004A97F0
template <>
inline __declspec(noinline) double SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::GetNumber()
{
    unsigned int v = (unsigned int)Get();
    return (double)v;
}

// FUNCTION: 0x004AB810
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004AB8A0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004AB9A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCInstalledContent *> >::GetMemberName(GetValueAddress(),
                                                                                                 key);
}

// FUNCTION: 0x004AB9C0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent *> > Impl;
    Impl *p = (Impl *)::operator new(sizeof(Impl));
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PRCInstalledContent *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x004ABA30
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004ABB30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCDownloadingContent *> >::GetMemberName(GetValueAddress(),
                                                                                                   key);
}

// FUNCTION: 0x004ABB50
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCDownloadingContent *> > Impl;
    Impl *p = (Impl *)::operator new(0xc);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PRCDownloadingContent *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x004ABBC0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004ABCC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x004ABCE0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCOffer *> > Impl;
    Impl *p = (Impl *)::operator new(0xc);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PRCOffer *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x004ABDE0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>,
                                                 SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004AC6B0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup>::Attribute(
    ECBase::ECDynArray<int> const &value)
    : InternalStorage<ECBase::ECDynArray<int> >(value)
{
}

// FUNCTION: 0x004AC730
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup>::
    Attribute(ECBase::ECDynArray<ECBase::ECString> const &value)
    : InternalStorage<ECBase::ECDynArray<ECBase::ECString> >(value)
{
}

// FUNCTION: 0x004AC7B0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup>::Set(
    const ECBase::ECDynArray<ECBase::ECString> &value)
{
    if (this->value != value)
    {
        this->value = value;
        // the observers through Observable's slot 3 (NotifyObservers), called by
        // member pointer: the vcall thunk 0x00868040
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x004AC900
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PRCInstalledContent *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<PRCInstalledContent *> const &value)
    : InternalStorage<ECBase::ECDynArray<PRCInstalledContent *> >(value)
{
}

// FUNCTION: 0x004AC980
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PRCDownloadingContent *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<PRCDownloadingContent *> const &value)
    : InternalStorage<ECBase::ECDynArray<PRCDownloadingContent *> >(value)
{
}

template <>
int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                         SmartData::ObserverNotification>::GetMemberCount();

template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetMemberName(unsigned int key);

template <>
unsigned int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *);

template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int);

template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::SetFromAttribute(void *other);

template <>
double SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                            SmartData::ObserverNotification>::GetNumber();

template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification> *
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::Set(
    float value);

template <>
float SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::Get() const throw();

template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                     SmartData::ObserverNotification>::~Attribute();

template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                     SmartData::ObserverNotification>::Attribute(const float &) throw();

template <> bool SmartData::Attribute<bool>::SetFromAttribute(void *other);

template <> double SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetNumber();

template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup> *SmartData::Attribute<bool, SmartData::NoMemberLookup>::Set(
    bool value);

template <> SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::~Attribute();

template <>
SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::Attribute(unsigned char const &value) throw();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> const &value);

template <>
int SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                         SmartData::IndexedPointerMemberLookup>::GetMemberCount();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::Attribute(const Attribute &other);

template <> SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw();

template <>
SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw();

template <> SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int id);

template <>
void *SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::FindMember(
    unsigned int key);

template <>
SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other) throw();

template <>
void *SmartData::IndexedPointerMemberLookup<FilteredGroupedItemView *>::GetMemberName(FilteredGroupedItemView *,
                                                                                      unsigned int index);

template <>
int SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetMemberCount();

template <>
bool SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::HasMember(
    unsigned int key);

template <> SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::Recipe *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::Ingredient *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Attribute(const Attribute &other);

template <> ObjectIDAttribute::Attribute(const Attribute &other) throw();

template <> void *CreatureAttribute::GetOwner();

template <> int SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberCount();

template <> unsigned int SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberId(void *name);

template <> SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup>::~Attribute();

template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::SetFromText(
    void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ArmyInfo *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw();

template <>
SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw();

template <> void SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::SetFromText(void *text);

template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ConversationRecord *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PlotTip *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCObject *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CodexGroup *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PlotGroup *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<JournalEntry *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ConversationLine *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CodexEntry *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ChanterEntry *> const &value);

template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                         SmartData::IndexedMemberLookup>::GetMemberCount();

template <>
bool SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::HasMember(unsigned int key);

template <> void *SmartData::Attribute<SmartData::TlkArray, SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key);

template <>
bool SmartData::operator==(const SmartData::Attribute<TlkString> &a, const SmartData::Attribute<TlkString> &b);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCObject *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup> &SmartData::Attribute<
    TlkString, SmartData::NoMemberLookup>::operator=(const Attribute &other);

template <> TlkAttribute::Attribute(const Attribute &other);

template <> SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::Attribute(ChanterBoard *const &value) throw();

template <> SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::Attribute(JournalEntry *const &value) throw();

template <> bool SmartData::Attribute<short, SmartData::NoMemberLookup>::SetFromAttribute(void *other);

template <> double SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::GetNumber();

template <> SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::~Attribute();

template <>
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::Attribute(unsigned short const &value) throw();

template <>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<SaveFileInfo *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<HeroInfo *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::GetTextInto(void *out);

template <> void ShortAttributeArray::SetFromText(void *text);

template <> ShortAttributeArray *ShortAttributeArray::Set(const ECBase::ECDynArray<ShortAttribute> &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> > const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<EffectGUIInfo *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ClassRank *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCreatureAttribute *> const &value);

template <> void *SmartData::Attribute<SmartData::ShortArray, SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <> void *ShortAttributeArray::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
bool SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>::HasMember(
    unsigned int key);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::AddMember(unsigned int key, void *value);

template <> SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id);

template <> SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id);

template <> SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::SetMemberName(void *name,
                                                                                            unsigned int key);

template <>
void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::RemoveMember(unsigned int key);

template <> SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::FindMember(unsigned int token);

template <> SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup>::Attribute(PartyTactics *const &value) throw();

template <>
SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::Attribute(Inventory *const &value) throw();

template <> int SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::GetMemberCount();

template <>
SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::Attribute(Equipment *const &value) throw();

template <> bool IntAttribute::SetFromAttribute(void *other);

template <>
SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup>::Attribute(
    CCCreatureStats *const &value) throw();

template <> void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetOwner();

template <> int SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetMemberCount();

template <> bool AbilityInstanceAttribute::HasMember(unsigned int key);

template <>
SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup>::Attribute(
    PortraitProperties *const &value) throw();

template <> SmartData::Attribute<short, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw();

template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                     SmartData::ObserverNotification>::~Attribute();

template <> ECBase::ECString ExternalStringAttribute::GetText();

template <> void *ExternalStringAttribute::GetTextInto(void *out);

template <> ExternalStringAttribute *ExternalStringAttribute::Set(const ECBase::ECString &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<Tutorial *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<Response *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw();

template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCCreature *> const &value);

template <> BoolAttributeArray *BoolAttributeArray::Set(const ECBase::ECDynArray<BoolAttribute> &value);

template <>
void SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PartyMemberApproval *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PartyPickerEntry *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::Attribute(
    ECBase::ECDynArray<unsigned int> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::FindMember(
    unsigned int token);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::FindMember(unsigned int token);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::~Attribute();

template <> void CreatureAttribute::AddMember(unsigned int id, void *member);

template <> SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::FindMember(unsigned int token);

template <> void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::CreateMemberIterator();

template <> bool CreatureAttribute::HasMember(unsigned int key);

template <>
SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(CCCreature *const &value) throw();

template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup> *SmartData::
    Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup>::Set(
        const ECBase::ECDynArray<AbilityInstanceAttribute> &newArray);

template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<AbilityGUIInfo *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<AbilityInstance *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(
        ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > const &value);

template <> void *SmartData::Attribute<IntArray, SmartData::IndexedMemberLookup>::FindMember(unsigned int token);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                           SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw();

template <>
SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<Alert *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>::Attribute(
    const Attribute &other) throw();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                     SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>::Attribute(
    GUI::GUICommunityFeatures::GUIAchievementInfo *const &value) throw();

template <>
SmartData::Attribute<int, SmartData::NoMemberLookup> &SmartData::Attribute<int, SmartData::NoMemberLookup>::operator+=(
    int amount);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUIISOEntry *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::HighlightInfo *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> void *ObjectIDAttribute::GetOwner();

template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::CreateMemberIterator();

template <> int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberCount();

template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberName(unsigned int key);

template <> unsigned int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberId(void *name);

template <> void SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::SetMemberName(void *name, unsigned int key);

template <> void SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::RemoveMember(unsigned int key);

template <> void ObjectIDAttribute::AddMember(unsigned int id, void *member);

template <> bool ObjectIDAttribute::HasMember(unsigned int key);

template <> ObjectIDAttribute::~Attribute();

template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::FindMember(unsigned int token);

template <> SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::Attribute(const unsigned int &value) throw();

template <>
unsigned int SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetMemberId(void *name);

template <> SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::Attribute(GUI::DragData *const &value) throw();

template <> void *SmartData::Attribute<float, SmartData::NoMemberLookup>::GetTextInto(void *out);

template <> void SmartData::Attribute<float, SmartData::NoMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Attribute(const Attribute &other);

template <> SmartData::Attribute<float, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw();

template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text);

template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > const &value);

template <>
bool SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::HasMember(unsigned int index);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index);

template <> void *SmartData::Attribute<SmartData::StringArray, SmartData::IndexedMemberLookup>::CreateMemberIterator();

template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                         SmartData::IndexedMemberLookup>::GetMemberCount();

template <>
bool SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::HasMember(unsigned int index);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup> *SmartData::Attribute<
    TlkString, SmartData::NoMemberLookup>::Set(const LocString &value);

template <> SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::GetTextInto(void *out);

template <> void SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::SetFromText(void *text);

template <> TlkAttribute::Attribute(const LocString &value);

template <> SmartData::Attribute<float, SmartData::NoMemberLookup>::~Attribute();

template <> bool SmartData::Attribute<float, SmartData::NoMemberLookup>::SetFromAttribute(void *other);

template <> double SmartData::Attribute<float, SmartData::NoMemberLookup>::GetNumber();

template <>
SmartData::Attribute<float, SmartData::NoMemberLookup> *SmartData::Attribute<float, SmartData::NoMemberLookup>::Set(
    float value);

template <> SmartData::Attribute<float, SmartData::NoMemberLookup>::Attribute(float const &value) throw();

template <>
SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ModuleInfo *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<void *>, SmartData::IndexedPointerMemberLookup>::FindMember(
    unsigned int index);

template <> SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::~Attribute();

template <>
SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::Attribute(unsigned int const &value) throw();

template <> SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::Attribute(
    SmartData::SmartObject *const &value) throw();

template <>
ECBase::ECString *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage>::Get()
    const;

template <>
SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PRCOffer *> const &value);

// the exe folds this body with 0x00735AE0
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    getter->Call();
    return 0;
}

// the exe folds this body with 0x00735AE0
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    getter->Call();
    return 0;
}

template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                     SmartData::ObserverNotification>::Attribute(const ECBase::ECString &);

template <>
void *SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id);

template <> SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id);

template <> SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id);

template <> SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::FindMember(unsigned int index);

template <> SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::Attribute(Money *const &value) throw();

template <>
SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::Attribute(PlotItems *const &value) throw();

template <>
bool SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::HasMember(unsigned int index);

template <> void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::Attribute(Backpack *const &value) throw();

template <>
ECBase::ECString SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                      SmartData::ObserverNotification>::GetText();

template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetTextInto(void *out);

template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::SetFromText(void *text);

template <> void *SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetTextInto(void *out);

template <> void SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::AppearanceSlider<float> *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::AppearanceSliderGroup *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

// Folded with Attribute(const ECBase::ECString &) at 0x007510E0 by ICF.
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                 SmartData::ExternalStorage,
                                                 SmartData::ObserverNotification>::Attribute(const Attribute &)
{
}

template <>
SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<MapTravelPoint *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<MapLocation *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
void SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::SetMemberName(void *name, unsigned int key);

template <> void SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::RemoveMember(unsigned int key);

template <> void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberName(unsigned int key);

template <> SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCWayPoint *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key);

template <> SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other);

template <> void FloatAttributeArray::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> const &value);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value);

template <> FloatAttributeArray::Attribute(const T &value);

template <> FloatAttributeArray::Attribute(const Attribute &other);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute();

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PartyTacticEntry *> const &value);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute();

template <> void UnsignedAttributeArray::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value);

template <> UnsignedAttributeArray::Attribute(const T &value);

template <> UnsignedAttributeArray::Attribute(const Attribute &other);

template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                         SmartData::IndexedMemberLookup>::GetMemberCount();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key);

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute();

template <>
void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetMemberName(unsigned int index);

template <> SmartData::Attribute<Ability *, SmartData::PointerMemberLookup>::~Attribute();

template <> void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::CreateMemberIterator();

template <>
SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other) throw();

template <> ECBase::ECString TlkAttribute::GetText();

// From src/Data/0x004ACA00_SmartData_Attribute_Set.cpp
// FUNCTION: 0x004ACA00
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup> *SmartData::
    Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup>::Set(const ECBase::ECDynArray<int> &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x004ACA40
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PRCOffer *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<PRCOffer *> const &value)
    : InternalStorage<ECBase::ECDynArray<PRCOffer *> >(value)
{
}

// FUNCTION: 0x004AF620
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<PRCDownloadingContent *> >(other.value)
{
}

// FUNCTION: 0x004AF6A0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PRCOffer *> >(other.value)
{
}

// FUNCTION: 0x0053CC40
template <>
inline __declspec(noinline) ECBase::ECString *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                                   SmartData::ExternalStorage>::Get() const
{
    return value;
}

template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup> *SmartData::
    Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::Set(
        const ECBase::ECDynArray<GUI::HighlightInfo *> &value);

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<unsigned char, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<unsigned short, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                       SmartData::ExternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// The member table's slots the exe shares with other identical functions (0x004137C0, 0x007268D0, 0x0083A430,
// 0x0096BDF0, 0x006EF100).
typedef SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup> AttributeTable;

int AttributeTable::GetMemberCount()
{
    return (int)value.size();
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<unsigned char, SmartData::NoMemberLookup,
                                                     SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<unsigned short, SmartData::NoMemberLookup,
                                                     SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup,
                                                     SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                                                     SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup,
                                                     SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                                                     SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                                     SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                     SmartData::ExternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                     SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) int SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                     SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::AppearanceSlider<float> *>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// FUNCTION: 0x005C5FA0 std::vector<SmartData::TokenPath>::size
template std::vector<SmartData::TokenPath>::size_type std::vector<SmartData::TokenPath>::size() const;

// FUNCTION: 0x005C6250
template <>
inline __declspec(noinline) SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::Attribute(
    SmartData::SmartObject *const &value) throw()
    : InternalStorage<SmartData::SmartObject *>(value)
{
}

// FUNCTION: 0x005C6280 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::GetTypeTag

// FUNCTION: 0x005C62A0
template <>
inline __declspec(noinline) SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005D62F0
template <>
inline __declspec(noinline) SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::Attribute(
    unsigned int const &value) throw()
    : InternalStorage<unsigned int>(value)
{
}

// FUNCTION: 0x005D6330
template <> inline __declspec(noinline) SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005D83A0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005D8530
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<void *>, SmartData::IndexedPointerMemberLookup>::FindMember(unsigned int index)
{
    ECBase::ECDynArray<void *> *arr = GetValueAddress();
    if (index < arr->InlineSize())
    {
        void *&element = (*arr)[index];
        if (element != 0)
        {
            return (void *)((char *)element + 0x1c);
        }
        return (void *)0;
    }
    return (void *)&SmartData::g_nullAttribute;
}

// FUNCTION: 0x005D8E80
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ModuleInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<ModuleInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<ModuleInfo *> >(value)
{
}

// FUNCTION: 0x005D9540
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<ModuleInfo *> >(other.value)
{
}

// FUNCTION: 0x005DDB90
template <>
inline __declspec(noinline) SmartData::Attribute<float, SmartData::NoMemberLookup>::Attribute(
    float const &value) throw()
    : InternalStorage<float>(value)
{
}

// FUNCTION: 0x005DDBC0
template <>
inline __declspec(noinline) SmartData::Attribute<float, SmartData::NoMemberLookup> *SmartData::Attribute<
    float, SmartData::NoMemberLookup>::Set(float value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x005DDC00
template <> inline __declspec(noinline) double SmartData::Attribute<float, SmartData::NoMemberLookup>::GetNumber()
{
    return Get();
}

// FUNCTION: 0x005DDC10
template <>
inline __declspec(noinline) bool SmartData::Attribute<float, SmartData::NoMemberLookup>::SetFromAttribute(void *other)
{
    Attribute *source = (Attribute *)other;
    int *tag = source->GetTypeTag();
    if (GetTypeTag() == tag)
    {
        Set(source->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x005DDC70
template <> inline __declspec(noinline) SmartData::Attribute<float, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005DDCD0
template <>
inline __declspec(noinline) TlkAttribute::Attribute(const LocString &value)
    : InternalStorage<TlkString>(static_cast<const TlkString &>(value))
{
}

// FUNCTION: 0x005DDD70
template <>
inline __declspec(noinline) void SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    LocString local(*GetValueAddress());
    local.SetText(*static_cast<const ECBase::ECString *>(text));
    Set(local);
}

// FUNCTION: 0x005DDE30
template <>
inline __declspec(noinline) void *SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    LocString *loc = (LocString *)this->GetValueAddress();
    void *text = loc->GetText();
    ((ECBase::ECString *)out)->operator=(*(ECBase::ECString *)text);
    return out;
}

// FUNCTION: 0x005DDE50
template <> inline __declspec(noinline) ECBase::ECString TlkAttribute::GetText()
{
    ECBase::ECString result;
    result = *GetValueAddress()->GetText();
    return result;
}

// FUNCTION: 0x005DDEF0
template <> inline __declspec(noinline) SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005DDF60
template <>
inline __declspec(noinline) SmartData::Attribute<TlkString, SmartData::NoMemberLookup> *SmartData::Attribute<
    TlkString, SmartData::NoMemberLookup>::Set(const LocString &value)
{
    if (this->value != value)
    {
        value.CopyTo(&this->value);
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x005DFDC0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005DFEC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index)
{
    return IndexedMemberLookup<ECBase::ECDynArray<
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > >::GetMemberName(GetValueAddress(), index);
}

// FUNCTION: 0x005DFFB0
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::HasMember(unsigned int index)
{
    T *array = GetValueAddress();
    const T::value_type *first = array->RawFirst();
    unsigned int count;
    if (first == 0)
    {
        count = 0;
    }
    else
    {
        count = static_cast<unsigned int>(array->RawLast() - first);
    }
    return index < count;
}

// FUNCTION: 0x005DFFF0
template <>
inline __declspec(noinline) int SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberCount()
{
    return this->value.InlineSize();
}

// FUNCTION: 0x005E0010
template <>
inline __declspec(noinline) void *SmartData::Attribute<SmartData::StringArray,
                                                       SmartData::IndexedMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::StringArray> Impl;
    Impl *p = (Impl *)::operator new(0xc);
    if (p != 0)
    {
        p->Impl::ArrayMemberIteratorImpl();
        p->container = (SmartData::StringArray *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x005E06E0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index)
{
    return IndexedMemberLookup<
        ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > >::GetMemberName(GetValueAddress(),
                                                                                                   index);
}

// FUNCTION: 0x005E0730
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::IntArray> Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->container = (SmartData::IntArray *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x005E0760
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::HasMember(unsigned int index)
{
    int *p = (int *)this->GetValueAddress();
    return index < (p[1] == 0 ? 0u : (unsigned int)((p[2] - p[1]) >> 4));
}

// FUNCTION: 0x005E3800
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x005E3940
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x005E3E60
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >, SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x005E4020
template <>
inline
    __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                                              SmartData::IndexedMemberLookup> *
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                         SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x005E4060
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, &values);
    Set(values);
}

// FUNCTION: 0x005E4C10
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, &values);
    Set(values);
}

// FUNCTION: 0x005E5350
template <>
inline __declspec(noinline) SmartData::Attribute<float, SmartData::NoMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<float>(other.value)
{
}

// FUNCTION: 0x005E5A20
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > >(
          other.value)
{
}

// FUNCTION: 0x005E5BA0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > >(other.value)
{
}

// FUNCTION: 0x005E60A0
template <>
inline __declspec(noinline) void SmartData::Attribute<float, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    float value = Get();
    String::ToFloat(*static_cast<const ECBase::ECString *>(text), &value);
    Set(value);
}

// FUNCTION: 0x005E60E0
template <>
inline __declspec(noinline) void *SmartData::Attribute<float, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    float f = Get();
    String::FromFloat(&f, static_cast<ECBase::ECString *>(out));
    return out;
}

// FUNCTION: 0x0060C020
template <>
inline __declspec(noinline) SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::Attribute(
    GUI::DragData *const &value) throw()
    : InternalStorage<GUI::DragData *>(value)
{
}

// FUNCTION: 0x0060C060
template <>
inline __declspec(noinline) SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0060C0C0
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<AbilityInstance *,
                                                              SmartData::PointerMemberLookup>::GetMemberId(void *name)
{
    AbilityInstance *ability = Get();
    if (ability != 0)
    {
        return static_cast<SmartData::IAttribute &>(*ability).GetMemberId(name);
    }
    return 0;
}

// FUNCTION: 0x0060C110
template <>
inline __declspec(noinline) SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::Attribute(
    const unsigned int &value) throw()
    : InternalStorage<unsigned int>(value)
{
}

// FUNCTION: 0x0060C150
template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::FindMember(unsigned int token)
{
    CCObject *object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0)
    {
        return static_cast<SmartData::IAttribute &>(*object).CallVirtualSlot0(token);
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x0060C180
template <> inline __declspec(noinline) ObjectIDAttribute::~Attribute()
{
}

// FUNCTION: 0x0060C1E0
template <> bool ObjectIDAttribute::HasMember(unsigned int key)
{
    unsigned int id = Get();
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
        return static_cast<IAttribute *>(object)->HasMember(key);
    return false;
}

// FUNCTION: 0x0060C210
template <> void ObjectIDAttribute::AddMember(unsigned int id, void *member)
{
    CCObject *object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0)
    {
        static_cast<SmartObject *>(object)->AddMember(id, static_cast<void *const volatile &>(member));
    }
    NotifyObservers();
}

// FUNCTION: 0x0060C250
template <> void SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::RemoveMember(unsigned int key)
{
    CCObject *object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0)
    {
        static_cast<SmartData::SmartObject *>(object)->RemoveMember(static_cast<const volatile unsigned int &>(key));
    }
    NotifyObservers();
}

// From src/Data/0x0060C290_SmartData_Attribute_SetMemberName.cpp
// FUNCTION: 0x0060C290
template <> void SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::SetMemberName(void *name, unsigned int key)
{
    unsigned int id = *GetValueAddress();
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object)
    {
        SmartData::SmartObject *members = object;
        members->SetMemberName(name, key);
    }
}

// FUNCTION: 0x0060C2C0
template <> unsigned int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberId(void *name)
{
    CCObject *object = g_clientExoApp->GetObjectById(Get());
    if (object != 0)
    {
        SmartData::SmartObject *members = object;
        return members->GetMemberId(name);
    }
    return 0;
}

// FUNCTION: 0x0060C2F0
template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberName(unsigned int key)
{
    CCObject *object = g_clientExoApp->GetObjectById(Get());
    if (object != 0)
    {
        SmartData::SmartObject *members = object;
        return members->GetMemberName(key);
    }
    return &g_emptyString;
}

// FUNCTION: 0x0060C320
template <> int SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::GetMemberCount()
{
    unsigned int id = this->value;
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        SmartData::SmartObject *members = object;
        return members->GetMemberCount();
    }
    return 0;
}

// FUNCTION: 0x0060C340
template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::CreateMemberIterator()
{
    unsigned int id = this->value;
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        return object->CreateMemberIterator();
    }
    return 0;
}

// FUNCTION: 0x0060C360
template <> void *ObjectIDAttribute::GetOwner()
{
    unsigned int id = value;
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        return static_cast<IAttribute *>(object)->GetOwner();
    }
    return 0;
}

// FUNCTION: 0x0060FC50
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0060FD50
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0060FD70
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    return MakeIterator((unsigned char *)this + 0xc);
}

// FUNCTION: 0x00610100
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::HighlightInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::HighlightInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::HighlightInfo *> >(value)
{
}

// FUNCTION: 0x0061C110
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0061C210
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUIISOEntry *> >::GetMemberName(GetValueAddress(),
                                                                                                    key);
}

// FUNCTION: 0x0061C230
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> > *iterator =
        new ((ECBase::ECDynArray<GUIISOEntry *> *)((char *)this + 0xc))
            PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry *> >;
    if (iterator)
    {
        iterator->index = 0;
    }
    return iterator;
}

// FUNCTION: 0x0061C440
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUIISOEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUIISOEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUIISOEntry *> >(value)
{
}

// FUNCTION: 0x0061CB60
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUIISOEntry *> >(other.value)
{
}

// FUNCTION: 0x00621ED0
template <>
inline __declspec(noinline) SmartData::Attribute<int, SmartData::NoMemberLookup> &SmartData::Attribute<
    int, SmartData::NoMemberLookup>::operator+=(int amount)
{
    Set(Get() + amount);
    return *this;
}

// FUNCTION: 0x00621F20
template <>
inline __declspec(noinline) SmartData::Attribute<
    GUI::GUICommunityFeatures::GUIAchievementInfo *,
    SmartData::PointerMemberLookup>::Attribute(GUI::GUICommunityFeatures::GUIAchievementInfo *const &value) throw()
    : InternalStorage<GUI::GUICommunityFeatures::GUIAchievementInfo *>(value)
{
}

// FUNCTION: 0x00621F60
template <>
inline __declspec(noinline) SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,
                                                 SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00624970
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00624A70
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int
                                                                                                            key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00624A90
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> > *p =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> > *)::operator new(12);
    if (p != 0)
    {
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >;
        p->view = (ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x00624B20
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00624C20
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<
        ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00624C40
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    void *p = ::operator new(0xc);
    if (p != 0)
    {
        ((SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> > *)
             p)
            ->view = (ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> *)((char *)this + 0xc);
        SmartData::PointerArrayMemberIteratorImpl<
            ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> > *iterator = new (p)
            SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x00624D00
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::GUIScreenshotInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >(value)
{
}

// FUNCTION: 0x00624D80
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                                 SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >(value)
{
}

// FUNCTION: 0x00624FD0
template <>
inline __declspec(noinline) SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,
                                                 SmartData::PointerMemberLookup>::Attribute(const Attribute
                                                                                                &other) throw()
    : InternalStorage<GUI::GUICommunityFeatures::GUIAchievementInfo *>(other.value)
{
}

// FUNCTION: 0x00625000
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >(other.value)
{
}

// FUNCTION: 0x00625080
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >(other.value)
{
}

// FUNCTION: 0x006287C0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<Alert *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006288C0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00628920
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<Alert *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> > *iterator =
        static_cast<SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> > *>(operator new(
            sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> >)));
    if (iterator)
    {
        iterator->view = &value;
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x00628A90
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<Alert *> const &value)
    : InternalStorage<ECBase::ECDynArray<Alert *> >(value)
{
}

// FUNCTION: 0x0062A120
template <>
inline __declspec(noinline) SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<AbilityInstance *>(other.value)
{
}

// FUNCTION: 0x0062B630
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062B730
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0062B790
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance *> > *p =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance *> > *)::operator new(0xc);
    if (p != 0)
    {
        p->view = (ECBase::ECDynArray<AbilityInstance *> *)((char *)this + 0xc);
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance *> >;
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x0062B7C0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062B8C0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0062B8E0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityGUIInfo *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<AbilityGUIInfo *> *)((char *)this + 0x0c);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x0062B9E0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062BB40
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index)
{
    return this->SmartData::IndexedMemberLookup<ECBase::ECDynArray<
        SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > >::GetMemberName(GetValueAddress(),
                                                                                                   index);
}

// FUNCTION: 0x0062BB60
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
    SmartData::IndexedMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::AbilityArray> Iterator;
    Iterator *iterator = (Iterator *)operator new(sizeof(Iterator));
    if (iterator)
    {
        iterator->container = (SmartData::AbilityArray *)((char *)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x0062BBC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<IntArray, SmartData::IndexedMemberLookup>::FindMember(
    unsigned int token)
{
    IntArray *array = GetValueAddress();
    if (array->InlineSize() > token)
    {
        return &(*array)[token];
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x0062D060
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
    SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > >(
          value)
{
}

// FUNCTION: 0x0062D1A0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<AbilityInstance *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<AbilityInstance *> const &value)
    : InternalStorage<ECBase::ECDynArray<AbilityInstance *> >(value)
{
}

// FUNCTION: 0x0062D220
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<AbilityGUIInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<AbilityGUIInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<AbilityGUIInfo *> >(value)
{
}

// FUNCTION: 0x0062D310
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>,
                                                 SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup>::Set(
    const ECBase::ECDynArray<AbilityInstanceAttribute> &newArray)
{
    if (this->value != newArray)
    {
        this->value = newArray;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x0062E3D0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
    SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T local(*GetValueAddress());
    ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x0062F590
template <>
inline __declspec(noinline) SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(
    CCCreature *const &value) throw()
    : InternalStorage<CCCreature *>(value)
{
}

// FUNCTION: 0x0062F5C0
template <> inline __declspec(noinline) bool CreatureAttribute::HasMember(unsigned int key)
{
    CCCreature *creature = Get();
    if (creature != 0)
    {
        return static_cast<IAttribute *>(creature)->HasMember(key);
    }
    return false;
}

// FUNCTION: 0x0062F5E0
template <>
inline __declspec(noinline) void *SmartData::Attribute<CCCreature *,
                                                       SmartData::PointerMemberLookup>::CreateMemberIterator()
{
    CCCreature *creature = this->value;
    if (creature != 0)
    {
        return static_cast<SmartData::SmartObject *>(creature)->CreateMemberIterator();
    }
    return 0;
}

// FUNCTION: 0x0062F740
template <>
inline __declspec(noinline) void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::FindMember(
    unsigned int token)
{
    CCCreature **p = GetValueAddress();
    if (*p != 0)
    {
        return static_cast<SmartData::IAttribute *>(*p)->CallVirtualSlot0(token);
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x0062F760
template <> inline __declspec(noinline) SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062F7C0
template <> inline __declspec(noinline) void CreatureAttribute::AddMember(unsigned int id, void *member)
{
    CCCreature *creature = *GetValueAddress();
    if (creature != 0)
    {
        SmartObject *members = creature;
        members->AddMember(id, static_cast<void *const volatile &>(member));
    }
    NotifyObservers();
}

// FUNCTION: 0x00631910
template <>
inline
    __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00631A10
template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::GetMemberName(unsigned int key)
{
    return this->ObjectIDArrayMemberLookup<ECBase::ECDynArray<unsigned int> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00631A30
template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::CreateMemberIterator()
{
    void *mem = ::operator new(12);
    if (mem != 0)
    {
        return new (mem) ObjectIDArrayIteratorImpl((ECBase::ECDynArray<unsigned int> *)((char *)this + 0xc));
    }
    return 0;
}

// FUNCTION: 0x00631AB0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::FindMember(unsigned int token)
{
    ECBase::ECDynArray<unsigned int> *array = GetValueAddress();
    if (token < array->InlineSize())
    {
        CCObject *obj = g_clientExoApp->GetObjectById((*array)[token]);
        if (obj)
        {
            return (char *)obj + 0x34;
        }
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x00631B30
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00631C30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature *> >::GetMemberName(GetValueAddress(),
                                                                                                   key);
}

// FUNCTION: 0x00631CC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::FindMember(unsigned int token)
{
    ECBase::ECDynArray<CCCreature *> *arr = GetValueAddress();
    if (token < arr->size())
    {
        CCCreature *&element = (*arr)[token];
        if (element != 0)
        {
            return (void *)((char *)element + 0x34);
        }
        return (void *)0;
    }
    return (void *)&SmartData::g_nullAttribute;
}

// FUNCTION: 0x006322E0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006323E0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00632470
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00632570
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PartyMemberApproval *> >::GetMemberName(GetValueAddress(),
                                                                                                 key);
}

// FUNCTION: 0x00633450
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006334D0 SmartData::operator==<bool>
template bool SmartData::operator==(const SmartData::Attribute<bool> &, const SmartData::Attribute<bool> &);

// FUNCTION: 0x00633570
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key)
{
    return this->SmartData::IndexedMemberLookup<
        ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > >::GetMemberName(GetValueAddress(),
                                                                                                    key);
}

// FUNCTION: 0x00633590
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::BoolArray> Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->container = &value;
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x00635000
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::
    Attribute(ECBase::ECDynArray<unsigned int> const &value)
    : InternalStorage<ECBase::ECDynArray<unsigned int> >(value)
{
}

// FUNCTION: 0x00635080
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >, SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x006351C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PartyPickerEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<PartyPickerEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<PartyPickerEntry *> >(value)
{
}

// FUNCTION: 0x00635240
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PartyMemberApproval *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<PartyMemberApproval *> const &value)
    : InternalStorage<ECBase::ECDynArray<PartyMemberApproval *> >(value)
{
}

// FUNCTION: 0x006354E0
template <>
void SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::SetFromText(void *text)
{
    ECBase::ECDynArray<unsigned int> local(*GetValueAddress());
    SmartData::ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x00635560
template <>
inline __declspec(noinline) BoolAttributeArray *BoolAttributeArray::Set(const ECBase::ECDynArray<BoolAttribute> &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x006367D0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CCCreature *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CCCreature *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCCreature *> >(value)
{
}

// FUNCTION: 0x00636850
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T local(*GetValueAddress());
    ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x00689AD0
template <>
inline __declspec(noinline) SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<unsigned int>(other.value)
{
}

// FUNCTION: 0x0068ECC0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<Response *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0068EDC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Response *> >::GetMemberName(GetValueAddress(),
                                                                                                 key);
}

// FUNCTION: 0x0068F950
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<Response *> >(other.value)
{
}

// FUNCTION: 0x0068F9D0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<Response *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<Response *> const &value)
    : InternalStorage<ECBase::ECDynArray<Response *> >(value)
{
}

// FUNCTION: 0x00693720
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00693820
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial *> >::GetMemberName(GetValueAddress(),
                                                                                                 key);
}

// FUNCTION: 0x00693960
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<Tutorial *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<Tutorial *> const &value)
    : InternalStorage<ECBase::ECDynArray<Tutorial *> >(value)
{
}

// FUNCTION: 0x00693C90
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<Tutorial *> >(other.value)
{
}

// FUNCTION: 0x00696730
template <>
inline __declspec(noinline) ExternalStringAttribute *ExternalStringAttribute::Set(const ECBase::ECString &value)
{
    if (this->value->operator!=((ECBase::ECString *)&value))
    {
        *this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x00696800
template <> inline __declspec(noinline) void *ExternalStringAttribute::GetTextInto(void *out)
{
    *(ECBase::ECString *)out = *Get();
    return out;
}

// FUNCTION: 0x00696820
template <> inline __declspec(noinline) ECBase::ECString ExternalStringAttribute::GetText()
{
    ECBase::ECString result;
    result = *Get();
    return result;
}

// FUNCTION: 0x00696950
template <>
inline
    __declspec(noinline) SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                              SmartData::ObserverNotification>::~Attribute()
{
}

// FUNCTION: 0x0069FB40
template <>
inline __declspec(noinline) SmartData::Attribute<short, SmartData::NoMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<short>(other.value)
{
}

// FUNCTION: 0x006A4520
template <>
inline __declspec(noinline) SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup>::Attribute(
    PortraitProperties *const &value) throw()
    : InternalStorage<PortraitProperties *>(value)
{
}

// FUNCTION: 0x006A4550
template <> inline __declspec(noinline) bool AbilityInstanceAttribute::HasMember(unsigned int key)
{
    AbilityInstance *ability = Get();
    if (ability != 0)
        return static_cast<IAttribute *>(ability)->HasMember(key);
    return false;
}

// FUNCTION: 0x006A4570
template <>
inline __declspec(noinline) int SmartData::Attribute<AbilityInstance *,
                                                     SmartData::PointerMemberLookup>::GetMemberCount()
{
    AbilityInstance *p = this->value;
    if (p != 0)
        return p->GetMemberCount();
    return 0;
}

// FUNCTION: 0x006A4590
template <>
inline __declspec(noinline) void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetOwner()
{
    AbilityInstance *o = this->value;
    if (o != 0)
    {
        return o->GetOwner();
    }
    return 0;
}

// FUNCTION: 0x006A45C0
template <>
inline __declspec(noinline) SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup>::Attribute(
    CCCreatureStats *const &value) throw()
    : InternalStorage<CCCreatureStats *>(value)
{
}

// FUNCTION: 0x006A45F0
template <> inline __declspec(noinline) bool IntAttribute::SetFromAttribute(void *other)
{
    IntAttribute *o = (IntAttribute *)other;
    int *a = o->GetTypeTag();
    int *b = this->GetTypeTag();
    if (b == a)
    {
        Set(o->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x006A4650
template <>
inline __declspec(noinline) SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::Attribute(
    Equipment *const &value) throw()
    : InternalStorage<Equipment *>(value)
{
}

// FUNCTION: 0x006A4680
template <>
inline __declspec(noinline) int SmartData::Attribute<Equipment *,
                                                     SmartData::IndexedPointerMemberLookup>::GetMemberCount()
{
    ItemLocation *location = value;
    if (location != 0)
    {
        return location->CountItems();
    }
    return 0;
}

// FUNCTION: 0x006A4720
template <>
inline __declspec(noinline) SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::Attribute(
    Inventory *const &value) throw()
    : InternalStorage<Inventory *>(value)
{
}

// FUNCTION: 0x006A47F0
template <>
inline __declspec(noinline) SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup>::Attribute(
    PartyTactics *const &value) throw()
    : InternalStorage<PartyTactics *>(value)
{
}

// FUNCTION: 0x006A48D0
template <>
inline __declspec(noinline) SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4990
template <>
inline __declspec(noinline) void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::FindMember(
    unsigned int token)
{
    AbilityInstance **p = GetValueAddress();
    if (*p != 0)
    {
        return static_cast<SmartData::IAttribute *>(*p)->CallVirtualSlot0(token);
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x006A49B0
template <>
inline __declspec(noinline) SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4A10
template <>
inline __declspec(noinline) void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::RemoveMember(
    unsigned int key)
{
    AbilityInstance **p = GetValueAddress();
    if (*p != 0)
    {
        (*p)->RemoveMember(key);
    }
    this->NotifyObservers();
}

// FUNCTION: 0x006A4A40
template <>
inline __declspec(noinline) void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::SetMemberName(
    void *name, unsigned int key)
{
    AbilityInstance **p = GetValueAddress();
    if (*p != 0)
    {
        (*p)->SetMemberName(name, key);
    }
}

// FUNCTION: 0x006A4A60
template <>
inline __declspec(noinline) SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4AC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    Equipment *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<Equipment *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x006A4AE0
template <>
inline __declspec(noinline) void *SmartData::Attribute<Equipment *,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    Equipment *v = this->value;
    if (v != 0)
    {
        void *p = ::operator new(0xc);
        if (p != 0)
        {
            PointerArrayMemberIteratorImpl<Equipment> *it = (PointerArrayMemberIteratorImpl<Equipment> *)p;
            new (it) PointerArrayMemberIteratorImpl<Equipment>;
            it->view = v;
            it->index = 0;
            return it;
        }
    }
    return 0;
}

// FUNCTION: 0x006A4B10
template <>
inline __declspec(noinline) SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4B70
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    Inventory *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<Inventory *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x006A4B90
template <>
inline __declspec(noinline) void *SmartData::Attribute<Inventory *,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    Inventory *owner = value;
    if (owner != 0)
    {
        SmartData::PointerArrayMemberIteratorImpl<Inventory> *result =
            static_cast<SmartData::PointerArrayMemberIteratorImpl<Inventory> *>(
                ::operator new(sizeof(SmartData::PointerArrayMemberIteratorImpl<Inventory>)));
        if (result != 0)
        {
            result->view = owner;
            new (result) SmartData::PointerArrayMemberIteratorImpl<Inventory>;
            result->index = 0;
            return result;
        }
        return 0;
    }
    return 0;
}

// FUNCTION: 0x006A4BC0
template <>
inline __declspec(noinline) SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4C20
template <>
inline __declspec(noinline) void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::AddMember(
    unsigned int key, void *value)
{
    AbilityInstance **p = GetValueAddress();
    if (*p != 0)
    {
        (*p)->AddMember(key, value);
    }
    this->NotifyObservers();
}

// FUNCTION: 0x006AED50
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006AEE50
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x006AEE70
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute *> > Iterator;
    Iterator *p = (Iterator *)::operator new(sizeof(Iterator));
    if (p)
    {
        p->view = (ECBase::ECDynArray<CCreatureAttribute *> *)((char *)this + 0xc);
        new (p) Iterator;
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006AEEE0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006AEFE0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank *> >::GetMemberName(GetValueAddress(),
                                                                                                  key);
}

// FUNCTION: 0x006AF000
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank *> > Iterator;
    Iterator *result = new ((ECBase::ECDynArray<ClassRank *> *)((char *)this + 0xc)) Iterator;
    if (result)
        result->index = 0;
    return result;
}

// FUNCTION: 0x006AF070
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>::HasMember(unsigned int key)
{
    T *array = GetValueAddress();
    T::value_type *first = array->RawFirst();
    const unsigned int count = first == 0 ? 0 : static_cast<unsigned int>(array->RawLast() - first);
    return key < count;
}

// FUNCTION: 0x006AF0A0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006AF1A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo *> >::GetMemberName(GetValueAddress(),
                                                                                                      key);
}

// FUNCTION: 0x006AF1C0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    void *p = ::operator new(0xc);
    if (p != 0)
    {
        SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> > *iterator =
            (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> > *)p;
        iterator->view = (ECBase::ECDynArray<EffectGUIInfo *> *)((char *)this + 0xc);
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo *> >;
        iterator->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006AFFE0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006B00E0
template <> inline __declspec(noinline) void *ShortAttributeArray::GetMemberName(unsigned int key)
{
    return SmartData::IndexedMemberLookup<ECBase::ECDynArray<ShortAttribute> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006B0100
template <>
inline __declspec(noinline) void *SmartData::Attribute<SmartData::ShortArray,
                                                       SmartData::IndexedMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::ShortArray> Iterator;
    Iterator *iterator = (Iterator *)::operator new(sizeof(Iterator));
    if (iterator != 0)
    {
        iterator->Iterator::ArrayMemberIteratorImpl();
        iterator->container = (SmartData::ShortArray *)((char *)this + 0xc);
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x006B3C80
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CCreatureAttribute *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CCreatureAttribute *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCreatureAttribute *> >(value)
{
}

// FUNCTION: 0x006B3D00
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ClassRank *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<ClassRank *> const &value)
    : InternalStorage<ECBase::ECDynArray<ClassRank *> >(value)
{
}

// FUNCTION: 0x006B3D80
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<EffectGUIInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<EffectGUIInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<EffectGUIInfo *> >(value)
{
}

// FUNCTION: 0x006B3E00
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >, SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x006B3F80
template <>
inline __declspec(noinline) ShortAttributeArray *ShortAttributeArray::Set(
    const ECBase::ECDynArray<ShortAttribute> &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x006B9D40
template <> inline __declspec(noinline) void ShortAttributeArray::SetFromText(void *text)
{
    ECBase::ECDynArray<ShortAttribute> tmp(*GetValueAddress());
    SmartData::ArrayFromText(text, &tmp);
    Set(tmp);
}

// FUNCTION: 0x006BFAE0
template <>
inline __declspec(noinline) void *SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::GetTextInto(
    void *out)
{
    ECBase::ECString::AssignInt((int)Get(), (ECBase::ECString *)out);
    return out;
}

// FUNCTION: 0x006CD7A0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006CD820 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::SetFromAttribute

// FUNCTION: 0x006CD8F0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<SaveFileInfo *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006CD910
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<SaveFileInfo *> > Impl;
    Impl *p = (Impl *)::operator new(sizeof(Impl));
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<SaveFileInfo *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006CDA00
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006CDB40
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<HeroInfo *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006CDB60
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    void *p = ::operator new(0xc);
    if (p != 0)
    {
        SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo *> > *iterator =
            (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo *> > *)p;
        iterator->view = (ECBase::ECDynArray<HeroInfo *> *)((char *)this + 0xc);
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo *> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x006CE8E0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<HeroInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<HeroInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<HeroInfo *> >(value)
{
}

// FUNCTION: 0x006CF390
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SaveFileInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<SaveFileInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<SaveFileInfo *> >(value)
{
}

// FUNCTION: 0x006D0430
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<HeroInfo *> >(other.value)
{
}

// FUNCTION: 0x006D04B0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<SaveFileInfo *> >(other.value)
{
}

// FUNCTION: 0x006EAFE0
template <>
inline __declspec(noinline) SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::Attribute(
    unsigned short const &value) throw()
    : InternalStorage<unsigned short>(value)
{
}

// FUNCTION: 0x006EB030
template <> inline __declspec(noinline) SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EB090
template <>
inline __declspec(noinline) double SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::GetNumber()
{
    return (double)Get();
}

// FUNCTION: 0x006EB0B0
template <>
inline __declspec(noinline) bool SmartData::Attribute<short, SmartData::NoMemberLookup>::SetFromAttribute(void *other)
{
    Attribute *source = (Attribute *)other;
    int *a = source->GetTypeTag();
    int *b = this->GetTypeTag();
    if (b == a)
    {
        Set(source->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x006EB100
template <>
inline __declspec(noinline) SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::Attribute(
    JournalEntry *const &value) throw()
    : InternalStorage<JournalEntry *>(value)
{
}

// FUNCTION: 0x006EB140
template <>
inline __declspec(noinline) SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EB1A0
template <>
inline __declspec(noinline) SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::Attribute(
    ChanterBoard *const &value) throw()
    : InternalStorage<ChanterBoard *>(value)
{
}

// FUNCTION: 0x006EB1D0 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::NotifyObservers

// FUNCTION: 0x006EB1F0
template <>
inline __declspec(noinline) SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EB390
template <>
inline __declspec(noinline) TlkAttribute::Attribute(const Attribute &other) : InternalStorage<TlkString>(other.value)
{
}

// FUNCTION: 0x006ED4B0
template <>
inline __declspec(noinline) SmartData::Attribute<TlkString, SmartData::NoMemberLookup> &SmartData::Attribute<
    TlkString, SmartData::NoMemberLookup>::operator=(const Attribute &other)
{
    const TlkString *value = &other ? &other.value : 0;
    value->CopyTo(&this->value);
    const ObserverNotification *notification = &other ? &other : 0;
    observers = notification->observers;
    return *this;
}

// FUNCTION: 0x006EEB80
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EEC80
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<JournalEntry *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EECA0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry *> > Impl;
    Impl *p = (Impl *)::operator new(0xc);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<JournalEntry *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EED10
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EEE10
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PlotGroup *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EEE30
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PlotGroup *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EEEA0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EEFA0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CodexGroup *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EEFC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup *> > Impl;
    Impl *p = (Impl *)::operator new(sizeof(Impl));
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<CodexGroup *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EF090
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EF1A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationRecord *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EF1C0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord *> > Impl;
    Impl *p = (Impl *)::operator new(0xc);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ConversationRecord *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EF6F0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EF7F0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ChanterEntry *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EF810
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ChanterEntry *> > Impl;
    Impl *p = (Impl *)::operator new(0xc);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ChanterEntry *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EF880
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EF980
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CodexEntry *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EF9A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexEntry *> > Iterator;
    Iterator *result = (Iterator *)::operator new(sizeof(Iterator));
    if (result)
    {
        result->view = (ECBase::ECDynArray<CodexEntry *> *)((char *)this + 0xc);
        Iterator *constructed = new (result) Iterator;
        constructed->index = 0;
        return constructed;
    }
    return 0;
}

// FUNCTION: 0x006EFA10
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EFB10
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationLine *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EFB30
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationLine *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ConversationLine *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006EFBA0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CCObject *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EFCA0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CCObject *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EFCC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<CCObject *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> > *p =
        new ((ECBase::ECDynArray<CCObject *> *)((char *)this + 0xc))
            SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject *> >;
    if (p)
        p->index = 0;
    return p;
}

// FUNCTION: 0x006EFD30
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EFE30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PlotTip *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EFE50
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PlotTip *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x006F0BD0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006F0C40
template <>
inline __declspec(noinline) bool SmartData::operator==(const SmartData::Attribute<TlkString> &a,
                                                       const SmartData::Attribute<TlkString> &b)
{
    return const_cast<TlkString &>(a.Get()) == const_cast<TlkString &>(b.Get());
}

// FUNCTION: 0x006F0D30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > >::
        GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006F0D50
template <>
inline __declspec(noinline) void *SmartData::Attribute<SmartData::TlkArray,
                                                       SmartData::IndexedMemberLookup>::CreateMemberIterator()
{
    void *p = ::operator new(12);
    if (p != 0)
    {
        ((ArrayMemberIteratorImpl<TlkArray> *)p)->container = (TlkArray *)((char *)this + 0x0c);
        ArrayMemberIteratorImpl<TlkArray> *iterator = new (p) ArrayMemberIteratorImpl<TlkArray>;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x006F0E10
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::HasMember(unsigned int key)
{
    T *array = GetValueAddress();
    T::value_type *first = array->RawFirst();
    const unsigned int count = first == 0 ? 0 : static_cast<unsigned int>(array->RawLast() - first);
    return key < count;
}

// FUNCTION: 0x006F0E50
template <>
inline __declspec(noinline) int SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberCount()
{
    T::value_type *first = value.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return static_cast<int>(value.RawLast() - first);
}

// FUNCTION: 0x006F15E0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ChanterEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<ChanterEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<ChanterEntry *> >(value)
{
}

// FUNCTION: 0x006F16D0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >, SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x006F1750
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >, SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x006F1790
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CodexEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CodexEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<CodexEntry *> >(value)
{
}

// FUNCTION: 0x006F1810
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ConversationLine *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<ConversationLine *> const &value)
    : InternalStorage<ECBase::ECDynArray<ConversationLine *> >(value)
{
}

// FUNCTION: 0x006F1890
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<JournalEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<JournalEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<JournalEntry *> >(value)
{
}

// FUNCTION: 0x006F1910
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PlotGroup *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<PlotGroup *> const &value)
    : InternalStorage<ECBase::ECDynArray<PlotGroup *> >(value)
{
}

// FUNCTION: 0x006F1990
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CodexGroup *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CodexGroup *> const &value)
    : InternalStorage<ECBase::ECDynArray<CodexGroup *> >(value)
{
}

// FUNCTION: 0x006F1A10
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CCObject *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CCObject *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCObject *> >(value)
{
}

// FUNCTION: 0x006F1A90
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<PlotTip *> const &value)
    : InternalStorage<ECBase::ECDynArray<PlotTip *> >(value)
{
}

// FUNCTION: 0x006F1B10
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ConversationRecord *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<ConversationRecord *> const &value)
    : InternalStorage<ECBase::ECDynArray<ConversationRecord *> >(value)
{
}

// FUNCTION: 0x006F39D0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T local(*GetValueAddress());
    ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x006F5C20
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::SetFromText(
    void *text)
{
    unsigned short value = Get();
    Convert::StringToUint16(*static_cast<const ECBase::ECString *>(text), &value);
    Set(value);
}

// FUNCTION: 0x006F6B40
template <>
inline __declspec(noinline) SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<JournalEntry *>(other.value)
{
}

// FUNCTION: 0x006F6B70
template <>
inline __declspec(noinline) SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<ChanterBoard *>(other.value)
{
}

// FUNCTION: 0x006F6BA0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<JournalEntry *> >(other.value)
{
}

// FUNCTION: 0x006F6C20
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PlotGroup *> >(other.value)
{
}

// FUNCTION: 0x006F6CA0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<CodexGroup *> >(other.value)
{
}

// FUNCTION: 0x006F6D20
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<CCObject *> >(other.value)
{
}

// FUNCTION: 0x006F6DA0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PlotTip *> >(other.value)
{
}

// FUNCTION: 0x006F6E20
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<ConversationRecord *> >(other.value)
{
}

// FUNCTION: 0x006FD350
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006FD490
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ArmyInfo *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006FD500
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ArmyInfo *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<ArmyInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<ArmyInfo *> >(value)
{
}

// FUNCTION: 0x006FD8E0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<ArmyInfo *> >(other.value)
{
}

// FUNCTION: 0x006FDEE0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                                                      SmartData::IndexedPointerMemberLookup>::SetFromText(void *text)
{
    T local(*GetValueAddress());
    GUI::ResetDynArray((int)text, &local);
    Set(local);
}

// FUNCTION: 0x00700530
template <> inline __declspec(noinline) SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00700590
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<CCCreature *,
                                                              SmartData::PointerMemberLookup>::GetMemberId(void *name)
{
    CCCreature *creature = Get();
    if (creature != 0)
    {
        return static_cast<SmartData::SmartObject *>(creature)->GetMemberId(name);
    }
    return 0;
}

// FUNCTION: 0x007005B0
template <>
inline __declspec(noinline) int SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberCount()
{
    if (value != 0)
    {
        return static_cast<SmartData::SmartObject *>(value)->GetMemberCount();
    }
    return 0;
}

// FUNCTION: 0x007005D0
template <> inline __declspec(noinline) void *CreatureAttribute::GetOwner()
{
    CCCreature *creature = value;
    if (creature != 0)
    {
        return static_cast<SmartObject *>(creature)->GetOwner();
    }
    return 0;
}

// FUNCTION: 0x00709640
template <>
inline __declspec(noinline) ObjectIDAttribute::Attribute(const Attribute &other) throw()
    : InternalStorage<unsigned int>(other.value)
{
}

// FUNCTION: 0x007218C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > >(other.value)
{
}

// FUNCTION: 0x00726680
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00726780
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Ingredient *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00726840
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00726970
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Recipe *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00726A40
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::Ingredient *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::Ingredient *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::Ingredient *> >(value)
{
}

// From src/Data/0x00726AC0_SmartData_Attribute_Set.cpp
// FUNCTION: 0x00726AC0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                                                 SmartData::IndexedPointerMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::Set(
    const ECBase::ECDynArray<GUI::HighlightInfo *> &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x00726B00
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::Recipe *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::Recipe *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::Recipe *> >(value)
{
}

// FUNCTION: 0x007275C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUI::Recipe *> >(other.value)
{
}

// FUNCTION: 0x00729440
template <>
inline __declspec(noinline) SmartData::Attribute<FilteredGroupedItemView *,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007294A0
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::HasMember(unsigned int key)
{
    FilteredGroupedItemView *view = Get();
    const int found = view != 0 ? static_cast<int>(key < static_cast<unsigned int>(view->GetEntryCount())) : 0;
    bool result;
    memcpy(&result, &found, sizeof(result));
    return result;
}

// FUNCTION: 0x007294C0
template <>
inline __declspec(noinline) int SmartData::Attribute<FilteredGroupedItemView *,
                                                     SmartData::IndexedPointerMemberLookup>::GetMemberCount()
{
    if (value != 0)
    {
        return value->GetEntryCount();
    }
    return 0;
}

// FUNCTION: 0x007294F0
template <>
void *SmartData::IndexedPointerMemberLookup<FilteredGroupedItemView *>::GetMemberName(FilteredGroupedItemView *,
                                                                                      unsigned int index)
{
    static ECBase::ECString s_buffer;
    s_buffer.IntToWide(index);
    return &s_buffer;
}

// FUNCTION: 0x00729680
template <>
inline __declspec(noinline) SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<FilteredGroupedItemView *>(other.value)
{
}

// FUNCTION: 0x00729AC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::FindMember(unsigned int key)
{
    FilteredGroupedItemView *view = *GetValueAddress();
    if (view != 0)
    {
        if (key < (unsigned int)view->GetEntryCount())
        {
            return view->GetEntry(key);
        }
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x00729AF0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<FilteredGroupedItemView *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x0072A530
template <> inline __declspec(noinline) SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0072AB80
template <>
inline __declspec(noinline) SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<CCCreature *>(other.value)
{
}

// FUNCTION: 0x0072ABB0
template <>
inline __declspec(noinline) SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<CCCreature *>(other.value)
{
}

// FUNCTION: 0x0072AC50
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<unsigned int>,
                                                 ObjectIDArrayMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<unsigned int> >(other.value)
{
}

// FUNCTION: 0x0072ACD0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<CCCreature *> >(other.value)
{
}

// FUNCTION: 0x0072B930
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0072BA30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0072BA50
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> > Impl;
    Impl *it = (Impl *)::operator new(12);
    if (it != 0)
    {
        it->view = (ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> *)((char *)this + 0xc);
        new (it) Impl;
        it->index = 0;
        return it;
    }
    return 0;
}

// FUNCTION: 0x0072BA80
template <>
inline __declspec(noinline) int SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                                                     SmartData::IndexedPointerMemberLookup>::GetMemberCount()
{
    T::value_type *first = value.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return static_cast<int>(value.RawLast() - first);
}

// FUNCTION: 0x0072BC50
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >(value)
{
}

// FUNCTION: 0x0072BFF0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >(other.value)
{
}

// FUNCTION: 0x0072C580
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0072C680
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0072C6A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        p->Impl::PointerArrayMemberIteratorImpl();
        p->view = (ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x0072C810
template <>
inline __declspec(noinline) SmartData::
    Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
        ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >(value)
{
}

// FUNCTION: 0x0072CBB0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >(other.value)
{
}

// FUNCTION: 0x0072D210
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0072D310
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0072D330
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> Array;
    typedef PointerArrayMemberIteratorImpl<Array> Iter;
    Iter *it = (Iter *)::operator new(0xc);
    if (it != 0)
    {
        it->view = (Array *)((char *)this + 0xc);
        _ReadWriteBarrier();
        it->PointerArrayMemberIteratorImpl<Array>::PointerArrayMemberIteratorImpl();
        it->index = 0;
        return it;
    }
    return 0;
}

// FUNCTION: 0x0072D3C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >(value)
{
}

// FUNCTION: 0x0072D6B0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >(other.value)
{
}

// FUNCTION: 0x00735820
template <>
inline __declspec(noinline) SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::Attribute(
    unsigned char const &value) throw()
    : InternalStorage<unsigned char>(value)
{
}

// FUNCTION: 0x00735860
template <> inline __declspec(noinline) SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007358C0
template <>
inline __declspec(noinline) SmartData::Attribute<bool, SmartData::NoMemberLookup> *SmartData::Attribute<
    bool, SmartData::NoMemberLookup>::Set(bool value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x007358E0
template <>
inline __declspec(noinline) double SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetNumber()
{
    return (double)Get();
}

// FUNCTION: 0x00735900
template <> inline __declspec(noinline) bool SmartData::Attribute<bool>::SetFromAttribute(void *other)
{
    Attribute *attribute = static_cast<Attribute *>(other);
    int *type = attribute->GetTypeTag();
    if (GetTypeTag() == type)
    {
        Set(attribute->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x00735950
template <>
inline __declspec(noinline) SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                                 SmartData::ObserverNotification>::Attribute(const float &) throw()
{
}

// FUNCTION: 0x00735990
template <>
inline __declspec(noinline) SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                                 SmartData::ObserverNotification>::~Attribute()
{
}

// FUNCTION: 0x007359F0
template <>
float SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::Get() const throw()
{
    return getter->Call();
}

// FUNCTION: 0x00735A00
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification> *
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::Set(
    float value)
{
    if (getter->Call() != value)
    {
        setter->Call(value);
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x00735A50
template <>
double SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                            SmartData::ObserverNotification>::GetNumber()
{
    return Get();
}

// FUNCTION: 0x00735A60
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::SetFromAttribute(void *other)
{
    Attribute *attribute = static_cast<Attribute *>(other);
    int *type = attribute->GetTypeTag();
    if (GetTypeTag() == type)
    {
        Set(attribute->Get());
        return true;
    }
    return false;
}

// FUNCTION: 0x00735AB0
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    Get();
    return false;
}

// FUNCTION: 0x00735AC0
template <>
unsigned int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    Get();
    return 0;
}

// FUNCTION: 0x00735AD0
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    Get();
    return &g_emptyString;
}

// FUNCTION: 0x00735AE0
template <>
int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    getter->Call();
    return 0;
}

// FUNCTION: 0x00738C10
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00738D20
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int
                                                                                                                key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00738D40
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> > Impl;
    Impl *p = (Impl *)operator new(sizeof(Impl));
    if (p != 0)
    {
        p->view = (ECBase::ECDynArray<GUI::AppearanceSliderGroup *> *)((char *)this + 0xc);
        new (p) Impl;
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x00738EA0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00738FA0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00738FC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                                       SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> > Impl;
    Impl *p = (Impl *)::operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<GUI::AppearanceSlider<float> *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// FUNCTION: 0x007395C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::AppearanceSliderGroup *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >(value)
{
}

// FUNCTION: 0x00739640
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::AppearanceSlider<float> *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >(value)
{
}

// FUNCTION: 0x007398D0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >(other.value)
{
}

// FUNCTION: 0x00739950
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >(other.value)
{
}

// FUNCTION: 0x0073B200
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    int v;
    *(unsigned char *)&v = Get();
    SmartData::ConvertBoolFromString(text, (unsigned char *)&v);
    this->Set(v);
}

// FUNCTION: 0x0073B240
template <>
inline __declspec(noinline) void *SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    unsigned char b = Get();
    SmartData::ConvertBoolToString(&b, (ECBase::ECString *)out);
    return out;
}

// FUNCTION: 0x0073B300
template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::SetFromText(void *text)
{
    float value = Get();
    String::ToFloat(*static_cast<const ECBase::ECString *>(text), &value);
    Set(value);
}

// FUNCTION: 0x0073B340
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                           SmartData::ObserverNotification>::GetTextInto(void *out)
{
    float v = Get();
    String::FromFloat(&v, static_cast<ECBase::ECString *>(out));
    return out;
}

// From src/Data/0x0073B370_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x0073B370
template <>
ECBase::ECString SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                      SmartData::ObserverNotification>::GetText()
{
    char buffer[8];
    *buffer = 0;
    ECBase::ECString text;
    float value = Get();
    String::FromFloat(&value, &text);
    return text;
}

// FUNCTION: 0x0073F7F0
template <>
inline __declspec(noinline) SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::Attribute(
    Backpack *const &value) throw()
    : InternalStorage<Backpack *>(value)
{
}

// FUNCTION: 0x0073F820
template <>
inline __declspec(noinline) void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::SetFromText(
    void *text)
{
    Set(Get());
}

// FUNCTION: 0x0073F840
template <>
inline __declspec(noinline) bool SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::HasMember(
    unsigned int index)
{
    ItemLocation *location = Get();
    const int found = location != 0 ? static_cast<int>(index < static_cast<unsigned int>(location->CountItems())) : 0;
    bool result;
    memcpy(&result, &found, sizeof(result));
    return result;
}

// FUNCTION: 0x0073F920
template <>
inline __declspec(noinline) SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::Attribute(
    PlotItems *const &value) throw()
    : InternalStorage<PlotItems *>(value)
{
}

// FUNCTION: 0x0073F9E0
template <>
inline __declspec(noinline) SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::Attribute(
    Money *const &value) throw()
    : InternalStorage<Money *>(value)
{
}

// FUNCTION: 0x0073FA20
template <>
inline __declspec(noinline) void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::FindMember(
    unsigned int index)
{
    ItemLocation *loc = *GetValueAddress();
    if (loc != 0)
    {
        unsigned int count = (unsigned int)loc->CountItems();
        if (index < count)
        {
            return loc->GetItemAttributeByIndex(index);
        }
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x0073FA50
template <>
inline __declspec(noinline) SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0073FAB0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    Backpack *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<Backpack *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x0073FAD0
template <>
inline __declspec(noinline) SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0073FB30
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    PlotItems *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<PlotItems *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x0073FB50
template <> inline __declspec(noinline) SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0074D4B0
template <>
inline __declspec(noinline) SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0074D510
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ItemRepository *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<ItemRepository *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x007510E0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                 SmartData::ExternalStorage,
                                                 SmartData::ObserverNotification>::Attribute(const ECBase::ECString &)
{
}

// FUNCTION: 0x00751110
template <>
inline __declspec(noinline) SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<ItemRepository *>(other.value)
{
}

// FUNCTION: 0x00759FE0
template <>
inline __declspec(noinline) void *SmartData::Attribute<AbilityInstance *,
                                                       SmartData::PointerMemberLookup>::CreateMemberIterator()
{
    if (value != 0)
    {
        return static_cast<SmartData::IAttribute *>(value)->CreateMemberIterator();
    }
    return 0;
}

// FUNCTION: 0x0075A040
template <> inline __declspec(noinline) SmartData::Attribute<Ability *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0075A0A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    AbilityInstance *, SmartData::PointerMemberLookup>::GetMemberName(unsigned int index)
{
    AbilityInstance *p = Get();
    if (p != 0)
    {
        return static_cast<SmartData::IAttribute *>(p)->GetMemberName(index);
    }
    return &g_emptyString;
}

// FUNCTION: 0x0076A100
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0076A200
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> > >::
        GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x0076A250
template <>
inline __declspec(noinline) int SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberCount()
{
    T::value_type *first = value.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return static_cast<int>(value.RawLast() - first);
}

// FUNCTION: 0x0076A870
template <> inline __declspec(noinline) ECBase::ECDynArray<UnsignedAttribute>::ECDynArray(const ECDynArray &other)
{
    ECDynArrayCopyAssign(*this, other);
}

// FUNCTION: 0x0076B6F0
template <>
inline __declspec(noinline) UnsignedAttributeArray::Attribute(const Attribute &other) : InternalStorage<T>(other.value)
{
}

// FUNCTION: 0x0076B770
template <> inline __declspec(noinline) UnsignedAttributeArray::Attribute(const T &value) : InternalStorage<T>(value)
{
}

// FUNCTION: 0x0076B7F0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x0076C620
template <> inline __declspec(noinline) void UnsignedAttributeArray::SetFromText(void *text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, &values);
    Set(values);
}

// FUNCTION: 0x007AE950
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007AEA50
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PartyTacticEntry *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x007AF0E0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PartyTacticEntry *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<PartyTacticEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<PartyTacticEntry *> >(value)
{
}

// FUNCTION: 0x007B0A00
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PartyTacticEntry *> >(other.value)
{
}

// FUNCTION: 0x007B5170
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007B5280
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
    SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x007B6690
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007B67D0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
    SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedMemberLookup<
        ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> > >::GetMemberName(GetValueAddress(),
                                                                                                     key);
}

// FUNCTION: 0x007B6EC0
template <> inline __declspec(noinline) ECBase::ECDynArray<FloatAttribute>::ECDynArray(const ECDynArray &other)
{
    ECDynArrayCopyAssign(*this, other);
}

// FUNCTION: 0x007B7720
template <>
inline __declspec(noinline) FloatAttributeArray::Attribute(const Attribute &other) : InternalStorage<T>(other.value)
{
}

// FUNCTION: 0x007B77A0
template <> inline __declspec(noinline) FloatAttributeArray::Attribute(const T &value) : InternalStorage<T>(value)
{
}

// FUNCTION: 0x007B7820
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >, SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        this->TailCallNotifyObservers(this);
    }
    return this;
}

// FUNCTION: 0x007B7860
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >(value)
{
}

// FUNCTION: 0x007BAE00
template <> inline __declspec(noinline) void FloatAttributeArray::SetFromText(void *text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, &values);
    Set(values);
}

// FUNCTION: 0x007BCFB0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                                 SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute
                                                                                                       &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >(other.value)
{
}

// FUNCTION: 0x007C3D60
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C3E60
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CCWayPoint *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x007C3F10
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<CCWayPoint *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<CCWayPoint *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCWayPoint *> >(value)
{
}

// FUNCTION: 0x007C5590
template <>
inline __declspec(noinline) SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C55F0
template <>
inline __declspec(noinline) void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    CCCreature *creature = Get();
    if (creature != 0)
    {
        return static_cast<SmartData::SmartObject *>(creature)->GetMemberName(key);
    }
    return &g_emptyString;
}

// FUNCTION: 0x007C5930
template <>
inline __declspec(noinline) void SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::RemoveMember(
    unsigned int key)
{
    CCCreature *creature = *GetValueAddress();
    if (creature != 0)
    {
        static_cast<SmartData::SmartObject *>(creature)->RemoveMember(key);
    }
    NotifyObservers();
}

// FUNCTION: 0x007C5960
template <>
inline __declspec(noinline) void SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::SetMemberName(
    void *name, unsigned int key)
{
    CCCreature **object = GetValueAddress();
    if (*object != 0)
    {
        IAttribute *members = *object;
        members->SetMemberName(name, key);
    }
}

// FUNCTION: 0x007C6940
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C6A40
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<MapTravelPoint *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x007C6BB0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,
                                                 SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C6CB0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x007C7230
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<MapLocation *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<MapLocation *> const &value)
    : InternalStorage<ECBase::ECDynArray<MapLocation *> >(value)
{
}

// FUNCTION: 0x007C72B0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<MapTravelPoint *>,
    SmartData::IndexedPointerMemberLookup>::Attribute(ECBase::ECDynArray<MapTravelPoint *> const &value)
    : InternalStorage<ECBase::ECDynArray<MapTravelPoint *> >(value)
{
}

bool AttributeTable::vf20()
{
    return true;
}

void *AttributeTable::GetTextInto(void *out)
{
    return out;
}

double AttributeTable::GetNumber()
{
    return 0.0;
}

Messages::Observable *AttributeTable::GetObservable()
{
    __assume(this != 0);
    return this;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                            SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                       SmartData::ExternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned char, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned short, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<Ability *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,
                                                      SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    Money *, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<Alert *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CCObject *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<Response *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                            SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                      SmartData::ExternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
inline __declspec(noinline) void SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    Ability *, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    CCCreature *, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ChanterBoard *, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *,
                                                      SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    JournalEntry *, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    MapLocation *, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    Money *, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    PartyTactics *, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<Alert *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<CCObject *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<Response *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                            SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<
    ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
inline __declspec(noinline) bool SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned char, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned short, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<Alert *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CCCreature *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CCObject *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<MapLocation *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<PlotTip *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<Response *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<Tutorial *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                            SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                      SmartData::ExternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x00738C90
template <>
inline __declspec(noinline) void SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetMemberName(void *,
                                                                                                      unsigned int)
{
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<unsigned char, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<unsigned short, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                      SmartData::ExternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
inline __declspec(noinline) bool SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned char, SmartData::NoMemberLookup,
                                                              SmartData::InternalStorage,
                                                              SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<
    short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned short, SmartData::NoMemberLookup,
                                                              SmartData::InternalStorage,
                                                              SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<
    int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                                                              SmartData::InternalStorage,
                                                              SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<
    float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup,
                                                              SmartData::InternalStorage,
                                                              SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                                                              SmartData::InternalStorage,
                                                              SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>,
                                                              SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                              SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                              SmartData::ExternalStorage,
                                                              SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                              SmartData::InternalStorage,
                                                              SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<TlkString, SmartData::NoMemberLookup,
                                                              SmartData::InternalStorage,
                                                              SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
inline __declspec(noinline) unsigned int SmartData::Attribute<
    bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// FUNCTION: 0x00895130
SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<AttributeMembers>(other.value)
{
}

void EmitDataAttributeSpecializations(void *p)
{
    {
        typedef SmartData::Attribute<float> EmitAttrT_1;
        static_cast<EmitAttrT_1 *>(p)->EmitAttrT_1::Get();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> EmitAttrT_2;
        new (p) EmitAttrT_2(*static_cast<ECBase::ECString const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> EmitAttrT_3;
        static_cast<EmitAttrT_3 *>(p)->EmitAttrT_3::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> EmitAttrT_4;
        static_cast<EmitAttrT_4 *>(p)->EmitAttrT_4::Set(*static_cast<const ECBase::ECString *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> EmitAttrT_5;
        static_cast<EmitAttrT_5 *>(p)->EmitAttrT_5::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> EmitAttrT_6;
        static_cast<EmitAttrT_6 *>(p)->EmitAttrT_6::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString> EmitAttrT_7;
        static_cast<EmitAttrT_7 *>(p)->EmitAttrT_7::GetText();
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup> EmitAttrT_8;
        static_cast<EmitAttrT_8 *>(p)->EmitAttrT_8::~Attribute();
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup> EmitAttrT_9;
        static_cast<EmitAttrT_9 *>(p)->EmitAttrT_9::GetNumber();
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup> EmitAttrT_10;
        static_cast<EmitAttrT_10 *>(p)->EmitAttrT_10::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup> EmitAttrT_11;
        new (p) EmitAttrT_11(*static_cast<bool const *>(0));
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup> EmitAttrT_12;
        static_cast<EmitAttrT_12 *>(p)->EmitAttrT_12::~Attribute();
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup> EmitAttrT_13;
        static_cast<EmitAttrT_13 *>(p)->EmitAttrT_13::GetNumber();
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup> EmitAttrT_14;
        static_cast<EmitAttrT_14 *>(p)->EmitAttrT_14::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup> EmitAttrT_15;
        static_cast<EmitAttrT_15 *>(p)->EmitAttrT_15::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup> EmitAttrT_16;
        new (p) EmitAttrT_16(*static_cast<const EmitAttrT_16 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> EmitAttrT_17;
        new (p) EmitAttrT_17(*static_cast<const EmitAttrT_17 *>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_18;
        static_cast<EmitAttrT_18 *>(p)->EmitAttrT_18::~Attribute();
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup> EmitAttrT_19;
        static_cast<EmitAttrT_19 *>(p)->EmitAttrT_19::~Attribute();
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup> EmitAttrT_20;
        static_cast<EmitAttrT_20 *>(p)->EmitAttrT_20::Set(static_cast<short>(0));
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup> EmitAttrT_21;
        static_cast<EmitAttrT_21 *>(p)->EmitAttrT_21::GetNumber();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_22;
        new (p) EmitAttrT_22(*static_cast<AbilityInstance *const *>(0));
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup> EmitAttrT_23;
        new (p) EmitAttrT_23(*static_cast<short const *>(0));
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup> EmitAttrT_24;
        static_cast<EmitAttrT_24 *>(p)->EmitAttrT_24::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup> EmitAttrT_25;
        static_cast<EmitAttrT_25 *>(p)->EmitAttrT_25::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> EmitAttrT_26;
        new (p) EmitAttrT_26(*static_cast<unsigned int const *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> EmitAttrT_27;
        static_cast<EmitAttrT_27 *>(p)->EmitAttrT_27::~Attribute();
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup> EmitAttrT_28;
        static_cast<EmitAttrT_28 *>(p)->EmitAttrT_28::Set(static_cast<int>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> EmitAttrT_29;
        static_cast<EmitAttrT_29 *>(p)->EmitAttrT_29::GetNumber();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup> EmitAttrT_30;
        static_cast<EmitAttrT_30 *>(p)->EmitAttrT_30::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_31;
        static_cast<EmitAttrT_31 *>(p)->EmitAttrT_31::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_32;
        static_cast<EmitAttrT_32 *>(p)->EmitAttrT_32::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_33;
        static_cast<EmitAttrT_33 *>(p)->EmitAttrT_33::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_34;
        static_cast<EmitAttrT_34 *>(p)->EmitAttrT_34::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_35;
        static_cast<EmitAttrT_35 *>(p)->EmitAttrT_35::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_36;
        static_cast<EmitAttrT_36 *>(p)->EmitAttrT_36::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_37;
        static_cast<EmitAttrT_37 *>(p)->EmitAttrT_37::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_38;
        static_cast<EmitAttrT_38 *>(p)->EmitAttrT_38::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_39;
        static_cast<EmitAttrT_39 *>(p)->EmitAttrT_39::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup> EmitAttrT_40;
        static_cast<EmitAttrT_40 *>(p)->EmitAttrT_40::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup> EmitAttrT_41;
        new (p) EmitAttrT_41(*static_cast<ECBase::ECDynArray<int> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup> EmitAttrT_42;
        new (p) EmitAttrT_42(*static_cast<ECBase::ECDynArray<ECBase::ECString> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup> EmitAttrT_43;
        static_cast<EmitAttrT_43 *>(p)->EmitAttrT_43::Set(
            *static_cast<const ECBase::ECDynArray<ECBase::ECString> *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_44;
        new (p) EmitAttrT_44(*static_cast<ECBase::ECDynArray<PRCInstalledContent *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_45;
        new (p) EmitAttrT_45(*static_cast<ECBase::ECDynArray<PRCDownloadingContent *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_46;
        new (p) EmitAttrT_46(*static_cast<ECBase::ECDynArray<PRCOffer *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_47;
        new (p) EmitAttrT_47(*static_cast<const EmitAttrT_47 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_48;
        new (p) EmitAttrT_48(*static_cast<const EmitAttrT_48 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage>
            EmitAttrT_49;
        static_cast<EmitAttrT_49 *>(p)->EmitAttrT_49::Get();
    }
    {
        typedef SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup> EmitAttrT_50;
        new (p) EmitAttrT_50(*static_cast<SmartData::SmartObject *const *>(0));
    }
    {
        typedef SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup> EmitAttrT_51;
        static_cast<EmitAttrT_51 *>(p)->EmitAttrT_51::~Attribute();
    }
    {
        typedef SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup> EmitAttrT_52;
        new (p) EmitAttrT_52(*static_cast<unsigned int const *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup> EmitAttrT_53;
        static_cast<EmitAttrT_53 *>(p)->EmitAttrT_53::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_54;
        static_cast<EmitAttrT_54 *>(p)->EmitAttrT_54::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<void *>, SmartData::IndexedPointerMemberLookup> EmitAttrT_55;
        static_cast<EmitAttrT_55 *>(p)->EmitAttrT_55::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_56;
        new (p) EmitAttrT_56(*static_cast<ECBase::ECDynArray<ModuleInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_57;
        new (p) EmitAttrT_57(*static_cast<const EmitAttrT_57 *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup> EmitAttrT_58;
        new (p) EmitAttrT_58(*static_cast<float const *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup> EmitAttrT_59;
        static_cast<EmitAttrT_59 *>(p)->EmitAttrT_59::Set(static_cast<float>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup> EmitAttrT_60;
        static_cast<EmitAttrT_60 *>(p)->EmitAttrT_60::GetNumber();
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup> EmitAttrT_61;
        static_cast<EmitAttrT_61 *>(p)->EmitAttrT_61::SetFromAttribute(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup> EmitAttrT_62;
        static_cast<EmitAttrT_62 *>(p)->EmitAttrT_62::~Attribute();
    }
    {
        typedef TlkAttribute EmitAttrT_63;
        new (p) EmitAttrT_63(*static_cast<const LocString *>(0));
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup> EmitAttrT_64;
        static_cast<EmitAttrT_64 *>(p)->EmitAttrT_64::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup> EmitAttrT_65;
        static_cast<EmitAttrT_65 *>(p)->EmitAttrT_65::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup> EmitAttrT_66;
        static_cast<EmitAttrT_66 *>(p)->EmitAttrT_66::~Attribute();
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup> EmitAttrT_67;
        static_cast<EmitAttrT_67 *>(p)->EmitAttrT_67::Set(*static_cast<const LocString *>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_68;
        static_cast<EmitAttrT_68 *>(p)->EmitAttrT_68::~Attribute();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_69;
        static_cast<EmitAttrT_69 *>(p)->EmitAttrT_69::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_70;
        static_cast<EmitAttrT_70 *>(p)->EmitAttrT_70::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_71;
        static_cast<EmitAttrT_71 *>(p)->EmitAttrT_71::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<SmartData::StringArray, SmartData::IndexedMemberLookup> EmitAttrT_72;
        static_cast<EmitAttrT_72 *>(p)->EmitAttrT_72::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_73;
        static_cast<EmitAttrT_73 *>(p)->EmitAttrT_73::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_74;
        static_cast<EmitAttrT_74 *>(p)->EmitAttrT_74::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_75;
        static_cast<EmitAttrT_75 *>(p)->EmitAttrT_75::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_76;
        new (p) EmitAttrT_76(
            *static_cast<
                ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > const *>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_77;
        static_cast<EmitAttrT_77 *>(p)->EmitAttrT_77::Set(*static_cast<const EmitAttrT_77::T *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_78;
        new (p) EmitAttrT_78(
            *static_cast<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_79;
        static_cast<EmitAttrT_79 *>(p)->EmitAttrT_79::Set(*static_cast<const EmitAttrT_79::T *>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_80;
        static_cast<EmitAttrT_80 *>(p)->EmitAttrT_80::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_81;
        static_cast<EmitAttrT_81 *>(p)->EmitAttrT_81::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup> EmitAttrT_82;
        new (p) EmitAttrT_82(*static_cast<const EmitAttrT_82 *>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_83;
        new (p) EmitAttrT_83(*static_cast<const EmitAttrT_83 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_84;
        new (p) EmitAttrT_84(*static_cast<const EmitAttrT_84 *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup> EmitAttrT_85;
        static_cast<EmitAttrT_85 *>(p)->EmitAttrT_85::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup> EmitAttrT_86;
        static_cast<EmitAttrT_86 *>(p)->EmitAttrT_86::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup> EmitAttrT_87;
        new (p) EmitAttrT_87(*static_cast<GUI::DragData *const *>(0));
    }
    {
        typedef SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup> EmitAttrT_88;
        static_cast<EmitAttrT_88 *>(p)->EmitAttrT_88::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_89;
        static_cast<EmitAttrT_89 *>(p)->EmitAttrT_89::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup> EmitAttrT_90;
        new (p) EmitAttrT_90(*static_cast<const unsigned int *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_91;
        static_cast<EmitAttrT_91 *>(p)->EmitAttrT_91::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_92;
        static_cast<EmitAttrT_92 *>(p)->EmitAttrT_92::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_93;
        static_cast<EmitAttrT_93 *>(p)->EmitAttrT_93::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_94;
        new (p) EmitAttrT_94(*static_cast<ECBase::ECDynArray<GUI::HighlightInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_95;
        static_cast<EmitAttrT_95 *>(p)->EmitAttrT_95::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_96;
        static_cast<EmitAttrT_96 *>(p)->EmitAttrT_96::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_97;
        static_cast<EmitAttrT_97 *>(p)->EmitAttrT_97::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_98;
        new (p) EmitAttrT_98(*static_cast<ECBase::ECDynArray<GUIISOEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_99;
        new (p) EmitAttrT_99(*static_cast<const EmitAttrT_99 *>(0));
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup> EmitAttrT_100;
        static_cast<EmitAttrT_100 *>(p)->EmitAttrT_100::operator+=(static_cast<int>(0));
    }
    {
        typedef SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>
            EmitAttrT_101;
        new (p) EmitAttrT_101(*static_cast<GUI::GUICommunityFeatures::GUIAchievementInfo *const *>(0));
    }
    {
        typedef SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>
            EmitAttrT_102;
        static_cast<EmitAttrT_102 *>(p)->EmitAttrT_102::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_103;
        static_cast<EmitAttrT_103 *>(p)->EmitAttrT_103::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_104;
        static_cast<EmitAttrT_104 *>(p)->EmitAttrT_104::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_105;
        static_cast<EmitAttrT_105 *>(p)->EmitAttrT_105::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_106;
        static_cast<EmitAttrT_106 *>(p)->EmitAttrT_106::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_107;
        static_cast<EmitAttrT_107 *>(p)->EmitAttrT_107::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_108;
        static_cast<EmitAttrT_108 *>(p)->EmitAttrT_108::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_109;
        new (p) EmitAttrT_109(*static_cast<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_110;
        new (p) EmitAttrT_110(*static_cast<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> const *>(0));
    }
    {
        typedef SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>
            EmitAttrT_111;
        new (p) EmitAttrT_111(*static_cast<const EmitAttrT_111 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_112;
        new (p) EmitAttrT_112(*static_cast<const EmitAttrT_112 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_113;
        new (p) EmitAttrT_113(*static_cast<const EmitAttrT_113 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup> EmitAttrT_114;
        static_cast<EmitAttrT_114 *>(p)->EmitAttrT_114::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup> EmitAttrT_115;
        static_cast<EmitAttrT_115 *>(p)->EmitAttrT_115::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup> EmitAttrT_116;
        static_cast<EmitAttrT_116 *>(p)->EmitAttrT_116::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup> EmitAttrT_117;
        new (p) EmitAttrT_117(*static_cast<ECBase::ECDynArray<Alert *> const *>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_118;
        new (p) EmitAttrT_118(*static_cast<const EmitAttrT_118 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_119;
        static_cast<EmitAttrT_119 *>(p)->EmitAttrT_119::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_120;
        static_cast<EmitAttrT_120 *>(p)->EmitAttrT_120::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_121;
        static_cast<EmitAttrT_121 *>(p)->EmitAttrT_121::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_122;
        static_cast<EmitAttrT_122 *>(p)->EmitAttrT_122::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_123;
        static_cast<EmitAttrT_123 *>(p)->EmitAttrT_123::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_124;
        static_cast<EmitAttrT_124 *>(p)->EmitAttrT_124::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_125;
        static_cast<EmitAttrT_125 *>(p)->EmitAttrT_125::~Attribute();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_126;
        static_cast<EmitAttrT_126 *>(p)->EmitAttrT_126::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_127;
        static_cast<EmitAttrT_127 *>(p)->EmitAttrT_127::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<IntArray, SmartData::IndexedMemberLookup> EmitAttrT_128;
        static_cast<EmitAttrT_128 *>(p)->EmitAttrT_128::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_129;
        new (p) EmitAttrT_129(*static_cast<ECBase::ECDynArray<AbilityInstance *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_130;
        new (p) EmitAttrT_130(*static_cast<ECBase::ECDynArray<AbilityGUIInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup>
            EmitAttrT_131;
        static_cast<EmitAttrT_131 *>(p)->EmitAttrT_131::Set(
            *static_cast<const ECBase::ECDynArray<AbilityInstanceAttribute> *>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_132;
        static_cast<EmitAttrT_132 *>(p)->EmitAttrT_132::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_133;
        new (p) EmitAttrT_133(*static_cast<CCCreature *const *>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_134;
        static_cast<EmitAttrT_134 *>(p)->EmitAttrT_134::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_135;
        static_cast<EmitAttrT_135 *>(p)->EmitAttrT_135::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef CreatureAttribute EmitAttrT_136;
        static_cast<EmitAttrT_136 *>(p)->EmitAttrT_136::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_137;
        static_cast<EmitAttrT_137 *>(p)->EmitAttrT_137::~Attribute();
    }
    {
        typedef CreatureAttribute EmitAttrT_138;
        static_cast<EmitAttrT_138 *>(p)->EmitAttrT_138::AddMember(static_cast<unsigned int>(0), static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> EmitAttrT_139;
        static_cast<EmitAttrT_139 *>(p)->EmitAttrT_139::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_140;
        static_cast<EmitAttrT_140 *>(p)->EmitAttrT_140::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_141;
        static_cast<EmitAttrT_141 *>(p)->EmitAttrT_141::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_142;
        static_cast<EmitAttrT_142 *>(p)->EmitAttrT_142::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_143;
        static_cast<EmitAttrT_143 *>(p)->EmitAttrT_143::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_144;
        static_cast<EmitAttrT_144 *>(p)->EmitAttrT_144::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_145;
        static_cast<EmitAttrT_145 *>(p)->EmitAttrT_145::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_146;
        static_cast<EmitAttrT_146 *>(p)->EmitAttrT_146::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_147;
        static_cast<EmitAttrT_147 *>(p)->EmitAttrT_147::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_148;
        static_cast<EmitAttrT_148 *>(p)->EmitAttrT_148::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_149;
        static_cast<EmitAttrT_149 *>(p)->EmitAttrT_149::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> EmitAttrT_150;
        new (p) EmitAttrT_150(*static_cast<ECBase::ECDynArray<unsigned int> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_151;
        new (p) EmitAttrT_151(
            *static_cast<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_152;
        new (p) EmitAttrT_152(*static_cast<ECBase::ECDynArray<PartyPickerEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_153;
        new (p) EmitAttrT_153(*static_cast<ECBase::ECDynArray<PartyMemberApproval *> const *>(0));
    }
    {
        typedef BoolAttributeArray EmitAttrT_154;
        static_cast<EmitAttrT_154 *>(p)->EmitAttrT_154::Set(*static_cast<const ECBase::ECDynArray<BoolAttribute> *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_155;
        new (p) EmitAttrT_155(*static_cast<ECBase::ECDynArray<CCCreature *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_156;
        static_cast<EmitAttrT_156 *>(p)->EmitAttrT_156::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> EmitAttrT_157;
        new (p) EmitAttrT_157(*static_cast<const EmitAttrT_157 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_158;
        static_cast<EmitAttrT_158 *>(p)->EmitAttrT_158::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_159;
        static_cast<EmitAttrT_159 *>(p)->EmitAttrT_159::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_160;
        new (p) EmitAttrT_160(*static_cast<const EmitAttrT_160 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_161;
        new (p) EmitAttrT_161(*static_cast<ECBase::ECDynArray<Response *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_162;
        static_cast<EmitAttrT_162 *>(p)->EmitAttrT_162::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_163;
        static_cast<EmitAttrT_163 *>(p)->EmitAttrT_163::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_164;
        new (p) EmitAttrT_164(*static_cast<ECBase::ECDynArray<Tutorial *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_165;
        new (p) EmitAttrT_165(*static_cast<const EmitAttrT_165 *>(0));
    }
    {
        typedef ExternalStringAttribute EmitAttrT_166;
        static_cast<EmitAttrT_166 *>(p)->EmitAttrT_166::Set(*static_cast<const ECBase::ECString *>(0));
    }
    {
        typedef ExternalStringAttribute EmitAttrT_167;
        static_cast<EmitAttrT_167 *>(p)->EmitAttrT_167::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef ExternalStringAttribute EmitAttrT_168;
        static_cast<EmitAttrT_168 *>(p)->EmitAttrT_168::GetText();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_169;
        static_cast<EmitAttrT_169 *>(p)->EmitAttrT_169::~Attribute();
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup> EmitAttrT_170;
        new (p) EmitAttrT_170(*static_cast<const EmitAttrT_170 *>(0));
    }
    {
        typedef SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup> EmitAttrT_171;
        new (p) EmitAttrT_171(*static_cast<PortraitProperties *const *>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_172;
        static_cast<EmitAttrT_172 *>(p)->EmitAttrT_172::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_173;
        static_cast<EmitAttrT_173 *>(p)->EmitAttrT_173::GetOwner();
    }
    {
        typedef SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> EmitAttrT_174;
        new (p) EmitAttrT_174(*static_cast<CCCreatureStats *const *>(0));
    }
    {
        typedef IntAttribute EmitAttrT_175;
        static_cast<EmitAttrT_175 *>(p)->EmitAttrT_175::SetFromAttribute(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_176;
        new (p) EmitAttrT_176(*static_cast<Equipment *const *>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_177;
        static_cast<EmitAttrT_177 *>(p)->EmitAttrT_177::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> EmitAttrT_178;
        new (p) EmitAttrT_178(*static_cast<Inventory *const *>(0));
    }
    {
        typedef SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup> EmitAttrT_179;
        new (p) EmitAttrT_179(*static_cast<PartyTactics *const *>(0));
    }
    {
        typedef SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup> EmitAttrT_180;
        static_cast<EmitAttrT_180 *>(p)->EmitAttrT_180::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_181;
        static_cast<EmitAttrT_181 *>(p)->EmitAttrT_181::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef AbilityInstanceAttribute EmitAttrT_182;
        static_cast<EmitAttrT_182 *>(p)->EmitAttrT_182::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> EmitAttrT_183;
        static_cast<EmitAttrT_183 *>(p)->EmitAttrT_183::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_184;
        static_cast<EmitAttrT_184 *>(p)->EmitAttrT_184::RemoveMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_185;
        static_cast<EmitAttrT_185 *>(p)->EmitAttrT_185::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_186;
        static_cast<EmitAttrT_186 *>(p)->EmitAttrT_186::~Attribute();
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_187;
        static_cast<EmitAttrT_187 *>(p)->EmitAttrT_187::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_188;
        static_cast<EmitAttrT_188 *>(p)->EmitAttrT_188::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> EmitAttrT_189;
        static_cast<EmitAttrT_189 *>(p)->EmitAttrT_189::~Attribute();
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> EmitAttrT_190;
        static_cast<EmitAttrT_190 *>(p)->EmitAttrT_190::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> EmitAttrT_191;
        static_cast<EmitAttrT_191 *>(p)->EmitAttrT_191::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup> EmitAttrT_192;
        static_cast<EmitAttrT_192 *>(p)->EmitAttrT_192::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_193;
        static_cast<EmitAttrT_193 *>(p)->EmitAttrT_193::AddMember(static_cast<unsigned int>(0), static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_194;
        static_cast<EmitAttrT_194 *>(p)->EmitAttrT_194::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_195;
        static_cast<EmitAttrT_195 *>(p)->EmitAttrT_195::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_196;
        static_cast<EmitAttrT_196 *>(p)->EmitAttrT_196::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_197;
        static_cast<EmitAttrT_197 *>(p)->EmitAttrT_197::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_198;
        static_cast<EmitAttrT_198 *>(p)->EmitAttrT_198::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_199;
        static_cast<EmitAttrT_199 *>(p)->EmitAttrT_199::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_200;
        static_cast<EmitAttrT_200 *>(p)->EmitAttrT_200::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_201;
        static_cast<EmitAttrT_201 *>(p)->EmitAttrT_201::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_202;
        static_cast<EmitAttrT_202 *>(p)->EmitAttrT_202::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_203;
        static_cast<EmitAttrT_203 *>(p)->EmitAttrT_203::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_204;
        static_cast<EmitAttrT_204 *>(p)->EmitAttrT_204::~Attribute();
    }
    {
        typedef ShortAttributeArray EmitAttrT_205;
        static_cast<EmitAttrT_205 *>(p)->EmitAttrT_205::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<SmartData::ShortArray, SmartData::IndexedMemberLookup> EmitAttrT_206;
        static_cast<EmitAttrT_206 *>(p)->EmitAttrT_206::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_207;
        new (p) EmitAttrT_207(*static_cast<ECBase::ECDynArray<CCreatureAttribute *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_208;
        new (p) EmitAttrT_208(*static_cast<ECBase::ECDynArray<ClassRank *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_209;
        new (p) EmitAttrT_209(*static_cast<ECBase::ECDynArray<EffectGUIInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_210;
        new (p) EmitAttrT_210(
            *static_cast<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> > const *>(0));
    }
    {
        typedef ShortAttributeArray EmitAttrT_211;
        static_cast<EmitAttrT_211 *>(p)->EmitAttrT_211::Set(
            *static_cast<const ECBase::ECDynArray<ShortAttribute> *>(0));
    }
    {
        typedef ShortAttributeArray EmitAttrT_212;
        static_cast<EmitAttrT_212 *>(p)->EmitAttrT_212::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup> EmitAttrT_213;
        static_cast<EmitAttrT_213 *>(p)->EmitAttrT_213::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_214;
        static_cast<EmitAttrT_214 *>(p)->EmitAttrT_214::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_215;
        static_cast<EmitAttrT_215 *>(p)->EmitAttrT_215::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_216;
        static_cast<EmitAttrT_216 *>(p)->EmitAttrT_216::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_217;
        static_cast<EmitAttrT_217 *>(p)->EmitAttrT_217::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_218;
        static_cast<EmitAttrT_218 *>(p)->EmitAttrT_218::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_219;
        static_cast<EmitAttrT_219 *>(p)->EmitAttrT_219::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_220;
        new (p) EmitAttrT_220(*static_cast<ECBase::ECDynArray<HeroInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_221;
        new (p) EmitAttrT_221(*static_cast<ECBase::ECDynArray<SaveFileInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_222;
        new (p) EmitAttrT_222(*static_cast<const EmitAttrT_222 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_223;
        new (p) EmitAttrT_223(*static_cast<const EmitAttrT_223 *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup> EmitAttrT_224;
        new (p) EmitAttrT_224(*static_cast<unsigned short const *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup> EmitAttrT_225;
        static_cast<EmitAttrT_225 *>(p)->EmitAttrT_225::~Attribute();
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup> EmitAttrT_226;
        static_cast<EmitAttrT_226 *>(p)->EmitAttrT_226::GetNumber();
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup> EmitAttrT_227;
        static_cast<EmitAttrT_227 *>(p)->EmitAttrT_227::SetFromAttribute(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup> EmitAttrT_228;
        new (p) EmitAttrT_228(*static_cast<JournalEntry *const *>(0));
    }
    {
        typedef SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup> EmitAttrT_229;
        static_cast<EmitAttrT_229 *>(p)->EmitAttrT_229::~Attribute();
    }
    {
        typedef SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup> EmitAttrT_230;
        new (p) EmitAttrT_230(*static_cast<ChanterBoard *const *>(0));
    }
    {
        typedef SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup> EmitAttrT_231;
        static_cast<EmitAttrT_231 *>(p)->EmitAttrT_231::~Attribute();
    }
    {
        typedef TlkAttribute EmitAttrT_232;
        new (p) EmitAttrT_232(*static_cast<const EmitAttrT_232 *>(0));
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup> EmitAttrT_233;
        static_cast<EmitAttrT_233 *>(p)->EmitAttrT_233::operator=(*static_cast<const EmitAttrT_233 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_234;
        static_cast<EmitAttrT_234 *>(p)->EmitAttrT_234::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_235;
        static_cast<EmitAttrT_235 *>(p)->EmitAttrT_235::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_236;
        static_cast<EmitAttrT_236 *>(p)->EmitAttrT_236::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_237;
        static_cast<EmitAttrT_237 *>(p)->EmitAttrT_237::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_238;
        static_cast<EmitAttrT_238 *>(p)->EmitAttrT_238::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_239;
        static_cast<EmitAttrT_239 *>(p)->EmitAttrT_239::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_240;
        static_cast<EmitAttrT_240 *>(p)->EmitAttrT_240::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_241;
        static_cast<EmitAttrT_241 *>(p)->EmitAttrT_241::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_242;
        static_cast<EmitAttrT_242 *>(p)->EmitAttrT_242::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_243;
        static_cast<EmitAttrT_243 *>(p)->EmitAttrT_243::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_244;
        static_cast<EmitAttrT_244 *>(p)->EmitAttrT_244::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_245;
        static_cast<EmitAttrT_245 *>(p)->EmitAttrT_245::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_246;
        static_cast<EmitAttrT_246 *>(p)->EmitAttrT_246::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_247;
        static_cast<EmitAttrT_247 *>(p)->EmitAttrT_247::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_248;
        static_cast<EmitAttrT_248 *>(p)->EmitAttrT_248::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_249;
        static_cast<EmitAttrT_249 *>(p)->EmitAttrT_249::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_250;
        static_cast<EmitAttrT_250 *>(p)->EmitAttrT_250::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_251;
        static_cast<EmitAttrT_251 *>(p)->EmitAttrT_251::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_252;
        static_cast<EmitAttrT_252 *>(p)->EmitAttrT_252::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_253;
        static_cast<EmitAttrT_253 *>(p)->EmitAttrT_253::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_254;
        static_cast<EmitAttrT_254 *>(p)->EmitAttrT_254::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_255;
        static_cast<EmitAttrT_255 *>(p)->EmitAttrT_255::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_256;
        static_cast<EmitAttrT_256 *>(p)->EmitAttrT_256::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_257;
        static_cast<EmitAttrT_257 *>(p)->EmitAttrT_257::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_258;
        static_cast<EmitAttrT_258 *>(p)->EmitAttrT_258::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_259;
        static_cast<EmitAttrT_259 *>(p)->EmitAttrT_259::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_260;
        static_cast<EmitAttrT_260 *>(p)->EmitAttrT_260::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_261;
        static_cast<EmitAttrT_261 *>(p)->EmitAttrT_261::~Attribute();
    }
    SmartData::operator==(*static_cast<const SmartData::Attribute<TlkString> *>(0),
                          *static_cast<const SmartData::Attribute<TlkString> *>(0));
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_262;
        static_cast<EmitAttrT_262 *>(p)->EmitAttrT_262::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<SmartData::TlkArray, SmartData::IndexedMemberLookup> EmitAttrT_263;
        static_cast<EmitAttrT_263 *>(p)->EmitAttrT_263::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_264;
        static_cast<EmitAttrT_264 *>(p)->EmitAttrT_264::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_265;
        static_cast<EmitAttrT_265 *>(p)->EmitAttrT_265::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_266;
        new (p) EmitAttrT_266(*static_cast<ECBase::ECDynArray<ChanterEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_267;
        new (p) EmitAttrT_267(
            *static_cast<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_268;
        static_cast<EmitAttrT_268 *>(p)->EmitAttrT_268::Set(*static_cast<const EmitAttrT_268::T *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_269;
        new (p) EmitAttrT_269(*static_cast<ECBase::ECDynArray<CodexEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_270;
        new (p) EmitAttrT_270(*static_cast<ECBase::ECDynArray<ConversationLine *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_271;
        new (p) EmitAttrT_271(*static_cast<ECBase::ECDynArray<JournalEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_272;
        new (p) EmitAttrT_272(*static_cast<ECBase::ECDynArray<PlotGroup *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_273;
        new (p) EmitAttrT_273(*static_cast<ECBase::ECDynArray<CodexGroup *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_274;
        new (p) EmitAttrT_274(*static_cast<ECBase::ECDynArray<CCObject *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_275;
        new (p) EmitAttrT_275(*static_cast<ECBase::ECDynArray<PlotTip *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_276;
        new (p) EmitAttrT_276(*static_cast<ECBase::ECDynArray<ConversationRecord *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_277;
        static_cast<EmitAttrT_277 *>(p)->EmitAttrT_277::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup> EmitAttrT_278;
        static_cast<EmitAttrT_278 *>(p)->EmitAttrT_278::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup> EmitAttrT_279;
        new (p) EmitAttrT_279(*static_cast<const EmitAttrT_279 *>(0));
    }
    {
        typedef SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup> EmitAttrT_280;
        new (p) EmitAttrT_280(*static_cast<const EmitAttrT_280 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_281;
        new (p) EmitAttrT_281(*static_cast<const EmitAttrT_281 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_282;
        new (p) EmitAttrT_282(*static_cast<const EmitAttrT_282 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_283;
        new (p) EmitAttrT_283(*static_cast<const EmitAttrT_283 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_284;
        new (p) EmitAttrT_284(*static_cast<const EmitAttrT_284 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_285;
        new (p) EmitAttrT_285(*static_cast<const EmitAttrT_285 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_286;
        new (p) EmitAttrT_286(*static_cast<const EmitAttrT_286 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_287;
        static_cast<EmitAttrT_287 *>(p)->EmitAttrT_287::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_288;
        static_cast<EmitAttrT_288 *>(p)->EmitAttrT_288::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_289;
        new (p) EmitAttrT_289(*static_cast<ECBase::ECDynArray<ArmyInfo *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_290;
        new (p) EmitAttrT_290(*static_cast<const EmitAttrT_290 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_291;
        static_cast<EmitAttrT_291 *>(p)->EmitAttrT_291::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup> EmitAttrT_292;
        static_cast<EmitAttrT_292 *>(p)->EmitAttrT_292::~Attribute();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_293;
        static_cast<EmitAttrT_293 *>(p)->EmitAttrT_293::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_294;
        static_cast<EmitAttrT_294 *>(p)->EmitAttrT_294::GetMemberCount();
    }
    {
        typedef CreatureAttribute EmitAttrT_295;
        static_cast<EmitAttrT_295 *>(p)->EmitAttrT_295::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_296;
        new (p) EmitAttrT_296(*static_cast<const EmitAttrT_296 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_297;
        static_cast<EmitAttrT_297 *>(p)->EmitAttrT_297::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_298;
        static_cast<EmitAttrT_298 *>(p)->EmitAttrT_298::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_299;
        static_cast<EmitAttrT_299 *>(p)->EmitAttrT_299::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_300;
        static_cast<EmitAttrT_300 *>(p)->EmitAttrT_300::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_301;
        new (p) EmitAttrT_301(*static_cast<ECBase::ECDynArray<GUI::Ingredient *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_302;
        new (p) EmitAttrT_302(*static_cast<ECBase::ECDynArray<GUI::Recipe *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_303;
        new (p) EmitAttrT_303(*static_cast<const EmitAttrT_303 *>(0));
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_304;
        static_cast<EmitAttrT_304 *>(p)->EmitAttrT_304::~Attribute();
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_305;
        static_cast<EmitAttrT_305 *>(p)->EmitAttrT_305::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_306;
        static_cast<EmitAttrT_306 *>(p)->EmitAttrT_306::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_307;
        new (p) EmitAttrT_307(*static_cast<const EmitAttrT_307 *>(0));
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_308;
        static_cast<EmitAttrT_308 *>(p)->EmitAttrT_308::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup> EmitAttrT_309;
        static_cast<EmitAttrT_309 *>(p)->EmitAttrT_309::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup> EmitAttrT_310;
        static_cast<EmitAttrT_310 *>(p)->EmitAttrT_310::~Attribute();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_311;
        new (p) EmitAttrT_311(*static_cast<const EmitAttrT_311 *>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup> EmitAttrT_312;
        new (p) EmitAttrT_312(*static_cast<const EmitAttrT_312 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup> EmitAttrT_313;
        new (p) EmitAttrT_313(*static_cast<const EmitAttrT_313 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_314;
        new (p) EmitAttrT_314(*static_cast<const EmitAttrT_314 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_315;
        static_cast<EmitAttrT_315 *>(p)->EmitAttrT_315::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_316;
        static_cast<EmitAttrT_316 *>(p)->EmitAttrT_316::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_317;
        static_cast<EmitAttrT_317 *>(p)->EmitAttrT_317::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_318;
        static_cast<EmitAttrT_318 *>(p)->EmitAttrT_318::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_319;
        new (p) EmitAttrT_319(*static_cast<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_320;
        new (p) EmitAttrT_320(*static_cast<const EmitAttrT_320 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_321;
        static_cast<EmitAttrT_321 *>(p)->EmitAttrT_321::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_322;
        static_cast<EmitAttrT_322 *>(p)->EmitAttrT_322::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_323;
        static_cast<EmitAttrT_323 *>(p)->EmitAttrT_323::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_324;
        new (p) EmitAttrT_324(*static_cast<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_325;
        new (p) EmitAttrT_325(*static_cast<const EmitAttrT_325 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_326;
        static_cast<EmitAttrT_326 *>(p)->EmitAttrT_326::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_327;
        static_cast<EmitAttrT_327 *>(p)->EmitAttrT_327::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_328;
        static_cast<EmitAttrT_328 *>(p)->EmitAttrT_328::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_329;
        new (p) EmitAttrT_329(*static_cast<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_330;
        new (p) EmitAttrT_330(*static_cast<const EmitAttrT_330 *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup> EmitAttrT_331;
        new (p) EmitAttrT_331(*static_cast<unsigned char const *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup> EmitAttrT_332;
        static_cast<EmitAttrT_332 *>(p)->EmitAttrT_332::~Attribute();
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup> EmitAttrT_333;
        static_cast<EmitAttrT_333 *>(p)->EmitAttrT_333::Set(static_cast<bool>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup> EmitAttrT_334;
        static_cast<EmitAttrT_334 *>(p)->EmitAttrT_334::GetNumber();
    }
    {
        typedef SmartData::Attribute<bool> EmitAttrT_335;
        static_cast<EmitAttrT_335 *>(p)->EmitAttrT_335::SetFromAttribute(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_336;
        new (p) EmitAttrT_336(*static_cast<const float *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_337;
        static_cast<EmitAttrT_337 *>(p)->EmitAttrT_337::~Attribute();
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_338;
        static_cast<EmitAttrT_338 *>(p)->EmitAttrT_338::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_339;
        static_cast<EmitAttrT_339 *>(p)->EmitAttrT_339::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_340;
        static_cast<EmitAttrT_340 *>(p)->EmitAttrT_340::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_341;
        static_cast<EmitAttrT_341 *>(p)->EmitAttrT_341::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_342;
        static_cast<EmitAttrT_342 *>(p)->EmitAttrT_342::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_343;
        static_cast<EmitAttrT_343 *>(p)->EmitAttrT_343::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_344;
        static_cast<EmitAttrT_344 *>(p)->EmitAttrT_344::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_345;
        new (p) EmitAttrT_345(*static_cast<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_346;
        new (p) EmitAttrT_346(*static_cast<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_347;
        new (p) EmitAttrT_347(*static_cast<const EmitAttrT_347 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_348;
        new (p) EmitAttrT_348(*static_cast<const EmitAttrT_348 *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup> EmitAttrT_349;
        static_cast<EmitAttrT_349 *>(p)->EmitAttrT_349::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup> EmitAttrT_350;
        static_cast<EmitAttrT_350 *>(p)->EmitAttrT_350::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup> EmitAttrT_351;
        new (p) EmitAttrT_351(*static_cast<Backpack *const *>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_352;
        static_cast<EmitAttrT_352 *>(p)->EmitAttrT_352::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_353;
        static_cast<EmitAttrT_353 *>(p)->EmitAttrT_353::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup> EmitAttrT_354;
        new (p) EmitAttrT_354(*static_cast<PlotItems *const *>(0));
    }
    {
        typedef SmartData::Attribute<Money *, SmartData::PointerMemberLookup> EmitAttrT_355;
        new (p) EmitAttrT_355(*static_cast<Money *const *>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EmitAttrT_356;
        static_cast<EmitAttrT_356 *>(p)->EmitAttrT_356::FindMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup> EmitAttrT_357;
        static_cast<EmitAttrT_357 *>(p)->EmitAttrT_357::~Attribute();
    }
    {
        typedef SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup> EmitAttrT_358;
        static_cast<EmitAttrT_358 *>(p)->EmitAttrT_358::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup> EmitAttrT_359;
        static_cast<EmitAttrT_359 *>(p)->EmitAttrT_359::~Attribute();
    }
    {
        typedef SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup> EmitAttrT_360;
        static_cast<EmitAttrT_360 *>(p)->EmitAttrT_360::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Money *, SmartData::PointerMemberLookup> EmitAttrT_361;
        static_cast<EmitAttrT_361 *>(p)->EmitAttrT_361::~Attribute();
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup> EmitAttrT_362;
        static_cast<EmitAttrT_362 *>(p)->EmitAttrT_362::~Attribute();
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup> EmitAttrT_363;
        static_cast<EmitAttrT_363 *>(p)->EmitAttrT_363::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_364;
        new (p) EmitAttrT_364(*static_cast<const ECBase::ECString *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_365;
        new (p) EmitAttrT_365(*static_cast<const EmitAttrT_365 *>(0));
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup> EmitAttrT_366;
        new (p) EmitAttrT_366(*static_cast<const EmitAttrT_366 *>(0));
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_367;
        static_cast<EmitAttrT_367 *>(p)->EmitAttrT_367::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<Ability *, SmartData::PointerMemberLookup> EmitAttrT_368;
        static_cast<EmitAttrT_368 *>(p)->EmitAttrT_368::~Attribute();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> EmitAttrT_369;
        static_cast<EmitAttrT_369 *>(p)->EmitAttrT_369::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_370;
        static_cast<EmitAttrT_370 *>(p)->EmitAttrT_370::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_371;
        static_cast<EmitAttrT_371 *>(p)->EmitAttrT_371::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_372;
        static_cast<EmitAttrT_372 *>(p)->EmitAttrT_372::GetMemberCount();
    }
    {
        typedef UnsignedAttributeArray EmitAttrT_373;
        new (p) EmitAttrT_373(*static_cast<const EmitAttrT_373 *>(0));
    }
    {
        typedef UnsignedAttributeArray EmitAttrT_374;
        new (p) EmitAttrT_374(*static_cast<const EmitAttrT_374::T *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_375;
        static_cast<EmitAttrT_375 *>(p)->EmitAttrT_375::Set(*static_cast<const EmitAttrT_375::T *>(0));
    }
    {
        typedef UnsignedAttributeArray EmitAttrT_376;
        static_cast<EmitAttrT_376 *>(p)->EmitAttrT_376::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_377;
        static_cast<EmitAttrT_377 *>(p)->EmitAttrT_377::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_378;
        static_cast<EmitAttrT_378 *>(p)->EmitAttrT_378::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_379;
        new (p) EmitAttrT_379(*static_cast<ECBase::ECDynArray<PartyTacticEntry *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_380;
        new (p) EmitAttrT_380(*static_cast<const EmitAttrT_380 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_381;
        static_cast<EmitAttrT_381 *>(p)->EmitAttrT_381::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_382;
        static_cast<EmitAttrT_382 *>(p)->EmitAttrT_382::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_383;
        static_cast<EmitAttrT_383 *>(p)->EmitAttrT_383::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_384;
        static_cast<EmitAttrT_384 *>(p)->EmitAttrT_384::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef FloatAttributeArray EmitAttrT_385;
        new (p) EmitAttrT_385(*static_cast<const EmitAttrT_385 *>(0));
    }
    {
        typedef FloatAttributeArray EmitAttrT_386;
        new (p) EmitAttrT_386(*static_cast<const EmitAttrT_386::T *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                                     SmartData::IndexedMemberLookup>
            EmitAttrT_387;
        static_cast<EmitAttrT_387 *>(p)->EmitAttrT_387::Set(*static_cast<const EmitAttrT_387::T *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_388;
        new (p) EmitAttrT_388(*static_cast<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> const *>(0));
    }
    {
        typedef FloatAttributeArray EmitAttrT_389;
        static_cast<EmitAttrT_389 *>(p)->EmitAttrT_389::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup>
            EmitAttrT_390;
        new (p) EmitAttrT_390(*static_cast<const EmitAttrT_390 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_391;
        static_cast<EmitAttrT_391 *>(p)->EmitAttrT_391::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_392;
        static_cast<EmitAttrT_392 *>(p)->EmitAttrT_392::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_393;
        new (p) EmitAttrT_393(*static_cast<ECBase::ECDynArray<CCWayPoint *> const *>(0));
    }
    {
        typedef SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup> EmitAttrT_394;
        static_cast<EmitAttrT_394 *>(p)->EmitAttrT_394::~Attribute();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_395;
        static_cast<EmitAttrT_395 *>(p)->EmitAttrT_395::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_396;
        static_cast<EmitAttrT_396 *>(p)->EmitAttrT_396::RemoveMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> EmitAttrT_397;
        static_cast<EmitAttrT_397 *>(p)->EmitAttrT_397::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_398;
        static_cast<EmitAttrT_398 *>(p)->EmitAttrT_398::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_399;
        static_cast<EmitAttrT_399 *>(p)->EmitAttrT_399::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_400;
        static_cast<EmitAttrT_400 *>(p)->EmitAttrT_400::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_401;
        static_cast<EmitAttrT_401 *>(p)->EmitAttrT_401::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_402;
        new (p) EmitAttrT_402(*static_cast<ECBase::ECDynArray<MapLocation *> const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_403;
        new (p) EmitAttrT_403(*static_cast<ECBase::ECDynArray<MapTravelPoint *> const *>(0));
    }
    {
        typedef TlkAttribute EmitAttrT_404;
        static_cast<EmitAttrT_404 *>(p)->EmitAttrT_404::GetText();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup> EmitAttrT_405;
        static_cast<EmitAttrT_405 *>(p)->EmitAttrT_405::Set(*static_cast<const ECBase::ECDynArray<int> *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>
            EmitAttrT_406;
        static_cast<EmitAttrT_406 *>(p)->EmitAttrT_406::Set(
            *static_cast<const ECBase::ECDynArray<GUI::HighlightInfo *> *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_407;
        static_cast<EmitAttrT_407 *>(p)->EmitAttrT_407::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_408;
        static_cast<EmitAttrT_408 *>(p)->EmitAttrT_408::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_409;
        static_cast<EmitAttrT_409 *>(p)->EmitAttrT_409::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_410;
        static_cast<EmitAttrT_410 *>(p)->EmitAttrT_410::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_411;
        static_cast<EmitAttrT_411 *>(p)->EmitAttrT_411::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_412;
        static_cast<EmitAttrT_412 *>(p)->EmitAttrT_412::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_413;
        static_cast<EmitAttrT_413 *>(p)->EmitAttrT_413::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_414;
        static_cast<EmitAttrT_414 *>(p)->EmitAttrT_414::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_415;
        static_cast<EmitAttrT_415 *>(p)->EmitAttrT_415::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_416;
        static_cast<EmitAttrT_416 *>(p)->EmitAttrT_416::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_417;
        static_cast<EmitAttrT_417 *>(p)->EmitAttrT_417::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_418;
        static_cast<EmitAttrT_418 *>(p)->EmitAttrT_418::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_419;
        static_cast<EmitAttrT_419 *>(p)->EmitAttrT_419::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_420;
        static_cast<EmitAttrT_420 *>(p)->EmitAttrT_420::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_421;
        static_cast<EmitAttrT_421 *>(p)->EmitAttrT_421::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_422;
        static_cast<EmitAttrT_422 *>(p)->EmitAttrT_422::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_423;
        static_cast<EmitAttrT_423 *>(p)->EmitAttrT_423::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_424;
        static_cast<EmitAttrT_424 *>(p)->EmitAttrT_424::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_425;
        static_cast<EmitAttrT_425 *>(p)->EmitAttrT_425::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_426;
        static_cast<EmitAttrT_426 *>(p)->EmitAttrT_426::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_427;
        static_cast<EmitAttrT_427 *>(p)->EmitAttrT_427::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_428;
        static_cast<EmitAttrT_428 *>(p)->EmitAttrT_428::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_429;
        static_cast<EmitAttrT_429 *>(p)->EmitAttrT_429::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_430;
        static_cast<EmitAttrT_430 *>(p)->EmitAttrT_430::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_431;
        static_cast<EmitAttrT_431 *>(p)->EmitAttrT_431::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_432;
        static_cast<EmitAttrT_432 *>(p)->EmitAttrT_432::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_433;
        static_cast<EmitAttrT_433 *>(p)->EmitAttrT_433::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_434;
        static_cast<EmitAttrT_434 *>(p)->EmitAttrT_434::GetMemberCount();
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_435;
        static_cast<EmitAttrT_435 *>(p)->EmitAttrT_435::GetOwner();
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_436;
        static_cast<EmitAttrT_436 *>(p)->EmitAttrT_436::GetOwner();
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_437;
        static_cast<EmitAttrT_437 *>(p)->EmitAttrT_437::GetOwner();
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_438;
        static_cast<EmitAttrT_438 *>(p)->EmitAttrT_438::GetOwner();
    }
    {
        typedef SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_439;
        static_cast<EmitAttrT_439 *>(p)->EmitAttrT_439::GetOwner();
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_440;
        static_cast<EmitAttrT_440 *>(p)->EmitAttrT_440::GetOwner();
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_441;
        static_cast<EmitAttrT_441 *>(p)->EmitAttrT_441::GetOwner();
    }
    {
        typedef SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_442;
        static_cast<EmitAttrT_442 *>(p)->EmitAttrT_442::GetOwner();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_443;
        static_cast<EmitAttrT_443 *>(p)->EmitAttrT_443::GetOwner();
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_444;
        static_cast<EmitAttrT_444 *>(p)->EmitAttrT_444::GetOwner();
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_445;
        static_cast<EmitAttrT_445 *>(p)->EmitAttrT_445::GetOwner();
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_446;
        static_cast<EmitAttrT_446 *>(p)->EmitAttrT_446::GetOwner();
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_447;
        static_cast<EmitAttrT_447 *>(p)->EmitAttrT_447::GetOwner();
    }
    {
        typedef SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_448;
        static_cast<EmitAttrT_448 *>(p)->EmitAttrT_448::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_449;
        static_cast<EmitAttrT_449 *>(p)->EmitAttrT_449::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_450;
        static_cast<EmitAttrT_450 *>(p)->EmitAttrT_450::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_451;
        static_cast<EmitAttrT_451 *>(p)->EmitAttrT_451::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_452;
        static_cast<EmitAttrT_452 *>(p)->EmitAttrT_452::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_453;
        static_cast<EmitAttrT_453 *>(p)->EmitAttrT_453::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_454;
        static_cast<EmitAttrT_454 *>(p)->EmitAttrT_454::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_455;
        static_cast<EmitAttrT_455 *>(p)->EmitAttrT_455::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_456;
        static_cast<EmitAttrT_456 *>(p)->EmitAttrT_456::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_457;
        static_cast<EmitAttrT_457 *>(p)->EmitAttrT_457::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_458;
        static_cast<EmitAttrT_458 *>(p)->EmitAttrT_458::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_459;
        static_cast<EmitAttrT_459 *>(p)->EmitAttrT_459::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_460;
        static_cast<EmitAttrT_460 *>(p)->EmitAttrT_460::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_461;
        static_cast<EmitAttrT_461 *>(p)->EmitAttrT_461::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_462;
        static_cast<EmitAttrT_462 *>(p)->EmitAttrT_462::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_463;
        static_cast<EmitAttrT_463 *>(p)->EmitAttrT_463::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_464;
        static_cast<EmitAttrT_464 *>(p)->EmitAttrT_464::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_465;
        static_cast<EmitAttrT_465 *>(p)->EmitAttrT_465::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_466;
        static_cast<EmitAttrT_466 *>(p)->EmitAttrT_466::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_467;
        static_cast<EmitAttrT_467 *>(p)->EmitAttrT_467::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_468;
        static_cast<EmitAttrT_468 *>(p)->EmitAttrT_468::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_469;
        static_cast<EmitAttrT_469 *>(p)->EmitAttrT_469::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_470;
        static_cast<EmitAttrT_470 *>(p)->EmitAttrT_470::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_471;
        static_cast<EmitAttrT_471 *>(p)->EmitAttrT_471::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_472;
        static_cast<EmitAttrT_472 *>(p)->EmitAttrT_472::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_473;
        static_cast<EmitAttrT_473 *>(p)->EmitAttrT_473::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_474;
        static_cast<EmitAttrT_474 *>(p)->EmitAttrT_474::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_475;
        static_cast<EmitAttrT_475 *>(p)->EmitAttrT_475::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_476;
        static_cast<EmitAttrT_476 *>(p)->EmitAttrT_476::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_477;
        static_cast<EmitAttrT_477 *>(p)->EmitAttrT_477::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_478;
        static_cast<EmitAttrT_478 *>(p)->EmitAttrT_478::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_479;
        static_cast<EmitAttrT_479 *>(p)->EmitAttrT_479::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_480;
        static_cast<EmitAttrT_480 *>(p)->EmitAttrT_480::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_481;
        static_cast<EmitAttrT_481 *>(p)->EmitAttrT_481::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_482;
        static_cast<EmitAttrT_482 *>(p)->EmitAttrT_482::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_483;
        static_cast<EmitAttrT_483 *>(p)->EmitAttrT_483::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_484;
        static_cast<EmitAttrT_484 *>(p)->EmitAttrT_484::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_485;
        static_cast<EmitAttrT_485 *>(p)->EmitAttrT_485::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_486;
        static_cast<EmitAttrT_486 *>(p)->EmitAttrT_486::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_487;
        static_cast<EmitAttrT_487 *>(p)->EmitAttrT_487::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_488;
        static_cast<EmitAttrT_488 *>(p)->EmitAttrT_488::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_489;
        static_cast<EmitAttrT_489 *>(p)->EmitAttrT_489::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_490;
        static_cast<EmitAttrT_490 *>(p)->EmitAttrT_490::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_491;
        static_cast<EmitAttrT_491 *>(p)->EmitAttrT_491::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_492;
        static_cast<EmitAttrT_492 *>(p)->EmitAttrT_492::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_493;
        static_cast<EmitAttrT_493 *>(p)->EmitAttrT_493::GetOwner();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_494;
        static_cast<EmitAttrT_494 *>(p)->EmitAttrT_494::GetOwner();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_495;
        static_cast<EmitAttrT_495 *>(p)->EmitAttrT_495::GetOwner();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_496;
        static_cast<EmitAttrT_496 *>(p)->EmitAttrT_496::GetOwner();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_497;
        static_cast<EmitAttrT_497 *>(p)->EmitAttrT_497::GetOwner();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                                    SmartData::InternalStorage, SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_498;
        static_cast<EmitAttrT_498 *>(p)->EmitAttrT_498::GetOwner();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                    SmartData::InternalStorage, SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_499;
        static_cast<EmitAttrT_499 *>(p)->EmitAttrT_499::GetOwner();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_500;
        static_cast<EmitAttrT_500 *>(p)->EmitAttrT_500::GetOwner();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_501;
        static_cast<EmitAttrT_501 *>(p)->EmitAttrT_501::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_502;
        static_cast<EmitAttrT_502 *>(p)->EmitAttrT_502::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_503;
        static_cast<EmitAttrT_503 *>(p)->EmitAttrT_503::GetOwner();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_504;
        static_cast<EmitAttrT_504 *>(p)->EmitAttrT_504::GetOwner();
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_505;
        static_cast<EmitAttrT_505 *>(p)->EmitAttrT_505::GetOwner();
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_506;
        static_cast<EmitAttrT_506 *>(p)->EmitAttrT_506::GetOwner();
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_507;
        static_cast<EmitAttrT_507 *>(p)->EmitAttrT_507::RefreshData();
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_508;
        static_cast<EmitAttrT_508 *>(p)->EmitAttrT_508::RefreshData();
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_509;
        static_cast<EmitAttrT_509 *>(p)->EmitAttrT_509::RefreshData();
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_510;
        static_cast<EmitAttrT_510 *>(p)->EmitAttrT_510::RefreshData();
    }
    {
        typedef SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_511;
        static_cast<EmitAttrT_511 *>(p)->EmitAttrT_511::RefreshData();
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_512;
        static_cast<EmitAttrT_512 *>(p)->EmitAttrT_512::RefreshData();
    }
    {
        typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_513;
        static_cast<EmitAttrT_513 *>(p)->EmitAttrT_513::RefreshData();
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_514;
        static_cast<EmitAttrT_514 *>(p)->EmitAttrT_514::RefreshData();
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_515;
        static_cast<EmitAttrT_515 *>(p)->EmitAttrT_515::RefreshData();
    }
    {
        typedef SmartData::Attribute<Ability *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_516;
        static_cast<EmitAttrT_516 *>(p)->EmitAttrT_516::RefreshData();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_517;
        static_cast<EmitAttrT_517 *>(p)->EmitAttrT_517::RefreshData();
    }
    {
        typedef SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_518;
        static_cast<EmitAttrT_518 *>(p)->EmitAttrT_518::RefreshData();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_519;
        static_cast<EmitAttrT_519 *>(p)->EmitAttrT_519::RefreshData();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_520;
        static_cast<EmitAttrT_520 *>(p)->EmitAttrT_520::RefreshData();
    }
    {
        typedef SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_521;
        static_cast<EmitAttrT_521 *>(p)->EmitAttrT_521::RefreshData();
    }
    {
        typedef SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_522;
        static_cast<EmitAttrT_522 *>(p)->EmitAttrT_522::RefreshData();
    }
    {
        typedef SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_523;
        static_cast<EmitAttrT_523 *>(p)->EmitAttrT_523::RefreshData();
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_524;
        static_cast<EmitAttrT_524 *>(p)->EmitAttrT_524::RefreshData();
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_525;
        static_cast<EmitAttrT_525 *>(p)->EmitAttrT_525::RefreshData();
    }
    {
        typedef SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_526;
        static_cast<EmitAttrT_526 *>(p)->EmitAttrT_526::RefreshData();
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_527;
        static_cast<EmitAttrT_527 *>(p)->EmitAttrT_527::RefreshData();
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_528;
        static_cast<EmitAttrT_528 *>(p)->EmitAttrT_528::RefreshData();
    }
    {
        typedef SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_529;
        static_cast<EmitAttrT_529 *>(p)->EmitAttrT_529::RefreshData();
    }
    {
        typedef SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_530;
        static_cast<EmitAttrT_530 *>(p)->EmitAttrT_530::RefreshData();
    }
    {
        typedef SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_531;
        static_cast<EmitAttrT_531 *>(p)->EmitAttrT_531::RefreshData();
    }
    {
        typedef SmartData::Attribute<Money *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_532;
        static_cast<EmitAttrT_532 *>(p)->EmitAttrT_532::RefreshData();
    }
    {
        typedef SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_533;
        static_cast<EmitAttrT_533 *>(p)->EmitAttrT_533::RefreshData();
    }
    {
        typedef SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_534;
        static_cast<EmitAttrT_534 *>(p)->EmitAttrT_534::RefreshData();
    }
    {
        typedef SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_535;
        static_cast<EmitAttrT_535 *>(p)->EmitAttrT_535::RefreshData();
    }
    {
        typedef SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_536;
        static_cast<EmitAttrT_536 *>(p)->EmitAttrT_536::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_537;
        static_cast<EmitAttrT_537 *>(p)->EmitAttrT_537::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_538;
        static_cast<EmitAttrT_538 *>(p)->EmitAttrT_538::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_539;
        static_cast<EmitAttrT_539 *>(p)->EmitAttrT_539::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_540;
        static_cast<EmitAttrT_540 *>(p)->EmitAttrT_540::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_541;
        static_cast<EmitAttrT_541 *>(p)->EmitAttrT_541::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_542;
        static_cast<EmitAttrT_542 *>(p)->EmitAttrT_542::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_543;
        static_cast<EmitAttrT_543 *>(p)->EmitAttrT_543::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_544;
        static_cast<EmitAttrT_544 *>(p)->EmitAttrT_544::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_545;
        static_cast<EmitAttrT_545 *>(p)->EmitAttrT_545::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_546;
        static_cast<EmitAttrT_546 *>(p)->EmitAttrT_546::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_547;
        static_cast<EmitAttrT_547 *>(p)->EmitAttrT_547::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_548;
        static_cast<EmitAttrT_548 *>(p)->EmitAttrT_548::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_549;
        static_cast<EmitAttrT_549 *>(p)->EmitAttrT_549::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_550;
        static_cast<EmitAttrT_550 *>(p)->EmitAttrT_550::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_551;
        static_cast<EmitAttrT_551 *>(p)->EmitAttrT_551::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_552;
        static_cast<EmitAttrT_552 *>(p)->EmitAttrT_552::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_553;
        static_cast<EmitAttrT_553 *>(p)->EmitAttrT_553::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_554;
        static_cast<EmitAttrT_554 *>(p)->EmitAttrT_554::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_555;
        static_cast<EmitAttrT_555 *>(p)->EmitAttrT_555::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_556;
        static_cast<EmitAttrT_556 *>(p)->EmitAttrT_556::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_557;
        static_cast<EmitAttrT_557 *>(p)->EmitAttrT_557::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_558;
        static_cast<EmitAttrT_558 *>(p)->EmitAttrT_558::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_559;
        static_cast<EmitAttrT_559 *>(p)->EmitAttrT_559::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_560;
        static_cast<EmitAttrT_560 *>(p)->EmitAttrT_560::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_561;
        static_cast<EmitAttrT_561 *>(p)->EmitAttrT_561::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_562;
        static_cast<EmitAttrT_562 *>(p)->EmitAttrT_562::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_563;
        static_cast<EmitAttrT_563 *>(p)->EmitAttrT_563::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_564;
        static_cast<EmitAttrT_564 *>(p)->EmitAttrT_564::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_565;
        static_cast<EmitAttrT_565 *>(p)->EmitAttrT_565::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_566;
        static_cast<EmitAttrT_566 *>(p)->EmitAttrT_566::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_567;
        static_cast<EmitAttrT_567 *>(p)->EmitAttrT_567::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_568;
        static_cast<EmitAttrT_568 *>(p)->EmitAttrT_568::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_569;
        static_cast<EmitAttrT_569 *>(p)->EmitAttrT_569::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_570;
        static_cast<EmitAttrT_570 *>(p)->EmitAttrT_570::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_571;
        static_cast<EmitAttrT_571 *>(p)->EmitAttrT_571::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_572;
        static_cast<EmitAttrT_572 *>(p)->EmitAttrT_572::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_573;
        static_cast<EmitAttrT_573 *>(p)->EmitAttrT_573::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_574;
        static_cast<EmitAttrT_574 *>(p)->EmitAttrT_574::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_575;
        static_cast<EmitAttrT_575 *>(p)->EmitAttrT_575::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_576;
        static_cast<EmitAttrT_576 *>(p)->EmitAttrT_576::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_577;
        static_cast<EmitAttrT_577 *>(p)->EmitAttrT_577::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_578;
        static_cast<EmitAttrT_578 *>(p)->EmitAttrT_578::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_579;
        static_cast<EmitAttrT_579 *>(p)->EmitAttrT_579::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_580;
        static_cast<EmitAttrT_580 *>(p)->EmitAttrT_580::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_581;
        static_cast<EmitAttrT_581 *>(p)->EmitAttrT_581::RefreshData();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_582;
        static_cast<EmitAttrT_582 *>(p)->EmitAttrT_582::RefreshData();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_583;
        static_cast<EmitAttrT_583 *>(p)->EmitAttrT_583::RefreshData();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_584;
        static_cast<EmitAttrT_584 *>(p)->EmitAttrT_584::RefreshData();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_585;
        static_cast<EmitAttrT_585 *>(p)->EmitAttrT_585::RefreshData();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                                    SmartData::InternalStorage, SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_586;
        static_cast<EmitAttrT_586 *>(p)->EmitAttrT_586::RefreshData();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                    SmartData::InternalStorage, SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_587;
        static_cast<EmitAttrT_587 *>(p)->EmitAttrT_587::RefreshData();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_588;
        static_cast<EmitAttrT_588 *>(p)->EmitAttrT_588::RefreshData();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_589;
        static_cast<EmitAttrT_589 *>(p)->EmitAttrT_589::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_590;
        static_cast<EmitAttrT_590 *>(p)->EmitAttrT_590::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_591;
        static_cast<EmitAttrT_591 *>(p)->EmitAttrT_591::RefreshData();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_592;
        static_cast<EmitAttrT_592 *>(p)->EmitAttrT_592::RefreshData();
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_593;
        static_cast<EmitAttrT_593 *>(p)->EmitAttrT_593::RefreshData();
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_594;
        static_cast<EmitAttrT_594 *>(p)->EmitAttrT_594::RefreshData();
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_595;
        static_cast<EmitAttrT_595 *>(p)->EmitAttrT_595::vf20();
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_596;
        static_cast<EmitAttrT_596 *>(p)->EmitAttrT_596::vf20();
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_597;
        static_cast<EmitAttrT_597 *>(p)->EmitAttrT_597::vf20();
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_598;
        static_cast<EmitAttrT_598 *>(p)->EmitAttrT_598::vf20();
    }
    {
        typedef SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_599;
        static_cast<EmitAttrT_599 *>(p)->EmitAttrT_599::vf20();
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_600;
        static_cast<EmitAttrT_600 *>(p)->EmitAttrT_600::vf20();
    }
    {
        typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_601;
        static_cast<EmitAttrT_601 *>(p)->EmitAttrT_601::vf20();
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_602;
        static_cast<EmitAttrT_602 *>(p)->EmitAttrT_602::vf20();
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_603;
        static_cast<EmitAttrT_603 *>(p)->EmitAttrT_603::vf20();
    }
    {
        typedef SmartData::Attribute<Ability *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_604;
        static_cast<EmitAttrT_604 *>(p)->EmitAttrT_604::vf20();
    }
    {
        typedef SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_605;
        static_cast<EmitAttrT_605 *>(p)->EmitAttrT_605::vf20();
    }
    {
        typedef SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_606;
        static_cast<EmitAttrT_606 *>(p)->EmitAttrT_606::vf20();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_607;
        static_cast<EmitAttrT_607 *>(p)->EmitAttrT_607::vf20();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_608;
        static_cast<EmitAttrT_608 *>(p)->EmitAttrT_608::vf20();
    }
    {
        typedef SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_609;
        static_cast<EmitAttrT_609 *>(p)->EmitAttrT_609::vf20();
    }
    {
        typedef SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_610;
        static_cast<EmitAttrT_610 *>(p)->EmitAttrT_610::vf20();
    }
    {
        typedef SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_611;
        static_cast<EmitAttrT_611 *>(p)->EmitAttrT_611::vf20();
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_612;
        static_cast<EmitAttrT_612 *>(p)->EmitAttrT_612::vf20();
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_613;
        static_cast<EmitAttrT_613 *>(p)->EmitAttrT_613::vf20();
    }
    {
        typedef SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_614;
        static_cast<EmitAttrT_614 *>(p)->EmitAttrT_614::vf20();
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_615;
        static_cast<EmitAttrT_615 *>(p)->EmitAttrT_615::vf20();
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_616;
        static_cast<EmitAttrT_616 *>(p)->EmitAttrT_616::vf20();
    }
    {
        typedef SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_617;
        static_cast<EmitAttrT_617 *>(p)->EmitAttrT_617::vf20();
    }
    {
        typedef SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_618;
        static_cast<EmitAttrT_618 *>(p)->EmitAttrT_618::vf20();
    }
    {
        typedef SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_619;
        static_cast<EmitAttrT_619 *>(p)->EmitAttrT_619::vf20();
    }
    {
        typedef SmartData::Attribute<Money *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_620;
        static_cast<EmitAttrT_620 *>(p)->EmitAttrT_620::vf20();
    }
    {
        typedef SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_621;
        static_cast<EmitAttrT_621 *>(p)->EmitAttrT_621::vf20();
    }
    {
        typedef SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_622;
        static_cast<EmitAttrT_622 *>(p)->EmitAttrT_622::vf20();
    }
    {
        typedef SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_623;
        static_cast<EmitAttrT_623 *>(p)->EmitAttrT_623::vf20();
    }
    {
        typedef SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_624;
        static_cast<EmitAttrT_624 *>(p)->EmitAttrT_624::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_625;
        static_cast<EmitAttrT_625 *>(p)->EmitAttrT_625::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_626;
        static_cast<EmitAttrT_626 *>(p)->EmitAttrT_626::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_627;
        static_cast<EmitAttrT_627 *>(p)->EmitAttrT_627::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_628;
        static_cast<EmitAttrT_628 *>(p)->EmitAttrT_628::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_629;
        static_cast<EmitAttrT_629 *>(p)->EmitAttrT_629::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_630;
        static_cast<EmitAttrT_630 *>(p)->EmitAttrT_630::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_631;
        static_cast<EmitAttrT_631 *>(p)->EmitAttrT_631::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_632;
        static_cast<EmitAttrT_632 *>(p)->EmitAttrT_632::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_633;
        static_cast<EmitAttrT_633 *>(p)->EmitAttrT_633::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_634;
        static_cast<EmitAttrT_634 *>(p)->EmitAttrT_634::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_635;
        static_cast<EmitAttrT_635 *>(p)->EmitAttrT_635::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_636;
        static_cast<EmitAttrT_636 *>(p)->EmitAttrT_636::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_637;
        static_cast<EmitAttrT_637 *>(p)->EmitAttrT_637::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_638;
        static_cast<EmitAttrT_638 *>(p)->EmitAttrT_638::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_639;
        static_cast<EmitAttrT_639 *>(p)->EmitAttrT_639::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_640;
        static_cast<EmitAttrT_640 *>(p)->EmitAttrT_640::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_641;
        static_cast<EmitAttrT_641 *>(p)->EmitAttrT_641::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_642;
        static_cast<EmitAttrT_642 *>(p)->EmitAttrT_642::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_643;
        static_cast<EmitAttrT_643 *>(p)->EmitAttrT_643::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_644;
        static_cast<EmitAttrT_644 *>(p)->EmitAttrT_644::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_645;
        static_cast<EmitAttrT_645 *>(p)->EmitAttrT_645::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_646;
        static_cast<EmitAttrT_646 *>(p)->EmitAttrT_646::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_647;
        static_cast<EmitAttrT_647 *>(p)->EmitAttrT_647::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_648;
        static_cast<EmitAttrT_648 *>(p)->EmitAttrT_648::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_649;
        static_cast<EmitAttrT_649 *>(p)->EmitAttrT_649::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_650;
        static_cast<EmitAttrT_650 *>(p)->EmitAttrT_650::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_651;
        static_cast<EmitAttrT_651 *>(p)->EmitAttrT_651::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_652;
        static_cast<EmitAttrT_652 *>(p)->EmitAttrT_652::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_653;
        static_cast<EmitAttrT_653 *>(p)->EmitAttrT_653::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_654;
        static_cast<EmitAttrT_654 *>(p)->EmitAttrT_654::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_655;
        static_cast<EmitAttrT_655 *>(p)->EmitAttrT_655::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_656;
        static_cast<EmitAttrT_656 *>(p)->EmitAttrT_656::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_657;
        static_cast<EmitAttrT_657 *>(p)->EmitAttrT_657::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_658;
        static_cast<EmitAttrT_658 *>(p)->EmitAttrT_658::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_659;
        static_cast<EmitAttrT_659 *>(p)->EmitAttrT_659::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_660;
        static_cast<EmitAttrT_660 *>(p)->EmitAttrT_660::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_661;
        static_cast<EmitAttrT_661 *>(p)->EmitAttrT_661::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_662;
        static_cast<EmitAttrT_662 *>(p)->EmitAttrT_662::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_663;
        static_cast<EmitAttrT_663 *>(p)->EmitAttrT_663::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_664;
        static_cast<EmitAttrT_664 *>(p)->EmitAttrT_664::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_665;
        static_cast<EmitAttrT_665 *>(p)->EmitAttrT_665::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_666;
        static_cast<EmitAttrT_666 *>(p)->EmitAttrT_666::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_667;
        static_cast<EmitAttrT_667 *>(p)->EmitAttrT_667::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_668;
        static_cast<EmitAttrT_668 *>(p)->EmitAttrT_668::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_669;
        static_cast<EmitAttrT_669 *>(p)->EmitAttrT_669::vf20();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_670;
        static_cast<EmitAttrT_670 *>(p)->EmitAttrT_670::vf20();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_671;
        static_cast<EmitAttrT_671 *>(p)->EmitAttrT_671::vf20();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_672;
        static_cast<EmitAttrT_672 *>(p)->EmitAttrT_672::vf20();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_673;
        static_cast<EmitAttrT_673 *>(p)->EmitAttrT_673::vf20();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                                    SmartData::InternalStorage, SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_674;
        static_cast<EmitAttrT_674 *>(p)->EmitAttrT_674::vf20();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                    SmartData::InternalStorage, SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_675;
        static_cast<EmitAttrT_675 *>(p)->EmitAttrT_675::vf20();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_676;
        static_cast<EmitAttrT_676 *>(p)->EmitAttrT_676::vf20();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_677;
        static_cast<EmitAttrT_677 *>(p)->EmitAttrT_677::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_678;
        static_cast<EmitAttrT_678 *>(p)->EmitAttrT_678::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_679;
        static_cast<EmitAttrT_679 *>(p)->EmitAttrT_679::vf20();
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_680;
        static_cast<EmitAttrT_680 *>(p)->EmitAttrT_680::vf20();
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_681;
        static_cast<EmitAttrT_681 *>(p)->EmitAttrT_681::vf20();
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_682;
        static_cast<EmitAttrT_682 *>(p)->EmitAttrT_682::vf20();
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_683;
        static_cast<EmitAttrT_683 *>(p)->EmitAttrT_683::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_684;
        static_cast<EmitAttrT_684 *>(p)->EmitAttrT_684::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_685;
        static_cast<EmitAttrT_685 *>(p)->EmitAttrT_685::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_686;
        static_cast<EmitAttrT_686 *>(p)->EmitAttrT_686::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_687;
        static_cast<EmitAttrT_687 *>(p)->EmitAttrT_687::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_688;
        static_cast<EmitAttrT_688 *>(p)->EmitAttrT_688::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_689;
        static_cast<EmitAttrT_689 *>(p)->EmitAttrT_689::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_690;
        static_cast<EmitAttrT_690 *>(p)->EmitAttrT_690::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_691;
        static_cast<EmitAttrT_691 *>(p)->EmitAttrT_691::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_692;
        static_cast<EmitAttrT_692 *>(p)->EmitAttrT_692::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_693;
        static_cast<EmitAttrT_693 *>(p)->EmitAttrT_693::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_694;
        static_cast<EmitAttrT_694 *>(p)->EmitAttrT_694::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_695;
        static_cast<EmitAttrT_695 *>(p)->EmitAttrT_695::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_696;
        static_cast<EmitAttrT_696 *>(p)->EmitAttrT_696::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_697;
        static_cast<EmitAttrT_697 *>(p)->EmitAttrT_697::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_698;
        static_cast<EmitAttrT_698 *>(p)->EmitAttrT_698::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_699;
        static_cast<EmitAttrT_699 *>(p)->EmitAttrT_699::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_700;
        static_cast<EmitAttrT_700 *>(p)->EmitAttrT_700::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_701;
        static_cast<EmitAttrT_701 *>(p)->EmitAttrT_701::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_702;
        static_cast<EmitAttrT_702 *>(p)->EmitAttrT_702::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_703;
        static_cast<EmitAttrT_703 *>(p)->EmitAttrT_703::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_704;
        static_cast<EmitAttrT_704 *>(p)->EmitAttrT_704::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_705;
        static_cast<EmitAttrT_705 *>(p)->EmitAttrT_705::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_706;
        static_cast<EmitAttrT_706 *>(p)->EmitAttrT_706::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_707;
        static_cast<EmitAttrT_707 *>(p)->EmitAttrT_707::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_708;
        static_cast<EmitAttrT_708 *>(p)->EmitAttrT_708::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_709;
        static_cast<EmitAttrT_709 *>(p)->EmitAttrT_709::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_710;
        static_cast<EmitAttrT_710 *>(p)->EmitAttrT_710::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_711;
        static_cast<EmitAttrT_711 *>(p)->EmitAttrT_711::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_712;
        static_cast<EmitAttrT_712 *>(p)->EmitAttrT_712::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_713;
        static_cast<EmitAttrT_713 *>(p)->EmitAttrT_713::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_714;
        static_cast<EmitAttrT_714 *>(p)->EmitAttrT_714::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_715;
        static_cast<EmitAttrT_715 *>(p)->EmitAttrT_715::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_716;
        static_cast<EmitAttrT_716 *>(p)->EmitAttrT_716::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_717;
        static_cast<EmitAttrT_717 *>(p)->EmitAttrT_717::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_718;
        static_cast<EmitAttrT_718 *>(p)->EmitAttrT_718::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_719;
        static_cast<EmitAttrT_719 *>(p)->EmitAttrT_719::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_720;
        static_cast<EmitAttrT_720 *>(p)->EmitAttrT_720::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_721;
        static_cast<EmitAttrT_721 *>(p)->EmitAttrT_721::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_722;
        static_cast<EmitAttrT_722 *>(p)->EmitAttrT_722::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_723;
        static_cast<EmitAttrT_723 *>(p)->EmitAttrT_723::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_724;
        static_cast<EmitAttrT_724 *>(p)->EmitAttrT_724::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_725;
        static_cast<EmitAttrT_725 *>(p)->EmitAttrT_725::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_726;
        static_cast<EmitAttrT_726 *>(p)->EmitAttrT_726::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_727;
        static_cast<EmitAttrT_727 *>(p)->EmitAttrT_727::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_728;
        static_cast<EmitAttrT_728 *>(p)->EmitAttrT_728::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_729;
        static_cast<EmitAttrT_729 *>(p)->EmitAttrT_729::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_730;
        static_cast<EmitAttrT_730 *>(p)->EmitAttrT_730::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_731;
        static_cast<EmitAttrT_731 *>(p)->EmitAttrT_731::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_732;
        static_cast<EmitAttrT_732 *>(p)->EmitAttrT_732::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_733;
        static_cast<EmitAttrT_733 *>(p)->EmitAttrT_733::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_734;
        static_cast<EmitAttrT_734 *>(p)->EmitAttrT_734::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_735;
        static_cast<EmitAttrT_735 *>(p)->EmitAttrT_735::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_736;
        static_cast<EmitAttrT_736 *>(p)->EmitAttrT_736::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_737;
        static_cast<EmitAttrT_737 *>(p)->EmitAttrT_737::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_738;
        static_cast<EmitAttrT_738 *>(p)->EmitAttrT_738::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_739;
        static_cast<EmitAttrT_739 *>(p)->EmitAttrT_739::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_740;
        static_cast<EmitAttrT_740 *>(p)->EmitAttrT_740::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_741;
        static_cast<EmitAttrT_741 *>(p)->EmitAttrT_741::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_742;
        static_cast<EmitAttrT_742 *>(p)->EmitAttrT_742::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_743;
        static_cast<EmitAttrT_743 *>(p)->EmitAttrT_743::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_744;
        static_cast<EmitAttrT_744 *>(p)->EmitAttrT_744::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_745;
        static_cast<EmitAttrT_745 *>(p)->EmitAttrT_745::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_746;
        static_cast<EmitAttrT_746 *>(p)->EmitAttrT_746::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_747;
        static_cast<EmitAttrT_747 *>(p)->EmitAttrT_747::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_748;
        static_cast<EmitAttrT_748 *>(p)->EmitAttrT_748::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_749;
        static_cast<EmitAttrT_749 *>(p)->EmitAttrT_749::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_750;
        static_cast<EmitAttrT_750 *>(p)->EmitAttrT_750::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_751;
        static_cast<EmitAttrT_751 *>(p)->EmitAttrT_751::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_752;
        static_cast<EmitAttrT_752 *>(p)->EmitAttrT_752::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_753;
        static_cast<EmitAttrT_753 *>(p)->EmitAttrT_753::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_754;
        static_cast<EmitAttrT_754 *>(p)->EmitAttrT_754::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_755;
        static_cast<EmitAttrT_755 *>(p)->EmitAttrT_755::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_756;
        static_cast<EmitAttrT_756 *>(p)->EmitAttrT_756::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_757;
        static_cast<EmitAttrT_757 *>(p)->EmitAttrT_757::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_758;
        static_cast<EmitAttrT_758 *>(p)->EmitAttrT_758::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_759;
        static_cast<EmitAttrT_759 *>(p)->EmitAttrT_759::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_760;
        static_cast<EmitAttrT_760 *>(p)->EmitAttrT_760::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_761;
        static_cast<EmitAttrT_761 *>(p)->EmitAttrT_761::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_762;
        static_cast<EmitAttrT_762 *>(p)->EmitAttrT_762::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_763;
        static_cast<EmitAttrT_763 *>(p)->EmitAttrT_763::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_764;
        static_cast<EmitAttrT_764 *>(p)->EmitAttrT_764::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_765;
        static_cast<EmitAttrT_765 *>(p)->EmitAttrT_765::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_766;
        static_cast<EmitAttrT_766 *>(p)->EmitAttrT_766::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_767;
        static_cast<EmitAttrT_767 *>(p)->EmitAttrT_767::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_768;
        static_cast<EmitAttrT_768 *>(p)->EmitAttrT_768::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_769;
        static_cast<EmitAttrT_769 *>(p)->EmitAttrT_769::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_770;
        static_cast<EmitAttrT_770 *>(p)->EmitAttrT_770::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_771;
        static_cast<EmitAttrT_771 *>(p)->EmitAttrT_771::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_772;
        static_cast<EmitAttrT_772 *>(p)->EmitAttrT_772::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_773;
        static_cast<EmitAttrT_773 *>(p)->EmitAttrT_773::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
            SmartData::IndexedMemberLookup>
            EmitAttrT_774;
        new (p) EmitAttrT_774(
            *static_cast<
                ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > const *>(
                0));
    }
    {
        typedef ObjectIDAttribute EmitAttrT_775;
        static_cast<EmitAttrT_775 *>(p)->EmitAttrT_775::~Attribute();
    }
    {
        typedef ObjectIDAttribute EmitAttrT_776;
        new (p) EmitAttrT_776(*static_cast<const EmitAttrT_776 *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_777;
        static_cast<EmitAttrT_777 *>(p)->EmitAttrT_777::HasMember(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_778;
        static_cast<EmitAttrT_778 *>(p)->EmitAttrT_778::GetMemberId(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_779;
        static_cast<EmitAttrT_779 *>(p)->EmitAttrT_779::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_780;
        static_cast<EmitAttrT_780 *>(p)->EmitAttrT_780::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_781;
        static_cast<EmitAttrT_781 *>(p)->EmitAttrT_781::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_782;
        static_cast<EmitAttrT_782 *>(p)->EmitAttrT_782::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_783;
        static_cast<EmitAttrT_783 *>(p)->EmitAttrT_783::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                                    SmartData::InternalStorage, SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_784;
        static_cast<EmitAttrT_784 *>(p)->EmitAttrT_784::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                    SmartData::InternalStorage, SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_785;
        static_cast<EmitAttrT_785 *>(p)->EmitAttrT_785::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_786;
        static_cast<EmitAttrT_786 *>(p)->EmitAttrT_786::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_787;
        static_cast<EmitAttrT_787 *>(p)->EmitAttrT_787::SetMemberName(static_cast<void *>(0),
                                                                      static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_788;
        ECBase::ECDynArray<GUI::GUIScreenshotInfo *> *(EmitAttrT_788::*volatile fn)() =
            &EmitAttrT_788::GetValueAddressForChange;
        (void)fn;
    }
    {
        typedef std::vector<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > EmitAttrT_789;
        *static_cast<EmitAttrT_789 *>(p) = *static_cast<const EmitAttrT_789 *>(p);
    }
}
