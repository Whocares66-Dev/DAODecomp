#include "SmartData/TokenPath.h"
#include "SmartData/Attribute.h"

template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return this->value;
}

namespace SmartData
{
} // namespace SmartData

#include "AbilityGUIInfo.h"
#include "AbilityInstance.h"
#include "CCObject.h"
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
#include "Stub.h"
#include "TlkString.h"
#include "Convert.h"
#include <intrin.h>
#include <new>
#include <string>
#include <string.h>
#include <vector>
#include <windows.h>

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
bool operator==(const ECStringAttribute &a, const ECStringAttribute &b);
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
template __declspec(noinline) std::vector<FloatAttribute>::vector(const vector &);

template <>
__forceinline ECBase::ECDynArray<UnsignedAttribute>::ECDynArray(const ECDynArray &other)
    : std::vector<UnsignedAttribute>(other)
{
}

template <>
__forceinline ECBase::ECDynArray<FloatAttribute>::ECDynArray(const ECDynArray &other)
    : std::vector<FloatAttribute>(other)
{
}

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

class Alert;
class ArmyInfo;
class Backpack;
class CCCreature;
class CCCreatureStats;
class CCWayPoint;
class ChanterBoard;
class ChanterEntry;
class ClassRank;
class CodexEntry;
class CodexGroup;
class ConversationLine;
class ConversationRecord;
class EffectGUIInfo;
class HeroInfo;
class Inventory;
class ItemRepository;
class MapLocation;
class MapObject;
class MapTravelPoint;
class ModuleInfo;
class PartyMemberApproval;
class PlotGroup;
class PlotItems;
class PlotTip;
class PortraitProperties;
class PRCDownloadingContent;
class PRCInstalledContent;
class PRCOffer;
class Response;
class SaveFileInfo;
class Tutorial;

namespace GUI
{
class AppearanceSliderGroup;
template <class T> class AppearanceSlider;
class ChampionshipScoreboardEntry;
class GeneralScoreboardEntry;
class Ingredient;
class Recipe;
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

// FUNCTION: 0x00401D80 SmartData::IAttribute::~IAttribute
// FUNCTION: 0x00403280
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(ECBase::ECString const &value)
    : InternalStorage<ECBase::ECString>(value)
{
}

// FUNCTION: 0x00403310
template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00403380
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> *SmartData::Attribute<
    ECBase::ECString, SmartData::NoMemberLookup>::Set(const ECBase::ECString &text)
{
    if (this->value != const_cast<ECBase::ECString *>(&text))
    {
        this->value = text;
        // the observers through Observable's slot 3 (NotifyObservers), called by
        // member pointer: the vcall thunk 0x00868040
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x004033C0
template <> void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    ECBase::ECString local(*GetValueAddress());
    local = *(const ECBase::ECString *)text;
    Set(local);
}

// FUNCTION: 0x00403460
template <> void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    ECBase::ECString *p = (ECBase::ECString *)this->GetValueAddress();
    ECBase::ECString &(ECBase::ECString::*copy)(const ECBase::ECString &) = &ECBase::ECString::operator=;
    (((ECBase::ECString *)out)->*copy)(*p);
    return out;
}

// FUNCTION: 0x00403480
template <> ECBase::ECString SmartData::Attribute<ECBase::ECString>::GetText()
{
    ECBase::ECString result;
    result = *GetValueAddress();
    return result;
}

// FUNCTION: 0x004039F0
template <> SmartData::Attribute<int, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00403A50
template <> double SmartData::Attribute<int, SmartData::NoMemberLookup>::GetNumber()
{
    return (double)Get();
}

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

// FUNCTION: 0x00403260 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>,SmartData::NamedMemberLookup>::GetText
// FUNCTION: 0x00406000 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::GetMemberId
// FUNCTION: 0x00407230 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::HasMember
// FUNCTION: 0x005C6280 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::GetTypeTag
// FUNCTION: 0x006CD820 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::SetFromAttribute
// FUNCTION: 0x006EB1D0 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute *,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SmartData[::IAttribute]::NotifyObservers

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

// FUNCTION: 0x00413370
void SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup>::AddMember(unsigned int key, void *member)
{
    GetValueAddress()->Insert(key, static_cast<IAttribute *>(member));
    NotifyObservers();
}

// FUNCTION: 0x004133C0
template <> void SmartData::Attribute<int, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    int value = Get();
    String::TextToInt(*static_cast<const ECBase::ECString *>(text), &value);
    Set(value);
}

// VC8 emits this copy routine out of line for the named-member map.
typedef AttributeMembers::Base::_Mybase AttributeMemberHash;
// FUNCTION: 0x0040ABF0 stdext::_Hash::_Copy
template void AttributeMemberHash::_Copy(const AttributeMemberHash &);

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
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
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
SmartData::Attribute<bool, SmartData::NoMemberLookup>::Attribute(bool const &value) throw()
    : InternalStorage<bool>(value)
{
}

// FUNCTION: 0x004781D0
template <> SmartData::Attribute<bool, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00478230
template <> double SmartData::Attribute<bool, SmartData::NoMemberLookup>::GetNumber()
{
    char v = Get();
    if (v != 0)
    {
        return 1.0;
    }
    return 0.0;
}

// FUNCTION: 0x00489C40
template <> void SmartData::Attribute<bool, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    bool value = Get();
    ParseBoolFromWString(text, &value);
    Set(value);
}

// FUNCTION: 0x00489C80
template <> void *SmartData::Attribute<bool, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    unsigned char b = Get();
    FormatBoolToWString((bool *)&b, out);
    return out;
}

// FUNCTION: 0x0048D160
template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<bool>(other.value)
{
}

// FUNCTION: 0x0048D190
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECString>(other.value)
{
}

// FUNCTION: 0x004984E0
template <> SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00498550
template <> SmartData::Attribute<short, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004985C0
template <>
SmartData::Attribute<short, SmartData::NoMemberLookup> *SmartData::Attribute<short, SmartData::NoMemberLookup>::Set(
    short value)
{
    if (this->value != value)
    {
        this->value = value;
        // the observers through Observable's slot 3 (NotifyObservers), called by
        // member pointer: the vcall thunk 0x00868040
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x004985F0
template <> double SmartData::Attribute<short, SmartData::NoMemberLookup>::GetNumber()
{
    return (double)(int)Get();
}

// FUNCTION: 0x00498650
template <>
SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::Attribute(
    AbilityInstance *const &value) throw()
    : InternalStorage<AbilityInstance *>(value)
{
}

// FUNCTION: 0x00498680
template <>
SmartData::Attribute<short, SmartData::NoMemberLookup>::Attribute(short const &value) throw()
    : InternalStorage<short>(value)
{
}

// FUNCTION: 0x004A1D20
template <> void SmartData::Attribute<short, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    short value = Get();
    StringToValue<short>(*(const ECBase::ECString *)text, &value);
    Set(value);
}

// FUNCTION: 0x004A1D60
template <> void *SmartData::Attribute<short, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    short value = Get();
    ValueToString<short>(&value, (ECBase::ECString *)out);
    return out;
}

