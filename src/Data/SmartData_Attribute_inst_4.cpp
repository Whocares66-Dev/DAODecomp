#include "SmartData/Attribute.h"
#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include <LocString.h>
#include "Stub.h"
#include "TlkString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include <new>
#include "SmartData/ArrayMemberIteratorImpl.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "SmartData/ArrayMemberIteratorImpl.h"
#include <string>
#include "AbilityInstance.h"

// From src/Data/0x005DDB90_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x005DDB90
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(float const& value)
    : InternalStorage<float>(value)
{
}

// From src/Data/0x005DDBC0_SmartData_Attribute_Set.cpp
// FUNCTION: 0x005DDBC0
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Set(float value)
{
    if (this->value != value) {
        this->value = value;
        // through the vcall thunk 0x00868040 (Observable's slot 3)
        void (Messages::Observable::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (static_cast<ObserverNotification*>(this)->*notify)(this);
    }
    return this;
}

// From src/Data/0x005DDC10_SmartData_Attribute_SetFromAttribute.cpp
// FUNCTION: 0x005DDC10
template <>
bool SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetFromAttribute(void* other)
{
    Attribute* source = (Attribute*)other;
    int* tag = source->GetTypeTag();
    if (GetTypeTag() == tag) {
        Set(source->Get());
        return true;
    }
    return false;
}

// From src/Data/0x005DDC70_SmartData_Attribute_Attribute.cpp
inline SmartData::IAttribute::~IAttribute() { }
// IAttribute does not use hash_map. Its legacy dependency conflicts with

// FUNCTION: 0x005DDC70
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x005DDE30_SmartData_Attribute_GetTextInto.cpp
// FUNCTION: 0x005DDE30
template <>
void* SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetTextInto(void* out)
{
    LocString* loc = (LocString*)this->GetValueAddress();
    void* text = loc->GetText();
    ((ECBase::ECString*)out)->operator=(*(ECBase::ECString*)text);
    return out;
}

// From src/Data/0x005DFEC0_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x005DFEC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                               SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
        SmartData::InternalStorage, SmartData::ObserverNotification> > >::GetMemberName(GetValueAddress(), index);
}

// From src/Data/0x005DFFB0_SmartData_Attribute_HasMember.cpp
struct DynArrayHeader {
    int unk00;
    int first;
    int last;
};

// FUNCTION: 0x005DFFB0
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                             SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int
        index)
{
    DynArrayHeader* p = (DynArrayHeader*)this->GetValueAddress();
    unsigned int count;
    if (p->first == 0) {
        count = 0;
    } else {
        count = (unsigned int)((p->last - p->first) / 0x28);
    }
    return index < count;
}

// From src/Data/0x005DFFF0_SmartData_Attribute_GetMemberCount.cpp
// FUNCTION: 0x005DFFF0
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                             SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    return this->value.InlineSize();
}

// From src/Data/0x005E0010_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x005E0010
template <>
void* SmartData::Attribute<SmartData::StringArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::StringArray> Impl;
    Impl* p = (Impl*)::operator new(0xc);
    if (p != 0) {
        p->Impl::ArrayMemberIteratorImpl();
        p->container = (SmartData::StringArray*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x005E06E0_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x005E06E0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup,
                               SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup,
        SmartData::InternalStorage, SmartData::ObserverNotification> > >::GetMemberName(GetValueAddress(), index);
}

// From src/Data/0x005E0730_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x005E0730
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup,
                               SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::IntArray> Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->container = (SmartData::IntArray*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x005E0760_SmartData_Attribute_HasMember.cpp
// FUNCTION: 0x005E0760
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup,
                             SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int
        index)
{
    int* p = (int*)this->GetValueAddress();
    return index < (p[1] == 0 ? 0u : (unsigned int)((p[2] - p[1]) >> 4));
}

// From src/Data/0x005E3800_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x005E3800
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const T&
        value)
    : InternalStorage<T>(value)
{
}

// From src/Data/0x005E3E60_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x005E3E60
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const T&
        value)
    : InternalStorage<T>(value)
{
}

// From src/Data/0x005E4060_SmartData_Attribute_SetFromText.cpp
namespace SmartData
{
// no header declares it: the text parser of array attributes, one instantiation per array type (cdecl)
template <class T> void ArrayFromText(void* text, T& values);
}

// FUNCTION: 0x005E4060
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                              SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void*
        text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, values);
    Set(values);
}

// From src/Data/0x005E4C10_SmartData_Attribute_SetFromText.cpp
namespace SmartData
{
// no header declares it: the text parser of array attributes, one instantiation per array type (cdecl)
template <class T> void ArrayFromText(void* text, T& values);
}

// FUNCTION: 0x005E4C10
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup,
                              SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void*
        text)
{
    T values(*GetValueAddress());
    ArrayFromText(text, values);
    Set(values);
}

// From src/Data/0x005E5350_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x005E5350
template <>
SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<float>(other.value)
{
}

// From src/Data/0x005E5A20_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x005E5A20
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
          SmartData::InternalStorage, SmartData::ObserverNotification> > >(other.value)
{
}

// From src/Data/0x005E5BA0_SmartData_Attribute_Attribute.cpp
// Keep the unused STL vector pulled in by hash_map separate from the verified vector declaration.

// FUNCTION: 0x005E5BA0
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >, SmartData::IndexedMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<int> > >(other.value)
{
}

// From src/Data/0x005E60A0_SmartData_Attribute_SetFromText.cpp
namespace String
{
void __cdecl ToFloat(void* text, float* value); // 0x00458470; no header declares it
}

// FUNCTION: 0x005E60A0
template <>
void SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetFromText(void* text)
{
    float value = Get();
    String::ToFloat(text, &value);
    Set(value);
}

// From src/Data/0x005E60E0_SmartData_Attribute_GetTextInto.cpp
// Candidate for 0x005E60E0 SmartData::Attribute<float,...>::GetTextInto.

namespace String
{
void __cdecl FromFloat(float* value, void* textOut);
}

// FUNCTION: 0x005E60E0
template <>
void* SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetTextInto(void* out)
{
    float f = ((Stub*)this)->GetFloat_0xC();
    String::FromFloat(&f, out);
    return out;
}

// From src/Data/0x0060C020_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class DragData
{
};
}

// FUNCTION: 0x0060C020
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value)
    : InternalStorage<GUI::DragData*>(value)
{
}

// From src/Data/0x0060C0C0_SmartData_Attribute_GetMemberId.cpp
// FUNCTION: 0x0060C0C0
template <>
unsigned int SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberId(void* name)
{
    AbilityInstance* ability = Get();
    if (ability != 0) {
        return static_cast<SmartData::IAttribute&>(*ability).GetMemberId(name);
    }
    return 0;
}

// From src/Data/0x00621F20_SmartData_Attribute_Attribute.cpp
namespace GUI
{
namespace GUICommunityFeatures
{
    class GUIAchievementInfo
    {
    };
}
}

// FUNCTION: 0x00621F20
template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo*, SmartData::PointerMemberLookup,
    SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(GUI::GUICommunityFeatures::GUIAchievementInfo* const& value)
    : InternalStorage<GUI::GUICommunityFeatures::GUIAchievementInfo*>(value)
{
}
