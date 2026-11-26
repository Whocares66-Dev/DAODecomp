#include "ECBase/ECString.h"
#include "SmartData/ExternalStorage.h"
#include "SmartData/Attribute.h"
#include "AbilityInstance.h"
#include "PartyTactics.h"
#include "SmartData/ObserverNotification.h"
#include "Stub.h"
#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h" // verified class header (tools/adopt.py)
#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include "SmartData/ArrayMemberIteratorImpl.h"

// From src/Data/0x00696800_SmartData_Attribute_GetTextInto.cpp
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
    SmartData::ObserverNotification>
    ExternalStringAttribute;

// FUNCTION: 0x00696800
template <> void* ExternalStringAttribute::GetTextInto(void* out)
{
    *(ECBase::ECString*)out = *Get();
    return out;
}

// From src/Data/0x00696950_SmartData_Attribute_Attribute.cpp
inline SmartData::IAttribute::~IAttribute() { }

// FUNCTION: 0x00696950
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
    SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x0069FB40_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0069FB40
template <>
SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<short>(other.value)
{
}

// From src/Data/0x006A4520_SmartData_Attribute_Attribute.cpp
// No hash containers are used in this translation unit.
class PortraitProperties;

// FUNCTION: 0x006A4520
template <>
SmartData::Attribute<PortraitProperties*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(PortraitProperties* const& value)
    : InternalStorage<PortraitProperties*>(value)
{
}

// From src/Data/0x006A4570_SmartData_Attribute_GetMemberCount.cpp
// FUNCTION: 0x006A4570
template <>
int SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberCount()
{
    AbilityInstance* p = this->value;
    if (p != 0)
        return p->GetMemberCount();
    return 0;
}

// From src/Data/0x006A4590_SmartData_Attribute_GetOwner.cpp
// FUNCTION: 0x006A4590
template <>
void* SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetOwner()
{
    AbilityInstance* o = this->value;
    if (o != 0) {
        return o->GetOwner();
    }
    return 0;
}

// From src/Data/0x006A45C0_SmartData_Attribute_Attribute.cpp
class CCCreatureStats;

// FUNCTION: 0x006A45C0
template <>
SmartData::Attribute<CCCreatureStats*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(CCCreatureStats* const& value)
    : InternalStorage<CCCreatureStats*>(value)
{
}

// From src/Data/0x006A45F0_SmartData_Attribute_SetFromAttribute.cpp
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>
    IntAttribute;

// FUNCTION: 0x006A45F0
template <> bool IntAttribute::SetFromAttribute(void* other)
{
    IntAttribute* o = (IntAttribute*)other;
    int* a = o->GetTypeTag();
    int* b = this->GetTypeTag();
    if (b == a) {
        Set(o->Get());
        return true;
    }
    return false;
}

// From src/Data/0x006A4650_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class DragData
{
};
}

// FUNCTION: 0x006A4650
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value)
    : InternalStorage<GUI::DragData*>(value)
{
}

// From src/Data/0x006A4720_SmartData_Attribute_Attribute.cpp
class Inventory;

// FUNCTION: 0x006A4720
template <>
SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(Inventory* const& value)
    : InternalStorage<Inventory*>(value)
{
}

// From src/Data/0x006A47F0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006A47F0
template <>
SmartData::Attribute<PartyTactics*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(PartyTactics* const& value)
    : InternalStorage<PartyTactics*>(value)
{
}

// From src/Data/0x006A4990_SmartData_Attribute_FindMember.cpp
namespace SmartData
{
extern int g_nullAttribute;

}

// FUNCTION: 0x006A4990
template <>
void* SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    if (*p != 0) {
        return ((Stub*)(*p + 0x1c))->CallVirtualSlot0(token);
    }
    return &g_nullAttribute;
}

// From src/Data/0x006A4A10_SmartData_Attribute_RemoveMember.cpp
// FUNCTION: 0x006A4A10
template <>
void SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::RemoveMember(unsigned int key)
{
    AbilityInstance** p = GetValueAddress();
    if (*p != 0) {
        (*p)->RemoveMember(key);
    }
    this->NotifyObservers();
}

// From src/Data/0x006A4A40_SmartData_Attribute_SetMemberName.cpp
// FUNCTION: 0x006A4A40
template <>
unsigned char SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetMemberName(void* name, unsigned int key)
{
    AbilityInstance** p = GetValueAddress();
    if (*p != 0) {
        return (*p)->SetMemberName(name, key);
    }
}

// From src/Data/0x006A4AE0_SmartData_Attribute_CreateMemberIterator.cpp
class Equipment;

// FUNCTION: 0x006A4AE0
template <>
void* SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    Equipment* v = this->value;
    if (v != 0) {
        void* p = ::operator new(0xc);
        if (p != 0) {
            PointerArrayMemberIteratorImpl<Equipment>* it = (PointerArrayMemberIteratorImpl<Equipment>*)p;
            new (it) PointerArrayMemberIteratorImpl<Equipment>;
            it->view = v;
            it->index = 0;
            return it;
        }
    }
    return 0;
}

// From src/Data/0x006A4B90_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006A4B90
template <>
void* SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    Inventory* owner = value;
    if (owner != 0) {
        SmartData::PointerArrayMemberIteratorImpl<Inventory>* result
            = static_cast<SmartData::PointerArrayMemberIteratorImpl<Inventory>*>(
                ::operator new(sizeof(SmartData::PointerArrayMemberIteratorImpl<Inventory>)));
        if (result != 0) {
            result->view = owner;
            new (result) SmartData::PointerArrayMemberIteratorImpl<Inventory>;
            result->index = 0;
            return result;
        }
        return 0;
    }
    return 0;
}

