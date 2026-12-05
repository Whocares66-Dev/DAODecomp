#include "PCH/DataPCH.h"
#include "SmartData/Attribute.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/IAttribute.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/NullAttribute.h"
#include "CClientExoApp.h"
#include "CCObject.h"
#include <new>
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include "SmartData/ExternalStorage.h"
#include <stddef.h>
#include "SmartData/ArrayMemberIteratorImpl.h"
#include "Ability.h"
#include "AbilityInstance.h"
#include "ArmyInfo.h"
#include "Backpack.h"
#include "CCCreature.h"
#include "CCWayPoint.h"
#include "FilteredGroupedItemView.h"
#include "GUI/GUIPaperdoll.h"
#include "GUI/Ingredient.h"
#include "GUI/Recipe.h"
#include "ItemRepository.h"
#include "MapLocation.h"
#include "MapObject.h"
#include "MapTravelPoint.h"
#include "ModuleInfo.h"
#include "PartyMemberApproval.h"
#include "PartyPickerEntry.h"
#include "PartyTacticEntry.h"
#include "PlotItems.h"
#include "PRCInstalledContent.h"
#include "Response.h"
#include "Tutorial.h"
#include "Convert.h"
#include "String/String.h"

extern ECBase::ECString g_emptyString;

void __cdecl ParseUIntFromWString(const ECBase::ECString &text, unsigned int *out); // 0x004B19E0

void __cdecl FormatUIntToWString(unsigned int *value, ECBase::ECString *outString);

void __cdecl IntegerToECString(int value, ECBase::ECString *out);

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                             SmartData::ObserverNotification>
    ExternalStringAttribute;

namespace SmartData
{
extern NullAttribute g_nullAttribute;

} // namespace SmartData
inline void *operator new(unsigned int size, SmartData::UIntArray *c) throw()
{
    SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray> *p =
        (SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray> *)::operator new(size);
    if (p)
        p->container = c;
    return p;
}

// From src/Data/0x00403510_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x00403510
template <>
inline __declspec(noinline) SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                 SmartData::ObserverNotification>::Attribute(int const &value) throw()
    : InternalStorage<int>(value)
{
}

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
SmartData::Attribute<Ability *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Attribute(Ability *const &value) throw();

template <>
SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Attribute(ItemRepository *const &value) throw();

template <>
void *SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator();

template <>
void *SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator();

template <>
SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Attribute(CCCreature *const &value) throw();

template <>
void *SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator();

template <>
SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Attribute(FilteredGroupedItemView *const &value) throw();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Attribute(const Attribute &other) throw();

template <>
SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Attribute(MapObject *const &value) throw();

template <> void ExternalStringAttribute::SetFromText(void *text);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                             SmartData::ObserverNotification> >,
                     SmartData::IndexedMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::~Attribute();

template <>
void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::FindMember(unsigned int index);

template <>
void SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                          SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void *text);

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int
                                                                                                           index);

template <>
void *SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetMemberName(unsigned int id);

template <>
bool SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int id);

template <>
void *SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::FindMember(unsigned int id);

template <>
void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetTextInto(void *out);

template <>
void *SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetTextInto(void *out);

template <>
void SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::SetFromText(void *text);

template <>
void SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::SetFromText(void *text);

template <>
void SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::SetFromText(void *text);

template <>
SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup,
                     SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute &other);

template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Attribute(const Attribute &other) throw();

template <>
void *SmartData::NamedMemberLookup<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > >::
    GetMemberName(
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > *members,
        unsigned int id);

template <>
inline __declspec(noinline) unsigned char SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::Get() const
    throw()
{
    return value;
}

template <> ECBase::ECString SmartData::Attribute<unsigned char, SmartData::NoMemberLookup>::GetText();
template <> ECBase::ECString SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup>::GetText();
template <> ECBase::ECString SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup>::GetText();
template <> ECBase::ECString SmartData::Attribute<Ability *, SmartData::PointerMemberLookup>::GetText();
template <>
ECBase::ECString SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetText();
template <> ECBase::ECString SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup>::GetText();
template <> ECBase::ECString SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup>::GetText();