// FUNCTION: 0x004A9730
template <>
SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Attribute(unsigned int const &value) throw()
    : InternalStorage<unsigned int>(value)
{
}

// FUNCTION: 0x004A9770
template <> SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004A97D0
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup> *SmartData::Attribute<int, SmartData::NoMemberLookup>::Set(
    int value)
{
    if (this->value != value)
    {
        this->value = value;
        // the observers through Observable's slot 3 (NotifyObservers), called by
        // member pointer: the vcall thunk 0x00868040
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x004A97F0
template <> double SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::GetNumber()
{
    unsigned int v = (unsigned int)Get();
    return (double)v;
}

// FUNCTION: 0x004A98A0
bool SmartData::operator==(const ECStringAttribute &a, const ECStringAttribute &b)
{
    return ((ECBase::ECString *)((Stub *)&a)->GetAddress_0xC())
        ->operator==(*(const ECBase::ECString *)((Stub *)&b)->GetAddress_0xC());
}

// FUNCTION: 0x004AB810
template <> SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004AB8A0
template <>
SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004AB9A0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCInstalledContent *> >::GetMemberName(GetValueAddress(),
                                                                                                 key);
}

// FUNCTION: 0x004AB9C0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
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
SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004ABB30
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCDownloadingContent *> >::GetMemberName(GetValueAddress(),
                                                                                                   key);
}

// FUNCTION: 0x004ABB50
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>,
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
template <> SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004ABCC0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x004ABCE0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>,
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
template <> SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x004AC6B0
template <>
SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup>::Attribute(
    ECBase::ECDynArray<int> const &value)
    : InternalStorage<ECBase::ECDynArray<int> >(value)
{
}

// FUNCTION: 0x004AC730
template <>
SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup>::Attribute(
    ECBase::ECDynArray<ECBase::ECString> const &value)
    : InternalStorage<ECBase::ECDynArray<ECBase::ECString> >(value)
{
}

// FUNCTION: 0x004AC7B0
template <>
SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup> *SmartData::Attribute<
    ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup>::Set(const ECBase::ECDynArray<ECBase::ECString>
                                                                              &value)
{
    if (this->value != value)
    {
        this->value = value;
        // the observers through Observable's slot 3 (NotifyObservers), called by
        // member pointer: the vcall thunk 0x00868040
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x004AC900
template <>
SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PRCInstalledContent *> const &value)
    : InternalStorage<ECBase::ECDynArray<PRCInstalledContent *> >(value)
{
}

// FUNCTION: 0x004AC980
template <>
SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PRCDownloadingContent *> const &value)
    : InternalStorage<ECBase::ECDynArray<PRCDownloadingContent *> >(value)
{
}

// FUNCTION: 0x004ACA40
template <>
SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PRCOffer *> const &value)
    : InternalStorage<ECBase::ECDynArray<PRCOffer *> >(value)
{
}

// FUNCTION: 0x004AF620
template <>
SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PRCDownloadingContent *> >(other.value)
{
}

// FUNCTION: 0x004AF6A0
template <>
SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PRCOffer *> >(other.value)
{
}

// FUNCTION: 0x0053CC40
template <>
ECBase::ECString *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage>::Get()
    const
{
    return value;
}

// FUNCTION: 0x005C5A70
SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
                     SmartData::NamedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005C6250
template <>
SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::Attribute(
    SmartData::SmartObject *const &value) throw()
    : InternalStorage<SmartData::SmartObject *>(value)
{
}

// FUNCTION: 0x005C62A0
template <> SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005D62F0
template <>
SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::Attribute(unsigned int const &value) throw()
    : InternalStorage<unsigned int>(value)
{
}

// FUNCTION: 0x005D6330
template <> SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005D83A0
template <> SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005D8530
template <>
void *SmartData::Attribute<ECBase::ECDynArray<void *>, SmartData::IndexedPointerMemberLookup>::FindMember(
    unsigned int index)
{
    ECBase::ECDynArray<void *> *arr = (ECBase::ECDynArray<void *> *)((Stub *)this)->GetAddress_0xC();
    if (index < arr->size())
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
SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ModuleInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<ModuleInfo *> >(value)
{
}

// FUNCTION: 0x005D9540
template <>
SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<ModuleInfo *> >(other.value)
{
}

// FUNCTION: 0x005DDB90
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup>::Attribute(float const &value) throw()
    : InternalStorage<float>(value)
{
}

// FUNCTION: 0x005DDBC0
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup> *SmartData::Attribute<float, SmartData::NoMemberLookup>::Set(
    float value)
{
    if (this->value != value)
    {
        this->value = value;
        // through the vcall thunk 0x00868040 (Observable's slot 3)
        void (Messages::Observable::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (static_cast<ObserverNotification *>(this)->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x005DDC00
template <> double SmartData::Attribute<float, SmartData::NoMemberLookup>::GetNumber()
{
    return Get();
}

// FUNCTION: 0x005DDC10
template <> bool SmartData::Attribute<float, SmartData::NoMemberLookup>::SetFromAttribute(void *other)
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
template <> SmartData::Attribute<float, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005DDCD0
template <> TlkAttribute::Attribute(const TlkString &value) : InternalStorage<TlkString>(value)
{
}

// FUNCTION: 0x005DDD70
template <> void SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    LocString local(*GetValueAddress());
    local.SetText(*static_cast<const ECBase::ECString *>(text));
    Set(local);
}

// FUNCTION: 0x005DDE30
template <> void *SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    LocString *loc = (LocString *)this->GetValueAddress();
    void *text = loc->GetText();
    ((ECBase::ECString *)out)->operator=(*(ECBase::ECString *)text);
    return out;
}

// FUNCTION: 0x005DDEF0
template <> SmartData::Attribute<TlkString, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005DDF60
template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup> *SmartData::Attribute<
    TlkString, SmartData::NoMemberLookup>::Set(const LocString &value)
{
    if (this->value != value)
    {
        value.CopyTo(&this->value);
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x005DFDC0
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x005DFEC0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index)
{
    return IndexedMemberLookup<ECBase::ECDynArray<
        SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > >::GetMemberName(GetValueAddress(), index);
}

// FUNCTION: 0x005DFFB0
template <>
bool SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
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
        count = (reinterpret_cast<const char *>(array->RawLast()) - reinterpret_cast<const char *>(first)) /
                static_cast<int>(sizeof(T::value_type));
    }
    return index < count;
}

// FUNCTION: 0x005DFFF0
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                         SmartData::IndexedMemberLookup>::GetMemberCount()
{
    return this->value.InlineSize();
}

// FUNCTION: 0x005E0010
template <> void *SmartData::Attribute<SmartData::StringArray, SmartData::IndexedMemberLookup>::CreateMemberIterator()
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
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index)
{
    return IndexedMemberLookup<
        ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > >::GetMemberName(GetValueAddress(),
                                                                                                   index);
}

// FUNCTION: 0x005E0730
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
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
bool SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::HasMember(unsigned int index)
{
    int *p = (int *)this->GetValueAddress();
    return index < (p[1] == 0 ? 0u : (unsigned int)((p[2] - p[1]) >> 4));
}

// FUNCTION: 0x005E3800
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x005E3940
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x005E3E60
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x005E4020
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x005E4060
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, &values);
    Set(values);
}

