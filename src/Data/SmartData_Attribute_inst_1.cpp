#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include "Stub.h"
#include <new>
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
#include <windows.h>

// From src/Data/0x00403280_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x00403280
template<>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECString const& value) : InternalStorage<ECBase::ECString>(value) {}

// From src/Data/0x00403310_SmartData_Attribute_Attribute.cpp
namespace AbilityInstance_ns {}
class AbilityInstance;

namespace SmartData {

inline IAttribute::~IAttribute() {}

}





// FUNCTION: 0x00403310
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x00403380_SmartData_Attribute_Set.cpp
// FUNCTION: 0x00403380
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(const ECBase::ECString& text)
{
    if (this->value != const_cast<ECBase::ECString*>(&text)) {
        this->value = text;
        // the observers through Observable's slot 3 (NotifyObservers), called by member pointer: the vcall thunk 0x00868040
        void (Attribute::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// From src/Data/0x004033C0_SmartData_Attribute_SetFromText.cpp
#pragma inline_depth(0)
// FUNCTION: 0x004033C0
template <>
void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECString local(*GetValueAddress());
    local = *(const ECBase::ECString*)text;
    Set(local);
}

// From src/Data/0x00403460_SmartData_Attribute_GetTextInto.cpp
// FUNCTION: 0x00403460
template <>
void* SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    ECBase::ECString* p = (ECBase::ECString*)this->GetValueAddress();
    ECBase::ECString& (ECBase::ECString::*copy)(const ECBase::ECString&) = &ECBase::ECString::operator=;
    (((ECBase::ECString*)out)->*copy)(*p);
    return out;
}

// From src/Data/0x00403A50_SmartData_Attribute_GetNumber.cpp
// FUNCTION: 0x00403A50
template <>
double SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    return (double)Get();
}

// From src/Data/0x00408240_SmartData_Attribute_FindMember.cpp
// FUNCTION: 0x00408240
void* SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int id)
{
    return NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > >::FindMember(GetValueAddress(), id);
}

// From src/Data/0x00408260_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x00408260
void* SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return NamedMemberLookup<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > >::GetMemberName(GetValueAddress(), key);
}

// From src/Data/0x004133C0_SmartData_Attribute_SetFromText.cpp
struct String {
    static void TextToInt(void* text, int* value);
};


// FUNCTION: 0x004133C0
template <>
void SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    int value = Get();
    String::TextToInt(text, &value);
    Set(value);
}

// From src/Data/0x004564F0_SmartData_Attribute_AddNamedMember.cpp
// FUNCTION: 0x004564F0 SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int>>,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::AddNamedMember

// The header's inline AddNamedMember, emitted out of line as the exe has it.
#pragma inline_depth(0)
void dao_emit_AddNamedMember(SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* table,
                             const ECBase::ECString& name, SmartData::IAttribute* member)
{
    table->AddNamedMember(name, member);
}
#pragma inline_depth()

// From src/Data/0x00478190_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x00478190
template<>
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(bool const& value) : InternalStorage<bool>(value) {}

// From src/Data/0x00478230_SmartData_Attribute_GetNumber.cpp
// FUNCTION: 0x00478230
template <>
double SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    char v = ((Stub*)this)->GetByte_0xC();
    if (v != 0) {
        return 1.0;
    }
    return 0.0;
}

// From src/Data/0x00489C40_SmartData_Attribute_SetFromText.cpp
void __cdecl ParseBoolFromWString(void* text, bool* out);

// FUNCTION: 0x00489C40
template <>
void SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    bool value = Get();
    ParseBoolFromWString(text, &value);
    Set(value);
}

// From src/Data/0x00489C80_SmartData_Attribute_GetTextInto.cpp
void __cdecl FormatBoolToWString(bool* value, void* out);


// FUNCTION: 0x00489C80
template <>
void* SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    unsigned char b = ((Stub*)this)->GetByte_0xC();
    FormatBoolToWString((bool*)&b, out);
    return out;
}

// From src/Data/0x0048D160_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0048D160
template <>
SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<bool>(other.value) {}

// From src/Data/0x0048D190_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0048D190
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECString>(other.value) {}