template <>
inline __declspec(noinline) unsigned short SmartData::Attribute<unsigned short, SmartData::NoMemberLookup>::Get() const
    throw()
{
    return value;
}

template <>
void *SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Attribute(MapLocation *const &value) throw();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
void *SmartData::Attribute<SmartData::FloatArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::CreateMemberIterator();

template <>
void *SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>, SmartData::IndexedPointerMemberLookup,
                           SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator();

template <>
SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                     SmartData::ObserverNotification>::Attribute(const Attribute &other) throw();

// From src/Data/0x004072F0_SmartData_NamedMemberLookup_FindMember.cpp
// FUNCTION: 0x004072F0
template <>
void *__cdecl SmartData::NamedMemberLookup<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > >::
    FindMember(ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > *members,
               unsigned int id)
{
    if (members->size() != 0 && members->find(id) != members->end())
    {
        return *members->Find(id);
    }
    return &g_nullAttribute;
}

// From src/Data/0x00407350_SmartData_NamedMemberLookup_GetMemberName.cpp
// FUNCTION: 0x00407350
template <>
void *SmartData::NamedMemberLookup<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > >::
    GetMemberName(
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > *members,
        unsigned int id)
{
    if (s_memberNames.size() != 0 && s_memberNames.find(id) != s_memberNames.end())
    {
        return s_memberNames.Find(id);
    }
    return &g_emptyString;
}

// From src/Data/0x00413400_SmartData_Attribute_GetTextInto.cpp
// FUNCTION: 0x00413400
template <>
inline __declspec(noinline) void *SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetTextInto(void *out)
{
    int value = Get();
    String::IntToText(&value, (ECBase::ECString *)out);
    return out;
}

// From src/Data/0x004AF570_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x004AF570
template <>
inline __declspec(noinline) SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                 SmartData::ObserverNotification>::Attribute(const Attribute
                                                                                                 &other) throw()
    : InternalStorage<int>(other.value)
{
}

// From src/Data/0x004AF5A0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x004AF5A0
template <>
inline __declspec(noinline) SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>,
                                                 SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                 SmartData::ObserverNotification>::Attribute(const Attribute &other)
    : InternalStorage<ECBase::ECDynArray<PRCInstalledContent *> >(other.value)
{
}

// From src/Data/0x004B0F00_SmartData_Attribute_SetFromText.cpp
// FUNCTION: 0x004B0F00
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetFromText(void *text)
{
    ECBase::ECDynArray<int> local(*GetValueAddress());
    ECBase::ECDynArray<unsigned int>::Reset((int)text, &local);
    Set(local);
}

// From src/Data/0x004B0F80_SmartData_Attribute_SetFromText.cpp
// FUNCTION: 0x004B0F80
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetFromText(void *text)
{
    ECBase::ECDynArray<ECBase::ECString> value(*GetValueAddress());
    ECBase::ECDynArray<ECBase::ECString>::Reset((int)text, &value);
    Set(value);
}

// From src/Data/0x004B1B80_SmartData_Attribute_SetFromText.cpp
// FUNCTION: 0x004B1B80
template <>
inline __declspec(noinline) void SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                                                      SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetFromText(void *text)
{
    unsigned int value = Get();
    ParseUIntFromWString(*(ECBase::ECString *)text, &value);
    Set(value);
}

// From src/Data/0x004B1BC0_SmartData_Attribute_GetTextInto.cpp
// FUNCTION: 0x004B1BC0
template <>
inline __declspec(noinline) void *SmartData::Attribute<unsigned int, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetTextInto(void *out)
{
    unsigned int v = Get();
    FormatUIntToWString(&v, (ECBase::ECString *)out);
    return out;
}

// From src/Data/0x005C7450_SmartData_Attribute_GetTextInto.cpp
// FUNCTION: 0x005C7450
template <>
void *SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetTextInto(void *out)
{
    IntegerToECString((int)Get(), (ECBase::ECString *)out);
    return out;
}

// From src/Data/0x005D7010_SmartData_Attribute_FindMember.cpp
// FUNCTION: 0x005D7010
template <>
void *SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::FindMember(unsigned int id)
{
    CCObject *object = g_clientExoApp->GetObjectById(id);
    if (object != 0)
    {
        return static_cast<IAttribute *>(object);
    }
    return &g_nullAttribute;
}