// FUNCTION: 0x005E4C10
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, &values);
    Set(values);
}

// FUNCTION: 0x005E5350
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<float>(other.value)
{
}

// FUNCTION: 0x005E5A20
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > >(
          other.value)
{
}

// FUNCTION: 0x005E5BA0
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup> > >(other.value)
{
}

// FUNCTION: 0x005E60A0
template <> void SmartData::Attribute<float, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    float value = Get();
    String::ToFloat(*static_cast<const ECBase::ECString *>(text), &value);
    Set(value);
}

// FUNCTION: 0x005E60E0
template <> void *SmartData::Attribute<float, SmartData::NoMemberLookup>::GetTextInto(void *out)
{
    float f = ((Stub *)this)->GetFloat_0xC();
    String::FromFloat(&f, static_cast<ECBase::ECString *>(out));
    return out;
}

// FUNCTION: 0x0060C020
template <>
SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::Attribute(GUI::DragData *const &value) throw()
    : InternalStorage<GUI::DragData *>(value)
{
}

// FUNCTION: 0x0060C060
template <> SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0060C0C0
template <>
unsigned int SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetMemberId(void *name)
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
SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::Attribute(const unsigned int &value) throw()
    : InternalStorage<unsigned int>(value)
{
}

// FUNCTION: 0x0060C150
template <> void *SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::FindMember(unsigned int token)
{
    CCObject *object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0)
    {
        void *(SmartData::IAttribute::*find)(unsigned int) = &SmartData::IAttribute::FindMember;
        return (static_cast<SmartData::IAttribute &>(*object).*find)(token);
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x0060C180
template <> ObjectIDAttribute::~Attribute()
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
template <>
unsigned char SmartData::Attribute<unsigned int, ObjectIDMemberLookup>::SetMemberName(void *name, unsigned int key)
{
    unsigned int id = *GetValueAddress();
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object)
    {
        SmartData::SmartObject *members = object;
        return members->SetMemberName(name, key);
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
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0060FD50
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0060FD70
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>,
                           SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    return MakeIterator((unsigned char *)this + 0xc);
}

// FUNCTION: 0x00610100
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::HighlightInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::HighlightInfo *> >(value)
{
}

// FUNCTION: 0x0061C110
template <> SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0061C210
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUIISOEntry *> >::GetMemberName(GetValueAddress(),
                                                                                                    key);
}

// FUNCTION: 0x0061C230
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>,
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
SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUIISOEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUIISOEntry *> >(value)
{
}

// FUNCTION: 0x0061CB60
template <>
SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUIISOEntry *> >(other.value)
{
}

// FUNCTION: 0x00621ED0
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup> &SmartData::Attribute<int, SmartData::NoMemberLookup>::operator+=(
    int amount)
{
    Set(Get() + amount);
    return *this;
}

// FUNCTION: 0x00621F20
template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>::Attribute(
    GUI::GUICommunityFeatures::GUIAchievementInfo *const &value) throw()
    : InternalStorage<GUI::GUICommunityFeatures::GUIAchievementInfo *>(value)
{
}

// FUNCTION: 0x00621F60
template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00624970
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00624A70
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00624A90
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>,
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
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00624C20
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<
        ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00624C40
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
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
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::GUIScreenshotInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >(value)
{
}

// FUNCTION: 0x00624D80
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                     SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >(value)
{
}

// FUNCTION: 0x00624FD0
template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<GUI::GUICommunityFeatures::GUIAchievementInfo *>(other.value)
{
}

// FUNCTION: 0x00625000
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIScreenshotInfo *> >(other.value)
{
}

// FUNCTION: 0x00625080
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *> >(other.value)
{
}

// FUNCTION: 0x006287C0
template <> SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006288C0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00628920
template <>
void *SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> > *iterator =
        static_cast<SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> > *>(operator new(
            sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> >)));
    if (iterator)
    {
        iterator->view = reinterpret_cast<ECBase::ECDynArray<Alert *> *>(&value);
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// FUNCTION: 0x00628A90
template <>
SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<Alert *> const &value)
    : InternalStorage<ECBase::ECDynArray<Alert *> >(value)
{
}

// FUNCTION: 0x0062A120
template <>
SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<AbilityInstance *>(other.value)
{
}

// FUNCTION: 0x0062B630
template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062B730
template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0062B790
template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,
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
SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062B8C0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0062B8E0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,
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
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062BB40
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int index)
{
    return this->SmartData::IndexedMemberLookup<ECBase::ECDynArray<
        SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > >::GetMemberName(GetValueAddress(),
                                                                                                   index);
}

// FUNCTION: 0x0062BB60
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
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
template <> void *SmartData::Attribute<IntArray, SmartData::IndexedMemberLookup>::FindMember(unsigned int token)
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
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > >(
          value)
{
}

// FUNCTION: 0x0062D1A0
template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<AbilityInstance *> const &value)
    : InternalStorage<ECBase::ECDynArray<AbilityInstance *> >(value)
{
}

// FUNCTION: 0x0062D220
template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<AbilityGUIInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<AbilityGUIInfo *> >(value)
{
}