// From src/Data/0x006A4C20_SmartData_Attribute_AddMember.cpp
// FUNCTION: 0x006A4C20
template <>
void SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::AddMember(unsigned int key, void* value)
{
    AbilityInstance** p = GetValueAddress();
    if (*p != 0) {
        (*p)->AddMember(key, value);
    }
    this->NotifyObservers();
}

// From src/Data/0x006AEE50_SmartData_Attribute_GetMemberName.cpp
class CCreatureAttribute;

// FUNCTION: 0x006AEE50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCreatureAttribute*> >::GetMemberName(
        GetValueAddress(), key);
}

// From src/Data/0x006AEE70_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006AEE70
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute*> > Iterator;
    Iterator* p = (Iterator*)::operator new(sizeof(Iterator));
    if (p) {
        p->view = (ECBase::ECDynArray<CCreatureAttribute*>*)((char*)this + 0xc);
        new (p) Iterator;
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x006AEFE0_SmartData_Attribute_GetMemberName.cpp
class ClassRank;

// FUNCTION: 0x006AEFE0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ClassRank*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank*> >::GetMemberName(
        GetValueAddress(), key);
}

// From src/Data/0x006AF000_SmartData_Attribute_CreateMemberIterator.cpp
__forceinline void* operator new(unsigned int size, ECBase::ECDynArray<ClassRank*>* owner)
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank*> > Iterator;
    Iterator* result = (Iterator*)::operator new(size);
    if (result)
        result->view = owner;
    return result;
}

// FUNCTION: 0x006AF000
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ClassRank*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank*> > Iterator;
    Iterator* result = new ((ECBase::ECDynArray<ClassRank*>*)((char*)this + 0xc)) Iterator;
    if (result)
        result->index = 0;
    return result;
}

// From src/Data/0x006AF1A0_SmartData_Attribute_GetMemberName.cpp
class EffectGUIInfo;

// FUNCTION: 0x006AF1A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<EffectGUIInfo*> >::GetMemberName(
        GetValueAddress(), key);
}

// From src/Data/0x006AF1C0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006AF1C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = ::operator new(0xc);
    if (p != 0) {
        SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo*> >* iterator
            = (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo*> >*)p;
        iterator->view = (ECBase::ECDynArray<EffectGUIInfo*>*)((char*)this + 0xc);
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo*> >;
        iterator->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x006B00E0_SmartData_Attribute_GetMemberName.cpp
typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>
    ShortAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<ShortAttribute>, SmartData::IndexedMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>
    ShortAttributeArray;

// FUNCTION: 0x006B00E0
template <> void* ShortAttributeArray::GetMemberName(unsigned int key)
{
    return SmartData::IndexedMemberLookup<ECBase::ECDynArray<ShortAttribute> >::GetMemberName(GetValueAddress(), key);
}

// From src/Data/0x006B0100_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006B0100
template <>
void* SmartData::Attribute<SmartData::ShortArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::ShortArray> Iterator;
    Iterator* iterator = (Iterator*)::operator new(sizeof(Iterator));
    if (iterator != 0) {
        iterator->Iterator::ArrayMemberIteratorImpl();
        iterator->container = (SmartData::ShortArray*)((char*)this + 0xc);
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x006B3C80_SmartData_Attribute_Attribute.cpp
// IAttribute does not use hash_map; avoid its conflicting STL vector declaration.

class CCreatureAttribute;

// FUNCTION: 0x006B3C80
template <>
SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<CCreatureAttribute*> const& value)
    : InternalStorage<ECBase::ECDynArray<CCreatureAttribute*> >(value)
{
}

// From src/Data/0x006B3D00_SmartData_Attribute_Attribute.cpp
class ClassRank;

// FUNCTION: 0x006B3D00
template <>
SmartData::Attribute<ECBase::ECDynArray<ClassRank*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<ClassRank*> const& value)
    : InternalStorage<ECBase::ECDynArray<ClassRank*> >(value)
{
}

// From src/Data/0x006B3E00_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006B3E00
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<SmartData::Attribute<short,
        SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > const& value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup,
          SmartData::InternalStorage, SmartData::ObserverNotification> > >(value)
{
}

// From src/Data/0x006B3F80_SmartData_Attribute_Set.cpp
typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>
    ShortAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<ShortAttribute>, SmartData::IndexedMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>
    ShortAttributeArray;

// out of line in the exe (the array's operator!=): declared, not instantiated here
template <> bool ECBase::ECDynArray<ShortAttribute>::operator!=(const ECDynArray& other);

// FUNCTION: 0x006B3F80
template <> ShortAttributeArray* ShortAttributeArray::Set(const ECBase::ECDynArray<ShortAttribute>& value)
{
    if (this->value != value) {
        this->value = value;
        void (ShortAttributeArray::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// From src/Data/0x006B9D40_SmartData_Attribute_SetFromText.cpp
typedef SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>
    ShortAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<ShortAttribute>, SmartData::IndexedMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>
    ShortAttributeArray;

// FUNCTION: 0x006B9D40
template <> void ShortAttributeArray::SetFromText(void* text)
{
    ECBase::ECDynArray<ShortAttribute> tmp(*GetValueAddress());
    SmartData::ArrayFromText(text, &tmp);
    Set(tmp);
}

// From src/Data/0x006BFAE0_SmartData_Attribute_GetTextInto.cpp
namespace GUI
{
class DragData;
}

// FUNCTION: 0x006BFAE0
template <>
void* SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetTextInto(void* out)
{
    ECBase::ECString::AssignInt((int)Get(), (ECBase::ECString*)out);
    return out;
}