// From src/Data/0x005D7040_SmartData_Attribute_HasMember.cpp
// FUNCTION: 0x005D7040
template <>
bool SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int id)
{
    return g_clientExoApp->GetObjectById(id) != 0;
}

// From src/Data/0x005D7060_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x005D7060
template <>
void *SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetMemberName(unsigned int id)
{
    return ExplicitObjectIDMemberLookup<unsigned int>::GetMemberName(&id, id);
}

// From src/Data/0x005D84A0_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x005D84A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<ModuleInfo *> >::GetMemberName(GetValueAddress(), index);
}

// From src/Data/0x005D84C0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x005D84C0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ModuleInfo *> > Impl;
    Impl *p = (Impl *)operator new(12);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ModuleInfo *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x005DB4C0_SmartData_Attribute_SetFromText.cpp
// FUNCTION: 0x005DB4C0
template <>
inline __declspec(noinline) void SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>,
                                                      SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                                      SmartData::ObserverNotification>::SetFromText(void *text)
{
    ECBase::ECDynArray<ModuleInfo *> value(*GetValueAddress());
    ArrayFromText(text, &value);
    Set(value);
}

// From src/Data/0x005DFF60_SmartData_Attribute_FindMember.cpp
// FUNCTION: 0x005DFF60
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::FindMember(unsigned int index)
{
    ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> > *members = GetValueAddress();
    if (index < members->InlineSize())
    {
        return &(*members)[index];
    }
    return &SmartData::g_nullAttribute;
}

// From src/Data/0x005E05A0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x005E05A0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                            SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x0062BA50_SmartData_Attribute_operator.cpp
typedef SmartData::Attribute<class AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AbilityAttr;

// FUNCTION: 0x0062BA50 SmartData::operator==<AbilityInstance *,SmartData::PointerMemberLookup>
template bool SmartData::operator==(const AbilityAttr &, const AbilityAttr &);