// FUNCTION: 0x0062D310
template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup> *SmartData::
    Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup>::Set(
        const ECBase::ECDynArray<AbilityInstanceAttribute> &newArray)
{
    if (this->value != newArray)
    {
        this->value = newArray;
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x0062E3D0
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T local(*GetValueAddress());
    ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x0062F590
template <>
SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(CCCreature *const &value) throw()
    : InternalStorage<CCCreature *>(value)
{
}

// FUNCTION: 0x0062F5E0
template <> void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::CreateMemberIterator()
{
    CCCreature *creature = this->value;
    if (creature != 0)
    {
        return static_cast<SmartData::SmartObject *>(reinterpret_cast<CCObject *>(creature))->CreateMemberIterator();
    }
    return 0;
}

// FUNCTION: 0x0062F740
template <> void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::FindMember(unsigned int token)
{
    int *p = (int *)((Stub *)this)->GetAddress_0xC();
    if (*p != 0)
    {
        void *(SmartData::IAttribute::*find)(unsigned int) = &SmartData::IAttribute::FindMember;
        return (reinterpret_cast<SmartData::IAttribute *>(*p + 0x34)->*find)(token);
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x0062F5C0
template <> bool CreatureAttribute::HasMember(unsigned int key)
{
    CCCreature *creature = Get();
    if (creature != 0)
    {
        // CCObject is the primary base of CCCreature.
        return static_cast<IAttribute *>(reinterpret_cast<CCObject *>(creature))->HasMember(key);
    }
    return false;
}

// FUNCTION: 0x0062F760
template <> SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0062F7C0
template <> void CreatureAttribute::AddMember(unsigned int id, void *member)
{
    CCCreature *creature = *GetValueAddress();
    if (creature != 0)
    {
        // CCObject is the primary base of CCCreature.
        SmartObject *members = reinterpret_cast<CCObject *>(creature);
        members->AddMember(id, static_cast<void *const volatile &>(member));
    }
    NotifyObservers();
}

// FUNCTION: 0x00631910
template <> SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::~Attribute()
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
template <> SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00631C30
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature *> >::GetMemberName(GetValueAddress(),
                                                                                                   key);
}

// FUNCTION: 0x00631CC0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::FindMember(
    unsigned int token)
{
    ECBase::ECDynArray<CCCreature *> *arr = (ECBase::ECDynArray<CCCreature *> *)((Stub *)this)->GetAddress_0xC();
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
SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006323E0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00632470
template <>
SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00632570
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PartyMemberApproval *> >::GetMemberName(GetValueAddress(),
                                                                                                 key);
}

// FUNCTION: 0x00633450
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006334D0 SmartData::operator==<bool>
template bool SmartData::operator==(const SmartData::Attribute<bool> &, const SmartData::Attribute<bool> &);

// FUNCTION: 0x00633570
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key)
{
    return this->SmartData::IndexedMemberLookup<
        ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > >::GetMemberName(GetValueAddress(),
                                                                                                    key);
}

// FUNCTION: 0x00633590
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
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
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::Attribute(
    ECBase::ECDynArray<unsigned int> const &value)
    : InternalStorage<ECBase::ECDynArray<unsigned int> >(value)
{
}

// FUNCTION: 0x00635080
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x006351C0
template <>
SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PartyPickerEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<PartyPickerEntry *> >(value)
{
}

// FUNCTION: 0x00635240
template <>
SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PartyMemberApproval *> const &value)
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
template <> BoolAttributeArray *BoolAttributeArray::Set(const ECBase::ECDynArray<BoolAttribute> &value)
{
    if (this->value != value)
    {
        this->value = value;
        void (BoolAttributeArray::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x006367D0
template <>
SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCCreature *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCCreature *> >(value)
{
}

// FUNCTION: 0x00636850
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T local(*GetValueAddress());
    ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x00689AD0
template <>
SmartData::Attribute<unsigned int, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<unsigned int>(other.value)
{
}

// FUNCTION: 0x0068ECC0
template <> SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0068EDC0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Response *> >::GetMemberName(GetValueAddress(),
                                                                                                 key);
}

// FUNCTION: 0x0068F950
template <>
SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<Response *> >(other.value)
{
}

// FUNCTION: 0x0068F9D0
template <>
SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<Response *> const &value)
    : InternalStorage<ECBase::ECDynArray<Response *> >(value)
{
}

// FUNCTION: 0x00693720
template <> SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00693820
template <>
void *SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial *> >::GetMemberName(GetValueAddress(),
                                                                                                 key);
}

// FUNCTION: 0x00693960
template <>
SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<Tutorial *> const &value)
    : InternalStorage<ECBase::ECDynArray<Tutorial *> >(value)
{
}

// FUNCTION: 0x00693C90
template <>
SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<Tutorial *> >(other.value)
{
}