// From src/Data/0x004985C0_SmartData_Attribute_Set.cpp
// FUNCTION: 0x004985C0
template <>
SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*
SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(short value)
{
    if (this->value != value) {
        this->value = value;
        // the observers through Observable's slot 3 (NotifyObservers), called by member pointer: the vcall thunk 0x00868040
        void (Attribute::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// From src/Data/0x004985F0_SmartData_Attribute_GetNumber.cpp
// FUNCTION: 0x004985F0
template <>
double SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    return (double)(int)Get();
}

// From src/Data/0x00498650_SmartData_Attribute_Attribute.cpp
class AbilityInstance;

// FUNCTION: 0x00498650
template <>
SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(AbilityInstance* const& value) : InternalStorage<AbilityInstance*>(value) {}

// From src/Data/0x00498680_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x00498680
template <>
SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(short const& value) : InternalStorage<short>(value) {}

// From src/Data/0x004A1D20_SmartData_Attribute_SetFromText.cpp
namespace SmartData {
template <class T> void __cdecl StringToValue(const ECBase::ECString& text, T* value);  // <short> 0x004A06C0
}

// FUNCTION: 0x004A1D20
template <>
void SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    short value = Get();
    StringToValue<short>(*(const ECBase::ECString*)text, &value);
    Set(value);
}

// From src/Data/0x004A1D60_SmartData_Attribute_GetTextInto.cpp
namespace SmartData {
template <class T> void __cdecl ValueToString(const T* value, void* out);  // <short> 0x004A0770
}

// FUNCTION: 0x004A1D60
template <>
void* SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetTextInto(void* out)
{
    short value = Get();
    ValueToString<short>(&value, out);
    return out;
}

// From src/Data/0x004A9730_SmartData_Attribute_Attribute.cpp
namespace GUI {
class DragData {};
}

// FUNCTION: 0x004A9730
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value) : InternalStorage<GUI::DragData*>(value) {}

// From src/Data/0x004A97D0_SmartData_Attribute_Set.cpp
// FUNCTION: 0x004A97D0
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(int value)
{
    if (this->value != value) {
        this->value = value;
        // the observers through Observable's slot 3 (NotifyObservers), called by member pointer: the vcall thunk 0x00868040
        void (Attribute::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// From src/Data/0x004A97F0_SmartData_Attribute_GetNumber.cpp
// FUNCTION: 0x004A97F0
template <>
double SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetNumber()
{
    unsigned int v = (unsigned int)Get();
    return (double)v;
}

// From src/Data/0x004A98A0_SmartData_Attribute_operator.cpp
namespace SmartData {


typedef Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> ECStringAttribute;
bool operator==(const ECStringAttribute& a, const ECStringAttribute& b);
}

// FUNCTION: 0x004A98A0
bool SmartData::operator==(const ECStringAttribute& a, const ECStringAttribute& b)
{
    return ((ECBase::ECString*)((Stub*)&a)->GetAddress_0xC())->operator==(*(const ECBase::ECString*)((Stub*)&b)->GetAddress_0xC());
}

// From src/Data/0x004AB9A0_SmartData_Attribute_GetMemberName.cpp
class PRCInstalledContent;

// FUNCTION: 0x004AB9A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCInstalledContent*> >::GetMemberName(GetValueAddress(), key);
}

// From src/Data/0x004AB9C0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x004AB9C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCInstalledContent*> > Impl;
    Impl* p = (Impl*)::operator new(sizeof(Impl));
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PRCInstalledContent*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x004ABB30_SmartData_Attribute_GetMemberName.cpp
class PRCDownloadingContent;

// FUNCTION: 0x004ABB30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCDownloadingContent*> >::GetMemberName(GetValueAddress(), key);
}

// From src/Data/0x004ABB50_SmartData_Attribute_CreateMemberIterator.cpp
// Candidate for 0x004ABB50 SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator. Check: python tools/daocheck.py <this file>




// FUNCTION: 0x004ABB50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCDownloadingContent*> > Impl;
    Impl* p = (Impl*)::operator new(0xc);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PRCDownloadingContent*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x004ABCC0_SmartData_Attribute_GetMemberName.cpp
class PRCOffer;

// FUNCTION: 0x004ABCC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer*> >::GetMemberName(GetValueAddress(), key);
}

// From src/Data/0x004ABCE0_SmartData_Attribute_CreateMemberIterator.cpp
namespace ECBase {
class PRCOffer;
}


// FUNCTION: 0x004ABCE0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::PRCOffer*> > Impl;
    Impl* p = (Impl*)::operator new(0xc);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ECBase::PRCOffer*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x004AC730_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x004AC730
template <>
SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const ECBase::ECDynArray<ECBase::ECString>& value) : InternalStorage<ECBase::ECDynArray<ECBase::ECString> >(value) {}

// From src/Data/0x004AC7B0_SmartData_Attribute_Set.cpp
// FUNCTION: 0x004AC7B0
template <>
SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*
SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(const ECBase::ECDynArray<ECBase::ECString>& value)
{
    if (this->value != value) {
        this->value = value;
        // the observers through Observable's slot 3 (NotifyObservers), called by member pointer: the vcall thunk 0x00868040
        void (Attribute::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// From src/Data/0x004AC900_SmartData_Attribute_Attribute.cpp
class PRCInstalledContent;

// FUNCTION: 0x004AC900
template<>
SmartData::Attribute<ECBase::ECDynArray<PRCInstalledContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<PRCInstalledContent*> const& value) : InternalStorage<ECBase::ECDynArray<PRCInstalledContent*>>(value) {}
