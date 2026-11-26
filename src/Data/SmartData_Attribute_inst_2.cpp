#include "SmartData/Attribute.h"
#include "CClientExoApp.h"
#include "CCObject.h"
#include "SmartData/NullAttribute.h"
#include "GUI/HighlightInfo.h"
#include "ECBase/ECDynArray.h"
#include <new>
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include "GUIISOEntry.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "GUI/GUIScreenshotInfo.h"
#include "GUI/GUICommunityFeatures.h"
#include "AbilityInstance.h"
#include "AbilityGUIInfo.h"
#include "SmartData/ArrayMemberIteratorImpl.h"
#include "CCCreature.h"

// From src/Data/0x0060C150_SmartData_Attribute_FindMember.cpp
// FUNCTION: 0x0060C150
template <>
void* SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    CCObject* object = g_clientExoApp->GetObjectById(*GetValueAddress());
    if (object != 0) {
        return ((Stub*)&static_cast<SmartData::IAttribute&>(*object))->CallVirtualSlot0(token);
    }
    return &SmartData::g_nullAttribute;
}

// From src/Data/0x0060C2C0_SmartData_Attribute_GetMemberId.cpp
// FUNCTION: 0x0060C2C0
template <>
unsigned int SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberId(void* name)
{
    CCObject* object = g_clientExoApp->GetObjectById(Get());
    if (object != 0) {
        SmartData::SmartObject* members = object;
        return members->GetMemberId(name);
    }
    return 0;
}

// From src/Data/0x0060C2F0_SmartData_Attribute_GetMemberName.cpp
extern ECBase::ECString g_emptyString; // 0x00C2BE00

// FUNCTION: 0x0060C2F0
template <>
void* SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    CCObject* object = g_clientExoApp->GetObjectById(Get());
    if (object != 0) {
        SmartData::SmartObject* members = object;
        return members->GetMemberName(key);
    }
    return &g_emptyString;
}

// From src/Data/0x0060C320_SmartData_Attribute_GetMemberCount.cpp
// FUNCTION: 0x0060C320
template <>
int SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberCount()
{
    unsigned int id = this->value;
    CCObject* object = g_clientExoApp->GetObjectById(id);
    if (object != 0) {
        SmartData::SmartObject* members = object;
        return members->GetMemberCount();
    }
    return 0;
}

// From src/Data/0x0060C340_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0060C340
template <>
void* SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    unsigned int id = this->value;
    CCObject* object = g_clientExoApp->GetObjectById(id);
    if (object != 0) {
        return object->CreateMemberIterator();
    }
    return 0;
}

// From src/Data/0x0060FD50_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x0060FD50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::HighlightInfo*> >::GetMemberName(
        GetValueAddress(), key);
}

// From src/Data/0x0060FD70_SmartData_Attribute_CreateMemberIterator.cpp
inline void* operator new(size_t size, ECBase::ECDynArray<GUI::HighlightInfo*>* view) throw()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo*> > Iterator;
    Iterator* result = (Iterator*)::operator new(size);
    if (result) {
        result->view = view;
    }
    return result;
}

static __forceinline void* MakeIterator(void* view)
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo*> >* result
        = new ((ECBase::ECDynArray<GUI::HighlightInfo*>*)view)
            SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo*> >;
    if (result)
        result->index = 0;
    return result;
}

// FUNCTION: 0x0060FD70
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return MakeIterator((unsigned char*)this + 0xc);
}

// From src/Data/0x0061C210_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x0061C210
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUIISOEntry*> >::GetMemberName(
        GetValueAddress(), key);
}

// From src/Data/0x0061C230_SmartData_Attribute_CreateMemberIterator.cpp
inline void* operator new(size_t size, ECBase::ECDynArray<GUIISOEntry*>* owner) throw()
{
    void* storage = ::operator new(size);
    if (storage)
        ((SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry*> >*)storage)->view = owner;
    return storage;
}

// FUNCTION: 0x0061C230
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry*> >* iterator
        = new ((ECBase::ECDynArray<GUIISOEntry*>*)((char*)this + 0xc))
            PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUIISOEntry*> >;
    if (iterator) {
        iterator->index = 0;
    }
    return iterator;
}

// From src/Data/0x0061C440_SmartData_Attribute_Attribute.cpp
class GUIISOEntry;

// FUNCTION: 0x0061C440
template <>
SmartData::Attribute<ECBase::ECDynArray<GUIISOEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUIISOEntry*> const&
        value)
    : InternalStorage<ECBase::ECDynArray<GUIISOEntry*> >(value)
{
}

// From src/Data/0x0061CB60_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0061CB60
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECString>(other.value)
{
}

// From src/Data/0x00621ED0_SmartData_Attribute_operator.cpp
// FUNCTION: 0x00621ED0
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>&
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::operator+=(int amount)
{
    Set(Get() + amount);
    return *this;
}

// From src/Data/0x00624A70_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x00624A70
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >::GetMemberName(
        GetValueAddress(), key);
}