// FUNCTION: 0x00696730
template <> ExternalStringAttribute *ExternalStringAttribute::Set(const ECBase::ECString &value)
{
    if (this->value->operator!=((ECBase::ECString *)&value))
    {
        *this->value = value;
        void (ExternalStringAttribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x00696800
template <> void *ExternalStringAttribute::GetTextInto(void *out)
{
    *(ECBase::ECString *)out = *Get();
    return out;
}

// FUNCTION: 0x00696820
template <> ECBase::ECString ExternalStringAttribute::GetText()
{
    ECBase::ECString result;
    result = *Get();
    return result;
}

// FUNCTION: 0x00696950
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                     SmartData::ObserverNotification>::~Attribute()
{
}

// FUNCTION: 0x0069FB40
template <>
SmartData::Attribute<short, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<short>(other.value)
{
}

// FUNCTION: 0x006A4520
template <>
SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup>::Attribute(
    PortraitProperties *const &value) throw()
    : InternalStorage<PortraitProperties *>(value)
{
}

// FUNCTION: 0x006A4570
template <> int SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetMemberCount()
{
    AbilityInstance *p = this->value;
    if (p != 0)
        return p->GetMemberCount();
    return 0;
}

// FUNCTION: 0x006A4590
template <> void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetOwner()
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
SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup>::Attribute(
    CCCreatureStats *const &value) throw()
    : InternalStorage<CCCreatureStats *>(value)
{
}

// FUNCTION: 0x006A45F0
template <> bool IntAttribute::SetFromAttribute(void *other)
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
SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::Attribute(Equipment *const &value) throw()
    : InternalStorage<Equipment *>(value)
{
}

// FUNCTION: 0x006A4680
template <> int SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::GetMemberCount()
{
    ItemLocation *location = value;
    if (location != 0)
    {
        return location->ItemLocation::GetItemCount();
    }
    return 0;
}

// FUNCTION: 0x006A4720
template <>
SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::Attribute(Inventory *const &value) throw()
    : InternalStorage<Inventory *>(value)
{
}

// FUNCTION: 0x006A47F0
template <>
SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup>::Attribute(PartyTactics *const &value) throw()
    : InternalStorage<PartyTactics *>(value)
{
}

// FUNCTION: 0x006A48D0
template <> SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4990
template <>
void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::FindMember(unsigned int token)
{
    int *p = (int *)((Stub *)this)->GetAddress_0xC();
    if (*p != 0)
    {
        void *(SmartData::IAttribute::*find)(unsigned int) = &SmartData::IAttribute::FindMember;
        return (reinterpret_cast<SmartData::IAttribute *>(*p + 0x1c)->*find)(token);
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x006A4550
template <> bool AbilityInstanceAttribute::HasMember(unsigned int key)
{
    AbilityInstance *ability = Get();
    if (ability != 0)
        return static_cast<IAttribute *>(ability)->HasMember(key);
    return false;
}

// FUNCTION: 0x006A49B0
template <> SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4A10
template <> void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::RemoveMember(unsigned int key)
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
unsigned char SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::SetMemberName(void *name,
                                                                                                     unsigned int key)
{
    AbilityInstance **p = GetValueAddress();
    if (*p != 0)
    {
        return (*p)->SetMemberName(name, key);
    }
}

// FUNCTION: 0x006A4A60
template <> SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4AC0
template <>
void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<Equipment *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x006A4AE0
template <> void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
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
template <> SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4B70
template <>
void *SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<Inventory *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x006A4B90
template <> void *SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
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
template <> SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006A4C20
template <>
void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::AddMember(unsigned int key, void *value)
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
SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006AEE50
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x006AEE70
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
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
template <> SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006AEFE0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank *> >::GetMemberName(GetValueAddress(),
                                                                                                  key);
}

// FUNCTION: 0x006AF000
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,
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
bool SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup>::HasMember(
    unsigned int key)
{
    T *array = GetValueAddress();
    const char *first = reinterpret_cast<const char *>(array->RawFirst());
    const unsigned int count = first == 0 ? 0 : (reinterpret_cast<const char *>(array->RawLast()) - first) >> 2;
    return key < count;
}

// FUNCTION: 0x006AF0A0
template <>
SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006AF1A0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo *> >::GetMemberName(GetValueAddress(),
                                                                                                      key);
}

// FUNCTION: 0x006AF1C0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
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
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006B00E0
template <> void *ShortAttributeArray::GetMemberName(unsigned int key)
{
    return SmartData::IndexedMemberLookup<ECBase::ECDynArray<ShortAttribute> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006B0100
template <> void *SmartData::Attribute<SmartData::ShortArray, SmartData::IndexedMemberLookup>::CreateMemberIterator()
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
SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCreatureAttribute *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCreatureAttribute *> >(value)
{
}

// FUNCTION: 0x006B3D00
template <>
SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ClassRank *> const &value)
    : InternalStorage<ECBase::ECDynArray<ClassRank *> >(value)
{
}

// FUNCTION: 0x006B3D80
template <>
SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<EffectGUIInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<EffectGUIInfo *> >(value)
{
}

// FUNCTION: 0x006B3E00
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x006B3F80
template <> ShortAttributeArray *ShortAttributeArray::Set(const ECBase::ECDynArray<ShortAttribute> &value)
{
    if (this->value != value)
    {
        this->value = value;
        void (ShortAttributeArray::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x006B9D40
template <> void ShortAttributeArray::SetFromText(void *text)
{
    ECBase::ECDynArray<ShortAttribute> tmp(*GetValueAddress());
    SmartData::ArrayFromText(text, &tmp);
    Set(tmp);
}

// FUNCTION: 0x006BFAE0
template <> void *SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::GetTextInto(void *out)
{
    ECBase::ECString::AssignInt((int)Get(), (ECBase::ECString *)out);
    return out;
}

// FUNCTION: 0x006CD7A0
template <>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006CD8F0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<SaveFileInfo *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006CD910
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>,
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
template <> SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006CDB40
template <>
void *SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<HeroInfo *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006CDB60
template <>
void *SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>,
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
SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<HeroInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<HeroInfo *> >(value)
{
}

// FUNCTION: 0x006CF390
template <>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<SaveFileInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<SaveFileInfo *> >(value)
{
}

// FUNCTION: 0x006D0430
template <>
SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<HeroInfo *> >(other.value)
{
}

// FUNCTION: 0x006D04B0
template <>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<SaveFileInfo *> >(other.value)
{
}

// FUNCTION: 0x006EAFE0
template <>
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::Attribute(unsigned short const &value) throw()
    : InternalStorage<unsigned short>(value)
{
}

// FUNCTION: 0x006EB030
template <> SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EB090
template <> double SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::GetNumber()
{
    return (double)Get();
}

// FUNCTION: 0x006EB0B0
template <> bool SmartData::Attribute<short, SmartData::NoMemberLookup>::SetFromAttribute(void *other)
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
SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::Attribute(JournalEntry *const &value) throw()
    : InternalStorage<JournalEntry *>(value)
{
}

// FUNCTION: 0x006EB140
template <> SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EB1A0
template <>
SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::Attribute(ChanterBoard *const &value) throw()
    : InternalStorage<ChanterBoard *>(value)
{
}

// FUNCTION: 0x006EB1F0
template <> SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EB390
template <> TlkAttribute::Attribute(const Attribute &other) : InternalStorage<TlkString>(other.value)
{
}

// FUNCTION: 0x006ED4B0
template <>
SmartData::Attribute<TlkString, SmartData::NoMemberLookup> &SmartData::Attribute<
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
SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EEC80
template <>
void *SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<JournalEntry *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EECA0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>,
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
template <> SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EEE10
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PlotGroup *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EEE30
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>,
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
template <> SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EEFA0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CodexGroup *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EEFC0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>,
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
SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EF1A0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationRecord *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EF1C0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>,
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
SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EF7F0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ChanterEntry *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EF810
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>,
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
template <> SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EF980
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CodexEntry *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EF9A0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>,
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
SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EFB10
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ConversationLine *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EFB30
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>,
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
template <> SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EFCA0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CCObject *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EFCC0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCObject *>,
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
template <> SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006EFE30
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PlotTip *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006EFE50
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::CreateMemberIterator()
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
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006F0C40 SmartData::operator==<TlkString>
template bool SmartData::operator==(const SmartData::Attribute<TlkString> &, const SmartData::Attribute<TlkString> &);

// FUNCTION: 0x006F0D30
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > >::
        GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006F0D50
template <> void *SmartData::Attribute<SmartData::TlkArray, SmartData::IndexedMemberLookup>::CreateMemberIterator()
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
bool SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::HasMember(unsigned int key)
{
    T *array = GetValueAddress();
    const char *first = reinterpret_cast<const char *>(array->RawFirst());
    const unsigned int count = first == 0 ? 0
                                          : (reinterpret_cast<const char *>(array->RawLast()) - first) /
                                                static_cast<int>(sizeof(T::value_type));
    return key < count;
}

// FUNCTION: 0x006F0E50
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                         SmartData::IndexedMemberLookup>::GetMemberCount()
{
    const char *first = reinterpret_cast<const char *>(value.RawFirst());
    if (first == 0)
    {
        return 0;
    }
    return (reinterpret_cast<const char *>(value.RawLast()) - first) / static_cast<int>(sizeof(T::value_type));
}

// FUNCTION: 0x006F15E0
template <>
SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ChanterEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<ChanterEntry *> >(value)
{
}

// FUNCTION: 0x006F16D0
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::
    Attribute(ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > const &value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> > >(value)
{
}

// FUNCTION: 0x006F1750
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x006F1790
template <>
SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CodexEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<CodexEntry *> >(value)
{
}

// FUNCTION: 0x006F1810
template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ConversationLine *> const &value)
    : InternalStorage<ECBase::ECDynArray<ConversationLine *> >(value)
{
}

// FUNCTION: 0x006F1890
template <>
SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<JournalEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<JournalEntry *> >(value)
{
}

// FUNCTION: 0x006F1910
template <>
SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PlotGroup *> const &value)
    : InternalStorage<ECBase::ECDynArray<PlotGroup *> >(value)
{
}

// FUNCTION: 0x006F1990
template <>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CodexGroup *> const &value)
    : InternalStorage<ECBase::ECDynArray<CodexGroup *> >(value)
{
}

// FUNCTION: 0x006F1A10
template <>
SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCObject *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCObject *> >(value)
{
}

// FUNCTION: 0x006F1A90
template <>
SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PlotTip *> const &value)
    : InternalStorage<ECBase::ECDynArray<PlotTip *> >(value)
{
}

// FUNCTION: 0x006F1B10
template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ConversationRecord *> const &value)
    : InternalStorage<ECBase::ECDynArray<ConversationRecord *> >(value)
{
}

// FUNCTION: 0x006F39D0
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup> >,
                          SmartData::IndexedMemberLookup>::SetFromText(void *text)
{
    T local(*GetValueAddress());
    ArrayFromText(text, &local);
    Set(local);
}

// FUNCTION: 0x006F5C20
template <> void SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    unsigned short value = Get();
    Convert::StringToUint16(*static_cast<const ECBase::ECString *>(text), &value);
    Set(value);
}

// FUNCTION: 0x006F6B40
template <>
SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<JournalEntry *>(other.value)
{
}

// FUNCTION: 0x006F6B70
template <>
SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<ChanterBoard *>(other.value)
{
}

// FUNCTION: 0x006F6BA0
template <>
SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<JournalEntry *> >(other.value)
{
}

// FUNCTION: 0x006F6C20
template <>
SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PlotGroup *> >(other.value)
{
}

// FUNCTION: 0x006F6CA0
template <>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<CodexGroup *> >(other.value)
{
}

// FUNCTION: 0x006F6D20
template <>
SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<CCObject *> >(other.value)
{
}

// FUNCTION: 0x006F6DA0
template <>
SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PlotTip *> >(other.value)
{
}

// FUNCTION: 0x006F6E20
template <>
SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<ConversationRecord *> >(other.value)
{
}

// FUNCTION: 0x006FD350
template <> SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x006FD490
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ArmyInfo *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x006FD500
template <>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<ArmyInfo *> const &value)
    : InternalStorage<ECBase::ECDynArray<ArmyInfo *> >(value)
{
}