// From src/Data/0x00631C50_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00631C50
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> > *iterator =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> > *)operator new(
            sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> >));
    if (iterator)
    {
        iterator->view = (ECBase::ECDynArray<CCCreature *> *)((char *)this + 0xc);
        iterator = new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCCreature *> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x00632400_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00632400
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyPickerEntry *> > Iterator;
    Iterator *iterator = (Iterator *)::operator new(sizeof(Iterator));
    if (iterator)
    {
        iterator->view = (ECBase::ECDynArray<PartyPickerEntry *> *)((char *)this + 0xc);
        iterator->Iterator::PointerArrayMemberIteratorImpl();
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x00632590_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00632590
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyMemberApproval *> > Iter;
    Iter *p = (Iter *)::operator new(0xc);
    if (p != 0)
    {
        p->view = (ECBase::ECDynArray<PartyMemberApproval *> *)((char *)this + 0xc);
        p->Iter::PointerArrayMemberIteratorImpl();
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x0068EDE0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0068EDE0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Response *> > Iterator;
    Iterator *iterator = (Iterator *)operator new(sizeof(Iterator));
    if (iterator)
    {
        iterator->view = (ECBase::ECDynArray<Response *> *)((char *)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x00693840_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00693840
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Tutorial *> > Iterator;
    Iterator *p = (Iterator *)operator new(sizeof(Iterator));
    if (p != 0)
    {
        p->view = (ECBase::ECDynArray<Tutorial *> *)((char *)this + 0xc);
        new (p) Iterator;
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x00696760_SmartData_Attribute_SetFromText.cpp
// FUNCTION: 0x00696760
template <> inline __declspec(noinline) void ExternalStringAttribute::SetFromText(void *text)
{
    ECBase::ECString local(*Get());
    local = *(ECBase::ECString *)text;
    Set(local);
}

// From src/Data/0x006F5C60_SmartData_Attribute_GetTextInto.cpp
// FUNCTION: 0x006F5C60
template <>
inline __declspec(noinline) void *SmartData::Attribute<unsigned short, SmartData::NoMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::GetTextInto(void *out)
{
    unsigned short value = Get();
    Convert::Uint16ToString(&value, (ECBase::ECString *)out);
    return out;
}

// From src/Data/0x006FD4B0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006FD4B0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ArmyInfo *> > Impl;
    Impl *p = (Impl *)::operator new(0xc);
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ArmyInfo *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x007004F0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x007004F0
template <>
inline __declspec(noinline) SmartData::Attribute<
    MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(MapObject *const &value) throw()
    : InternalStorage<MapObject *>(value)
{
}

// From src/Data/0x007017D0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x007017D0
template <>
inline __declspec(noinline) SmartData::Attribute<
    MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute &other) throw()
    : InternalStorage<MapObject *>(other.value)
{
}

// From src/Data/0x007267A0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x007267A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient *> > *iterator =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient *> > *)::operator new(
            sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient *> >));
    if (iterator)
    {
        iterator->view = (ECBase::ECDynArray<GUI::Ingredient *> *)((char *)this + 0xc);
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient *> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x00726990_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00726990
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe *> > *iterator =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe *> > *)operator new(
            sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe *> >));
    if (iterator)
    {
        iterator->view = (ECBase::ECDynArray<GUI::Recipe *> *)((char *)this + 0xc);
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Recipe *> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x007293C0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x007293C0
template <>
inline __declspec(noinline) SmartData::Attribute<
    FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(FilteredGroupedItemView *const &value) throw()
    : InternalStorage<FilteredGroupedItemView *>(value)
{
}

// From src/Data/0x00729B10_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00729B10
template <>
inline __declspec(noinline) void *SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    FilteredGroupedItemView *v = value;
    if (v != 0)
    {
        void *p = ::operator new(12);
        if (p != 0)
        {
            PointerArrayMemberIteratorImpl<FilteredGroupedItemView> *iterator =
                (PointerArrayMemberIteratorImpl<FilteredGroupedItemView> *)p;
            iterator->view = v;
            new (p) PointerArrayMemberIteratorImpl<FilteredGroupedItemView>;
            iterator->index = 0;
            return iterator;
        }
    }
    return 0;
}

// From src/Data/0x0072A4E0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0072A4E0
template <>
inline __declspec(noinline) SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                 SmartData::ObserverNotification>::Attribute(CCCreature *const
                                                                                                 &value) throw()
    : InternalStorage<CCCreature *>(value)
{
}

// From src/Data/0x0073FC10_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0073FC10
template <>
inline __declspec(noinline) void *SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    Backpack *c = this->value;
    if (c != 0)
    {
        void *p = ::operator new(0xc);
        if (p != 0)
        {
            PointerArrayMemberIteratorImpl<Backpack> *iterator =
                static_cast<PointerArrayMemberIteratorImpl<Backpack> *>(p);
            iterator->view = static_cast<Backpack *>(c);
            new (p) PointerArrayMemberIteratorImpl<Backpack>;
            iterator->index = 0;
            return iterator;
        }
    }
    return 0;
}

// From src/Data/0x0073FC40_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0073FC40
template <>
inline __declspec(noinline) void *SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    PlotItems *v = value;
    if (v != 0)
    {
        PointerArrayMemberIteratorImpl<PlotItems> *result = static_cast<PointerArrayMemberIteratorImpl<PlotItems> *>(
            ::operator new(sizeof(PointerArrayMemberIteratorImpl<PlotItems>)));
        if (result != 0)
        {
            result->view = v;
            new (result) PointerArrayMemberIteratorImpl<PlotItems>;
            result->index = 0;
            return result;
        }
    }
    return 0;
}

// From src/Data/0x0074D3B0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0074D3B0
template <>
inline __declspec(noinline) SmartData::Attribute<
    ItemRepository *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ItemRepository *const &value) throw()
    : InternalStorage<ItemRepository *>(value)
{
}

// From src/Data/0x0074D530_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0074D530
template <>
inline __declspec(noinline) void *SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    void *owner = value;
    if (owner != 0)
    {
        void *mem = ::operator new(0xc);
        if (mem != 0)
        {
            ((PointerArrayMemberIteratorImpl<ItemRepository> *)mem)
                ->PointerArrayMemberIteratorImpl<ItemRepository>::PointerArrayMemberIteratorImpl();
            ((PointerArrayMemberIteratorImpl<ItemRepository> *)mem)->view = (ItemRepository *)owner;
            ((PointerArrayMemberIteratorImpl<ItemRepository> *)mem)->index = 0;
            return mem;
        }
    }
    return 0;
}