// From src/Data/0x00624A90_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00624A90
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >* p
        = (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >*)::operator new(12);
    if (p != 0) {
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >;
        p->view = (ECBase::ECDynArray<GUI::GUIScreenshotInfo*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x00624C20_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x00624C20
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>,
    SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<
        ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> >::GetMemberName(GetValueAddress(), key);
}

// From src/Data/0x00624C40_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00624C40
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>,
    SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = ::operator new(0xc);
    if (p != 0) {
        ((SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> >*)p)
            ->view = (ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>*)((char*)this + 0xc);
        SmartData::PointerArrayMemberIteratorImpl<
            ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> >* iterator = new (p)
            SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x00624FD0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x00624FD0
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<int>(other.value)
{
}

// From src/Data/0x00625000_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class GUIScreenshotInfo;
}

// FUNCTION: 0x00625000
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >(other.value)
{
}

// From src/Data/0x006288C0_SmartData_Attribute_GetMemberName.cpp
class Alert;

// FUNCTION: 0x006288C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Alert*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert*> >::GetMemberName(GetValueAddress(), key);
}

// From src/Data/0x00628920_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00628920
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Alert*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >* iterator
        = static_cast<SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >*>(operator new(
            sizeof(SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >)));
    if (iterator) {
        iterator->view = reinterpret_cast<ECBase::ECDynArray<Alert*>*>(&value);
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert*> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x0062B730_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x0062B730
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityInstance*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance*> >::GetMemberName(
        GetValueAddress(), key);
}

// From src/Data/0x0062B790_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0062B790
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityInstance*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance*> >* p
        = (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance*> >*)::operator new(0xc);
    if (p != 0) {
        p->view = (ECBase::ECDynArray<AbilityInstance*>*)((char*)this + 0xc);
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance*> >;
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x0062B8C0_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x0062B8C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo*> >::GetMemberName(
        GetValueAddress(), key);
}

// From src/Data/0x0062B8E0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0062B8E0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityGUIInfo*> > Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<AbilityGUIInfo*>*)((char*)this + 0x0c);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x0062BB40_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x0062BB40
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup,
                               SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return this->SmartData::IndexedMemberLookup<
        ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup,
            SmartData::InternalStorage, SmartData::ObserverNotification> > >::GetMemberName(GetValueAddress(), index);
}

// From src/Data/0x0062BB60_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0062BB60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup,
                               SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::ArrayMemberIteratorImpl<SmartData::AbilityArray> Iterator;
    Iterator* iterator = (Iterator*)operator new(sizeof(Iterator));
    if (iterator) {
        iterator->container = (SmartData::AbilityArray*)((char*)this + 0xc);
        new (iterator) Iterator;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x0062BBC0_SmartData_Attribute_FindMember.cpp
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>
    IntAttribute;
typedef ECBase::ECDynArray<IntAttribute> IntArray;

// FUNCTION: 0x0062BBC0
template <>
void* SmartData::Attribute<IntArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::FindMember(unsigned int token)
{
    IntArray* array = GetValueAddress();
    if (array->InlineSize() > token) {
        return &(*array)[token];
    }
    return &SmartData::g_nullAttribute;
}

// From src/Data/0x0062D060_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0062D060
template <>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification> >,
    SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*,
        SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >& value)
    : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup,
          SmartData::InternalStorage, SmartData::ObserverNotification> > >(value)
{
}

// From src/Data/0x0062D1A0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0062D1A0
template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstance*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const ECBase::ECDynArray<AbilityInstance*>&
        value)
    : InternalStorage<ECBase::ECDynArray<AbilityInstance*> >(value)
{
}

// From src/Data/0x0062D220_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0062D220
template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const ECBase::ECDynArray<AbilityGUIInfo*>&
        value)
    : InternalStorage<ECBase::ECDynArray<AbilityGUIInfo*> >(value)
{
}

// From src/Data/0x0062D310_SmartData_Attribute_Set.cpp
typedef SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>
    AbilityInstanceAttribute;

// out of line in the exe (the array's operator!=): declared, not instantiated here
template <> bool ECBase::ECDynArray<AbilityInstanceAttribute>::operator!=(const ECDynArray& other);

// FUNCTION: 0x0062D310
template <>
SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>*
SmartData::Attribute<ECBase::ECDynArray<AbilityInstanceAttribute>, SmartData::IndexedMemberLookup,
    SmartData::InternalStorage,
    SmartData::ObserverNotification>::Set(const ECBase::ECDynArray<AbilityInstanceAttribute>& newArray)
{
    if (this->value != newArray) {
        this->value = newArray;
        void (Attribute::*notify)(void*) = &Messages::Observable::NotifyObservers;
        (this->*notify)(this);
    }
    return this;
}

// From src/Data/0x0062F590_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class DragData
{
};
}

// FUNCTION: 0x0062F590
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value)
    : InternalStorage<GUI::DragData*>(value)
{
}

// From src/Data/0x0062F5E0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0062F5E0
template <>
void* SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    CCCreature* creature = this->value;
    if (creature != 0) {
        return static_cast<SmartData::SmartObject*>(creature)->CreateMemberIterator();
    }
    return 0;
}