// FUNCTION: 0x006FD8E0
template <>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<ArmyInfo *> >(other.value)
{
}

// FUNCTION: 0x006FDEE0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::SetFromText(
    void *text)
{
    T local(*GetValueAddress());
    GUI::ResetDynArray((int)text, &local);
    Set(local);
}

// FUNCTION: 0x00700530
template <> SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00700590
template <> unsigned int SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberId(void *name)
{
    CCCreature *creature = Get();
    if (creature != 0)
    {
        return static_cast<SmartData::SmartObject *>(reinterpret_cast<CCObject *>(creature))->GetMemberId(name);
    }
    return 0;
}

// FUNCTION: 0x007005B0
template <> int SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberCount()
{
    if (value != 0)
    {
        return static_cast<SmartData::SmartObject *>(reinterpret_cast<CCObject *>(value))->GetMemberCount();
    }
    return 0;
}

// FUNCTION: 0x007005D0
template <> void *CreatureAttribute::GetOwner()
{
    CCCreature *creature = value;
    if (creature != 0)
    {
        return static_cast<SmartObject *>(reinterpret_cast<CCObject *>(creature))->GetOwner();
    }
    return 0;
}

// FUNCTION: 0x00709640
template <> ObjectIDAttribute::Attribute(const Attribute &other) throw() : InternalStorage<unsigned int>(other.value)
{
}

// FUNCTION: 0x007218C0
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup> > >(other.value)
{
}

// FUNCTION: 0x00726680
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00726780
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Ingredient *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00726840
template <> SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00726970
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Recipe *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x00726A40
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::Ingredient *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::Ingredient *> >(value)
{
}

// FUNCTION: 0x00726B00
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<GUI::Recipe *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::Recipe *> >(value)
{
}

// FUNCTION: 0x007275C0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUI::Recipe *> >(other.value)
{
}

// FUNCTION: 0x00729440
template <> SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007294A0
template <>
bool SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::HasMember(unsigned int key)
{
    FilteredGroupedItemView *view = Get();
    const int found = view != 0 ? static_cast<int>(key < static_cast<unsigned int>(view->GetEntryCount())) : 0;
    bool result;
    memcpy(&result, &found, sizeof(result));
    return result;
}

// FUNCTION: 0x007294C0
template <> int SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetMemberCount()
{
    if (value != 0)
    {
        return value->GetEntryCount();
    }
    return 0;
}

// FUNCTION: 0x00729680
template <>
SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other) throw()
    : InternalStorage<FilteredGroupedItemView *>(other.value)
{
}

// FUNCTION: 0x00729AC0
template <>
void *SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::FindMember(
    unsigned int key)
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