// From src/Data/0x0075A010_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0075A010
template <>
inline __declspec(noinline) SmartData::Attribute<Ability *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                                 SmartData::ObserverNotification>::Attribute(Ability *const
                                                                                                 &value) throw()
    : InternalStorage<Ability *>(value)
{
}

// From src/Data/0x0076A220_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0076A220
template <>
inline __declspec(noinline) void *SmartData::Attribute<SmartData::UIntArray, SmartData::IndexedMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray> *p =
        new ((SmartData::UIntArray *)((char *)this + 0xc)) SmartData::ArrayMemberIteratorImpl<SmartData::UIntArray>;
    if (p)
    {

        p->index = 0;
    }
    return p;
}

// From src/Data/0x007AEAD0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x007AEAD0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PartyTacticEntry *> > Iterator;
    Iterator *iterator = static_cast<Iterator *>(::operator new(sizeof(Iterator)));
    if (iterator)
    {
        iterator->view = &this->value;
        iterator = new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x007B27C0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x007B27C0
template <>
inline __declspec(noinline) SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                 SmartData::ObserverNotification>::Attribute(const Attribute
                                                                                                 &other) throw()
    : InternalStorage<unsigned char>(other.value)
{
}

// From src/Data/0x007B52A0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x007B52A0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> Array;
    typedef SmartData::PointerArrayMemberIteratorImpl<Array> Iter;
    void *m = ::operator new(0xc);
    if (m != 0)
    {
        Iter *it = (Iter *)m;
        it->view = (Array *)((char *)this + 0xc);
        new (m) Iter;
        it->index = 0;
        return it;
    }
    return 0;
}

