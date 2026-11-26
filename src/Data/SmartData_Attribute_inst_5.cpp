#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include "SmartData/ObserverNotification.h"
#include "Stub.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"
#include <new>
#include "ObjectIDArrayIteratorImpl.h"
#include "CCCreature.h"
#include "PartyPickerEntry.h"
#include "SmartData/ArrayMemberIteratorImpl.h"
#include "SmartData/ExternalStorage.h"

// From src/Data/0x00624D80_SmartData_Attribute_Attribute.cpp
namespace GUI
{
namespace GUICommunityFeatures
{
    struct tagFilterData;
}
}

// FUNCTION: 0x00624D80
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>,
    SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> const&
        value)
    : InternalStorage<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> >(value)
{
}

// From src/Data/0x00625080_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x00625080
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECString>(other.value)
{
}

// From src/Data/0x0062A120_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0062A120
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<int>(other.value)
{
}

// From src/Data/0x0062B7C0_SmartData_Attribute_Attribute.cpp
template <> void std::vector<void*>::_Tidy() throw();
inline SmartData::IAttribute::~IAttribute() { }
class AbilityGUIInfo;

// FUNCTION: 0x0062B7C0
template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x0062F740_SmartData_Attribute_FindMember.cpp
namespace SmartData
{
extern int g_nullAttribute;

}

class CCCreature;

// FUNCTION: 0x0062F740
template <>
void* SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    if (*p != 0) {
        return ((Stub*)(*p + 0x34))->CallVirtualSlot0(token);
    }
    return &g_nullAttribute;
}

// From src/Data/0x00631A10_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x00631A10
template <>
void* SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return this->ObjectIDArrayMemberLookup<ECBase::ECDynArray<unsigned int> >::GetMemberName(GetValueAddress(), key);
}

// From src/Data/0x00631A30_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00631A30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* mem = ::operator new(12);
    if (mem != 0) {
        return new (mem) ObjectIDArrayIteratorImpl((ECBase::ECDynArray<unsigned int>*)((char*)this + 0xc));
    }
    return 0;
}

// From src/Data/0x00631C30_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x00631C30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature*> >::GetMemberName(
        GetValueAddress(), key);
}

// From src/Data/0x00631CC0_SmartData_Attribute_FindMember.cpp
void __cdecl _invalid_parameter_noinfo();

namespace SmartData
{
extern int g_nullAttribute;

}

// FUNCTION: 0x00631CC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    ECBase::ECDynArray<CCCreature*>* arr = (ECBase::ECDynArray<CCCreature*>*)((Stub*)this)->GetAddress_0xC();
    if (token < arr->size()) {
        CCCreature*& element = (*arr)[token];
        if (element != 0) {
            return (void*)((char*)element + 0x34);
        }
        return (void*)0;
    }
    return (void*)&SmartData::g_nullAttribute;
}

// From src/Data/0x006323E0_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x006323E0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry*> >::GetMemberName(
        GetValueAddress(), key);
}

// From src/Data/0x006334D0_SmartData_Attribute_operator.cpp
// FUNCTION: 0x006334D0
bool operator==(
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>&
        a,
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>&
        b)
{
    char x = ((Stub*)&a)->GetByte_0xC();
    char y = ((Stub*)&b)->GetByte_0xC();
    return x == y;
}

// From src/Data/0x00633570_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x00633570
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup,
                               SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return this->SmartData::IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup,
        SmartData::InternalStorage, SmartData::ObserverNotification> > >::GetMemberName(GetValueAddress(), key);
}

// From src/Data/0x00633590_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00633590
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup,
                               SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::BoolArray> Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->container = &value;
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x00635000_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x00635000
template <>
SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const ECBase::ECDynArray<unsigned int>& value)
    : InternalStorage<ECBase::ECDynArray<unsigned int> >(value)
{
}

// From src/Data/0x00635080_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x00635080
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const ECBase::ECDynArray<SmartData::Attribute<bool,
        SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >& value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup,
          SmartData::InternalStorage, SmartData::ObserverNotification> > >(value)
{
}

// From src/Data/0x006351C0_SmartData_Attribute_Attribute.cpp
struct PartyPickerEntry;

// FUNCTION: 0x006351C0
template <>
SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<PartyPickerEntry*> const&
        value)
    : InternalStorage<ECBase::ECDynArray<PartyPickerEntry*> >(value)
{
}

// From src/Data/0x006354E0_SmartData_Attribute_SetFromText.cpp
// FUNCTION: 0x006354E0
template <>
void SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<unsigned int> local(*GetValueAddress());
    SmartData::ArrayFromText(text, &local);
    Set(local);
}

// From src/Data/0x00635560_SmartData_Attribute_Set.cpp
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>
    BoolAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<BoolAttribute>, SmartData::IndexedMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>
    BoolAttributeArray;

// out of line in the exe (the array's operator!=): declared, not instantiated here
template <> bool ECBase::ECDynArray<BoolAttribute>::operator!=(const ECDynArray& other);

// FUNCTION: 0x00635560
template <> BoolAttributeArray* BoolAttributeArray::Set(const ECBase::ECDynArray<BoolAttribute>& value)
{
    if (this->value != value) {
        this->value = value;
        void (BoolAttributeArray::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// From src/Data/0x006367D0_SmartData_Attribute_Attribute.cpp
class CCCreature;

// FUNCTION: 0x006367D0
template <>
SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<CCCreature*> const& value)
    : InternalStorage<ECBase::ECDynArray<CCCreature*> >(value)
{
}

// From src/Data/0x00689AD0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x00689AD0
template <>
SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<unsigned int>(other.value)
{
}

// From src/Data/0x0068EDC0_SmartData_Attribute_GetMemberName.cpp
class Response;

// FUNCTION: 0x0068EDC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Response*> >::GetMemberName(GetValueAddress(), key);
}

// From src/Data/0x0068F950_SmartData_Attribute_Attribute.cpp
class Response;

// FUNCTION: 0x0068F950
template <>
SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<Response*> >(other.value)
{
}

// From src/Data/0x0068F9D0_SmartData_Attribute_Attribute.cpp
class Response;

// FUNCTION: 0x0068F9D0
template <>
SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<Response*> const& value)
    : InternalStorage<ECBase::ECDynArray<Response*> >(value)
{
}

// From src/Data/0x00693820_SmartData_Attribute_GetMemberName.cpp
class Tutorial;

// FUNCTION: 0x00693820
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial*> >::GetMemberName(GetValueAddress(), key);
}

// From src/Data/0x00693960_SmartData_Attribute_Attribute.cpp
class Tutorial;

// FUNCTION: 0x00693960
template <>
SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<Tutorial*> const& value)
    : InternalStorage<ECBase::ECDynArray<Tutorial*> >(value)
{
}

// From src/Data/0x00693C90_SmartData_Attribute_Attribute.cpp
class Tutorial;

// FUNCTION: 0x00693C90
template <>
SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<Tutorial*> >(other.value)
{
}

// From src/Data/0x00696730_SmartData_Attribute_Set.cpp
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
    SmartData::ObserverNotification>
    ExternalStringAttribute;

// FUNCTION: 0x00696730
template <> ExternalStringAttribute* ExternalStringAttribute::Set(const ECBase::ECString& value)
{
    if (this->value->operator!=((ECBase::ECString*)&value)) {
        *this->value = value;
        void (ExternalStringAttribute::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}