// FUNCTION: 0x0072A530
template <> SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0072AB80
template <>
SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<CCCreature *>(other.value)
{
}

// FUNCTION: 0x0072ABB0
template <>
SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<CCCreature *>(other.value)
{
}

// FUNCTION: 0x0072AC50
template <>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<unsigned int> >(other.value)
{
}

// FUNCTION: 0x0072ACD0
template <>
SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<CCCreature *> >(other.value)
{
}

// FUNCTION: 0x0072B930
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0072BA30
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0072BA50
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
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
int SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                         SmartData::IndexedPointerMemberLookup>::GetMemberCount()
{
    const char *first = reinterpret_cast<const char *>(value.RawFirst());
    if (first == 0)
    {
        return 0;
    }
    return (reinterpret_cast<const char *>(value.RawLast()) - first) >> 2;
}

// FUNCTION: 0x0072BC50
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >(value)
{
}

// FUNCTION: 0x0072BFF0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >(other.value)
{
}

// FUNCTION: 0x0072C580
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0072C680
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0072C6A0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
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
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >(value)
{
}

// FUNCTION: 0x0072CBB0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >(other.value)
{
}

// FUNCTION: 0x0072D210
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0072D310
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x0072D330
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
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
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >(value)
{
}

// FUNCTION: 0x0072D6B0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >(other.value)
{
}

// FUNCTION: 0x00735820
template <>
SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::Attribute(unsigned char const &value) throw()
    : InternalStorage<unsigned char>(value)
{
}

// FUNCTION: 0x00735860
template <> SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007358C0
template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup> *SmartData::Attribute<bool, SmartData::NoMemberLookup>::Set(
    bool value)
{
    if (this->value != value)
    {
        this->value = value;
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x007358E0
template <> double SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetNumber()
{
    return (double)Get();
}

// FUNCTION: 0x00735900
template <> bool SmartData::Attribute<bool>::SetFromAttribute(void *other)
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
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                     SmartData::ObserverNotification>::Attribute(const float &) throw()
{
}

// FUNCTION: 0x00735990
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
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
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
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
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00738D20
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00738D40
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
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
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x00738FA0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x00738FC0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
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
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::AppearanceSliderGroup *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >(value)
{
}

// FUNCTION: 0x00739640
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::AppearanceSlider<float> *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >(value)
{
}

// FUNCTION: 0x007398D0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >(other.value)
{
}

// FUNCTION: 0x00739950
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >(other.value)
{
}

// FUNCTION: 0x0073B200
template <> void SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::SetFromText(void *text)
{
    int v;
    *(unsigned char *)&v = Get();
    SmartData::ConvertBoolFromString(text, (unsigned char *)&v);
    this->Set(v);
}

// FUNCTION: 0x0073B240
template <> void *SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetTextInto(void *out)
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
SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::Attribute(Backpack *const &value) throw()
    : InternalStorage<Backpack *>(value)
{
}

// FUNCTION: 0x0073F820
template <> void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::SetFromText(void *text)
{
    Set(Get());
}

// FUNCTION: 0x0073F840
template <> bool SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::HasMember(unsigned int index)
{
    ItemLocation *location = Get();
    const int found =
        location != 0 ? static_cast<int>(index < static_cast<unsigned int>(location->ItemLocation::GetItemCount())) : 0;
    bool result;
    memcpy(&result, &found, sizeof(result));
    return result;
}

// FUNCTION: 0x0073F920
template <>
SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::Attribute(PlotItems *const &value) throw()
    : InternalStorage<PlotItems *>(value)
{
}

// FUNCTION: 0x0073F9E0
template <>
SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::Attribute(Money *const &value) throw()
    : InternalStorage<Money *>(value)
{
}

// FUNCTION: 0x0073FA20
template <>
void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::FindMember(unsigned int index)
{
    ItemLocation *loc = *GetValueAddress();
    if (loc != 0)
    {
        unsigned int count = (unsigned int)loc->ItemLocation::GetItemCount();
        if (index < count)
        {
            return loc->GetItemAttributeByIndex(index);
        }
    }
    return &g_nullAttribute;
}

// FUNCTION: 0x0073FA50
template <> SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0073FAB0
template <>
void *SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<Backpack *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x0073FAD0
template <> SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0073FB30
template <>
void *SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<PlotItems *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x0073FB50
template <> SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0074D4B0
template <> SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0074D510
template <>
void *SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int id)
{
    return SmartData::IndexedPointerMemberLookup<ItemRepository *>::GetMemberName(Get(), id);
}

// FUNCTION: 0x007510E0
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                     SmartData::ObserverNotification>::Attribute(const ECBase::ECString &)
{
}

// FUNCTION: 0x00751110
template <>
SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other) throw()
    : InternalStorage<ItemRepository *>(other.value)
{
}

// FUNCTION: 0x00759FE0
template <> void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::CreateMemberIterator()
{
    if (value != 0)
    {
        return static_cast<SmartData::IAttribute *>(value)->CreateMemberIterator();
    }
    return 0;
}

// FUNCTION: 0x0075A040
template <> SmartData::Attribute<Ability *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0075A0A0
template <>
void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup>::GetMemberName(unsigned int index)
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
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x0076A200
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> > >::
        GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x0076A250
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                         SmartData::IndexedMemberLookup>::GetMemberCount()
{
    const char *first = reinterpret_cast<const char *>(value.RawFirst());
    if (first == 0)
    {
        return 0;
    }
    return (reinterpret_cast<const char *>(value.RawLast()) - first) >> 4;
}

// FUNCTION: 0x0076B6F0
template <> UnsignedAttributeArray::Attribute(const Attribute &other) : InternalStorage<T>(other.value)
{
}

// FUNCTION: 0x0076B770
template <> UnsignedAttributeArray::Attribute(const T &value) : InternalStorage<T>(value)
{
}

// FUNCTION: 0x0076B7F0
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x0076C620
template <> void UnsignedAttributeArray::SetFromText(void *text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, &values);
    Set(values);
}

// FUNCTION: 0x007AE950
template <>
SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007AEA50
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PartyTacticEntry *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x007AF0E0
template <>
SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<PartyTacticEntry *> const &value)
    : InternalStorage<ECBase::ECDynArray<PartyTacticEntry *> >(value)
{
}

// FUNCTION: 0x007B0A00
template <>
SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PartyTacticEntry *> >(other.value)
{
}

// FUNCTION: 0x007B5170
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                     SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007B5280
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                           SmartData::IndexedPointerMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >::GetMemberName(
        GetValueAddress(), key);
}