// From src/Data/0x007B67F0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x007B67F0
template <>
inline __declspec(noinline) void *SmartData::Attribute<SmartData::FloatArray, SmartData::IndexedMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::FloatArray> Iterator;
    Iterator *iterator = (Iterator *)operator new(sizeof(Iterator));
    if (iterator)
    {
        iterator->container = (SmartData::FloatArray *)((char *)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x007C3E80_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x007C3E80
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    void *p = ::operator new(12);
    if (p != 0)
    {
        typedef PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCWayPoint *> > Iterator;
        Iterator *iterator = (Iterator *)p;
        iterator->view = (ECBase::ECDynArray<CCWayPoint *> *)((char *)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x007C5550_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x007C5550
template <>
inline __declspec(noinline) SmartData::Attribute<
    MapLocation *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(MapLocation *const &value) throw()
    : InternalStorage<MapLocation *>(value)
{
}

// From src/Data/0x007C6A60_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x007C6A60
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapTravelPoint *> > Iterator;
    Iterator *iterator = (Iterator *)operator new(sizeof(Iterator));
    if (iterator)
    {
        iterator->view = (ECBase::ECDynArray<MapTravelPoint *> *)((char *)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x007C6CD0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x007C6CD0
template <>
inline __declspec(noinline) void *SmartData::Attribute<
    ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<MapLocation *> > Impl;
    Impl *p = (Impl *)::operator new(sizeof(Impl));
    if (p != 0)
    {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<MapLocation *> *)((char *)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

void EmitDataTemplateInstantiations(void *p)
{
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_1;
        new (p) EmitAttrT_1(*static_cast<int const *>(0));
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_2;
        new (p) EmitAttrT_2(*static_cast<const EmitAttrT_2 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_3;
        new (p) EmitAttrT_3(*static_cast<const EmitAttrT_3 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_4;
        static_cast<EmitAttrT_4 *>(p)->EmitAttrT_4::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_5;
        static_cast<EmitAttrT_5 *>(p)->EmitAttrT_5::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_6;
        static_cast<EmitAttrT_6 *>(p)->EmitAttrT_6::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_7;
        static_cast<EmitAttrT_7 *>(p)->EmitAttrT_7::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_8;
        static_cast<EmitAttrT_8 *>(p)->EmitAttrT_8::GetMemberName(static_cast<unsigned int>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_9;
        static_cast<EmitAttrT_9 *>(p)->EmitAttrT_9::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_10;
        static_cast<EmitAttrT_10 *>(p)->EmitAttrT_10::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_11;
        static_cast<EmitAttrT_11 *>(p)->EmitAttrT_11::~Attribute();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCCreature *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_12;
        static_cast<EmitAttrT_12 *>(p)->EmitAttrT_12::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_13;
        static_cast<EmitAttrT_13 *>(p)->EmitAttrT_13::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_14;
        static_cast<EmitAttrT_14 *>(p)->EmitAttrT_14::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Response *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_15;
        static_cast<EmitAttrT_15 *>(p)->EmitAttrT_15::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<Tutorial *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_16;
        static_cast<EmitAttrT_16 *>(p)->EmitAttrT_16::CreateMemberIterator();
    }
    {
        typedef ExternalStringAttribute EmitAttrT_17;
        static_cast<EmitAttrT_17 *>(p)->EmitAttrT_17::SetFromText(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_18;
        new (p) EmitAttrT_18(*static_cast<MapObject *const *>(0));
    }
    {
        typedef SmartData::Attribute<MapObject *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_19;
        new (p) EmitAttrT_19(*static_cast<const EmitAttrT_19 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_20;
        static_cast<EmitAttrT_20 *>(p)->EmitAttrT_20::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_21;
        static_cast<EmitAttrT_21 *>(p)->EmitAttrT_21::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_22;
        new (p) EmitAttrT_22(*static_cast<FilteredGroupedItemView *const *>(0));
    }
    {
        typedef SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_23;
        static_cast<EmitAttrT_23 *>(p)->EmitAttrT_23::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<CCCreature *, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_24;
        new (p) EmitAttrT_24(*static_cast<CCCreature *const *>(0));
    }
    {
        typedef SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_25;
        static_cast<EmitAttrT_25 *>(p)->EmitAttrT_25::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_26;
        static_cast<EmitAttrT_26 *>(p)->EmitAttrT_26::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_27;
        new (p) EmitAttrT_27(*static_cast<ItemRepository *const *>(0));
    }
    {
        typedef SmartData::Attribute<Ability *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_28;
        new (p) EmitAttrT_28(*static_cast<Ability *const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_29;
        static_cast<EmitAttrT_29 *>(p)->EmitAttrT_29::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_30;
        new (p) EmitAttrT_30(*static_cast<const EmitAttrT_30 *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *>,
                                     SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_31;
        static_cast<EmitAttrT_31 *>(p)->EmitAttrT_31::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<SmartData::FloatArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_32;
        static_cast<EmitAttrT_32 *>(p)->EmitAttrT_32::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<CCWayPoint *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_33;
        static_cast<EmitAttrT_33 *>(p)->EmitAttrT_33::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<MapLocation *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_34;
        new (p) EmitAttrT_34(*static_cast<MapLocation *const *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapTravelPoint *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_35;
        static_cast<EmitAttrT_35 *>(p)->EmitAttrT_35::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_36;
        static_cast<EmitAttrT_36 *>(p)->EmitAttrT_36::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_37;
        static_cast<EmitAttrT_37 *>(p)->EmitAttrT_37::GetTextInto(static_cast<void *>(0));
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<ArmyInfo *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_38;
        static_cast<EmitAttrT_38 *>(p)->EmitAttrT_38::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ItemRepository *, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_39;
        static_cast<EmitAttrT_39 *>(p)->EmitAttrT_39::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<SmartData::UIntArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            EmitAttrT_40;
        static_cast<EmitAttrT_40 *>(p)->EmitAttrT_40::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<ECBase::ECDynArray<MapLocation *>, SmartData::IndexedPointerMemberLookup,
                                     SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_41;
        static_cast<EmitAttrT_41 *>(p)->EmitAttrT_41::CreateMemberIterator();
    }
    {
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                                                    SmartData::InternalStorage, SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            EmitAttrT_42;
        static_cast<EmitAttrT_42 *>(p)->EmitAttrT_42::FindMember(static_cast<unsigned int>(0));
    }
}