// FUNCTION: 0x007B6690
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007B67D0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                           SmartData::IndexedMemberLookup>::GetMemberName(unsigned int key)
{
    return IndexedMemberLookup<
        ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> > >::GetMemberName(GetValueAddress(),
                                                                                                     key);
}

// FUNCTION: 0x007B7720
template <> FloatAttributeArray::Attribute(const Attribute &other) : InternalStorage<T>(other.value)
{
}

// FUNCTION: 0x007B77A0
template <> FloatAttributeArray::Attribute(const T &value) : InternalStorage<T>(value)
{
}

// FUNCTION: 0x007B7820
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup> *
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup> >,
                     SmartData::IndexedMemberLookup>::Set(const T &value)
{
    if (this->value != value)
    {
        this->value = value;
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// FUNCTION: 0x007B7860
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>, SmartData::IndexedPointerMemberLookup>::
    Attribute(ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> const &value)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >(value)
{
}

// FUNCTION: 0x007BAE00
template <> void FloatAttributeArray::SetFromText(void *text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, &values);
    Set(values);
}

// FUNCTION: 0x007BCFB0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                     SmartData::IndexedPointerMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >(other.value)
{
}

// FUNCTION: 0x007C3D60
template <> SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C3E60
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<CCWayPoint *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x007C3F10
template <>
SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<CCWayPoint *> const &value)
    : InternalStorage<ECBase::ECDynArray<CCWayPoint *> >(value)
{
}

// FUNCTION: 0x007C5590
template <> SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C55F0
template <> void *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetMemberName(unsigned int key)
{
    CCCreature *creature = Get();
    if (creature != 0)
    {
        return static_cast<SmartData::SmartObject *>(reinterpret_cast<CCObject *>(creature))->GetMemberName(key);
    }
    return &g_emptyString;
}

// FUNCTION: 0x007C5930
template <> void SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::RemoveMember(unsigned int key)
{
    CCCreature *creature = *GetValueAddress();
    if (creature != 0)
    {
        static_cast<SmartData::SmartObject *>(reinterpret_cast<CCObject *>(creature))->RemoveMember(key);
    }
    NotifyObservers();
}

// FUNCTION: 0x007C5960
template <>
unsigned char SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::SetMemberName(void *name,
                                                                                                unsigned int key)
{
    CCCreature **object = GetValueAddress();
    if (*object != 0)
    {
        IAttribute *members = reinterpret_cast<CCObject *>(*object);
        return members->SetMemberName(name, key);
    }
}

// FUNCTION: 0x007C6940
template <>
SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C6A40
template <>
void *SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<MapTravelPoint *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x007C6BB0
template <> SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::~Attribute()
{
}

// FUNCTION: 0x007C6CB0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::GetMemberName(
    unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation *> >::GetMemberName(GetValueAddress(), key);
}

// FUNCTION: 0x007C7230
template <>
SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<MapLocation *> const &value)
    : InternalStorage<ECBase::ECDynArray<MapLocation *> >(value)
{
}

// FUNCTION: 0x007C72B0
template <>
SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup>::Attribute(
    ECBase::ECDynArray<MapTravelPoint *> const &value)
    : InternalStorage<ECBase::ECDynArray<MapTravelPoint *> >(value)
{
}
// FUNCTION: 0x00895130
SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup>::Attribute(const Attribute &other)
    : InternalStorage<AttributeMembers>(other.value)
{
}

// FUNCTION: 0x005DDE50
template <> ECBase::ECString TlkAttribute::GetText()
{
    ECBase::ECString result;
    result = *GetValueAddress()->GetText();
    return result;
}

// FUNCTION: 0x005E6110
template <> ECBase::ECString FloatAttribute::GetText()
{
    ECBase::ECString text;
    float value = Get();
    String::FromFloat(&value, &text);
    return text;
}

// From src/Data/0x004ACA00_SmartData_Attribute_Set.cpp
// FUNCTION: 0x004ACA00
template <>
SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup> *SmartData::Attribute<
    ECBase::ECDynArray<int>, SmartData::NoMemberLookup>::Set(const ECBase::ECDynArray<int> &value)
{
    if (this->value != value)
    {
        this->value = value;
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// From src/Data/0x00726AC0_SmartData_Attribute_Set.cpp
// FUNCTION: 0x00726AC0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup> *SmartData::
    Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup>::Set(
        const ECBase::ECDynArray<GUI::HighlightInfo *> &value)
{
    if (this->value != value)
    {
        this->value = value;
        void (Attribute::*notify)(void *) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// The member table's slots the exe shares with other identical functions (0x004137C0, 0x007268D0, 0x0083A430,
// 0x0096BDF0, 0x006EF100).
typedef SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup> AttributeTable;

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

int AttributeTable::GetMemberCount()
{
    return (int)value.size();
}

Messages::Observable *AttributeTable::GetObservable()
{
    __assume(this != 0);
    return this;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
int SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>::GetMemberCount()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                           SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                           SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                            SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x004137B0
template <>
void *SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetOwner()
{
    return 0;
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<Ability *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<Money *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                          SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                            SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005BDCF0
template <>
void SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::RefreshData()
{
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<Ability *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ChanterBoard *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo *, SmartData::PointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<JournalEntry *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<Money *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<SmartData::SmartObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                          SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                            SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

// the exe folds this trivial body with 0x005C5E80
template <>
bool SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::vf20()
{
    return 0;
}

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float> *>,
                                   SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<Alert *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup *>,
                                   SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<CCObject *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,
                                   SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<ChanterEntry *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                   SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<ClassRank *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<CodexEntry *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<CodexGroup *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<ConversationLine *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<ConversationRecord *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,
                                   SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<HeroInfo *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<JournalEntry *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<PRCOffer *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<PlotGroup *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<PlotTip *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,
                                   SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData *>,
                                   SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup,
                                            SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                   SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

#pragma warning(push)
#pragma warning(disable : 4716) // HACK(0x00738C90): non-void body without a return (the exe fold is a bare ret)
// the exe folds this trivial body with 0x00738C90
template <>
unsigned char SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                   SmartData::ObserverNotification>::SetMemberName(void *, unsigned int)
{
}
#pragma warning(pop)

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x0091FC50
template <>
bool SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                  SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}

// the exe folds this trivial body with 0x009BD510
template <>
unsigned int SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                  SmartData::ObserverNotification>::GetMemberId(void *)
{
    return 0;
}
// FUNCTION: 0x005C5FA0 std::vector<SmartData::TokenPath>::size
template std::vector<SmartData::TokenPath>::size_type std::vector<SmartData::TokenPath>::size() const;
