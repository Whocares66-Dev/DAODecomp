#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h" // verified class header (tools/adopt.py)
#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "TlkString.h"
#include <LocString.h>
#include "Stub.h"
#include <windows.h>
#include "SmartData/ArrayMemberIteratorImpl.h"

// From src/Data/0x006CD910_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006CD910
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<SaveFileInfo*> > Impl;
    Impl* p = (Impl*)::operator new(sizeof(Impl));
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<SaveFileInfo*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x006CDB60_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006CDB60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = ::operator new(0xc);
    if (p != 0) {
        SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo*> >* iterator
            = (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo*> >*)p;
        iterator->view = (ECBase::ECDynArray<HeroInfo*>*)((char*)this + 0xc);
        new (iterator) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<HeroInfo*> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}

// From src/Data/0x006CE8E0_SmartData_Attribute_Attribute.cpp
class HeroInfo;

// FUNCTION: 0x006CE8E0
template <>
SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<HeroInfo*> const& value)
    : InternalStorage<ECBase::ECDynArray<HeroInfo*> >(value)
{
}

// From src/Data/0x006CF390_SmartData_Attribute_Attribute.cpp
class SaveFileInfo;

// FUNCTION: 0x006CF390
template <>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<SaveFileInfo*> const&
        value)
    : InternalStorage<ECBase::ECDynArray<SaveFileInfo*> >(value)
{
}

// From src/Data/0x006D0430_SmartData_Attribute_Attribute.cpp
class HeroInfo;

// FUNCTION: 0x006D0430
template <>
SmartData::Attribute<ECBase::ECDynArray<HeroInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<HeroInfo*> >(other.value)
{
}

// From src/Data/0x006D04B0_SmartData_Attribute_Attribute.cpp
class SaveFileInfo;

// FUNCTION: 0x006D04B0
template <>
SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<SaveFileInfo*> >(other.value)
{
}

// From src/Data/0x006EAFE0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006EAFE0
template <>
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(unsigned short const& value)
    : InternalStorage<unsigned short>(value)
{
}

// From src/Data/0x006EB030_SmartData_Attribute_Attribute.cpp
inline SmartData::IAttribute::~IAttribute() { }
// IAttribute uses no hash_map declarations; its legacy dependency conflicts

// FUNCTION: 0x006EB030
template <>
SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x006EB090_SmartData_Attribute_GetNumber.cpp
// FUNCTION: 0x006EB090
template <>
double SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetNumber()
{
    return (double)Get();
}

// From src/Data/0x006EB0B0_SmartData_Attribute_SetFromAttribute.cpp
// FUNCTION: 0x006EB0B0
template <>
bool SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetFromAttribute(void* other)
{
    Attribute* source = (Attribute*)other;
    int* a = source->GetTypeTag();
    int* b = this->GetTypeTag();
    if (b == a) {
        Set(source->Get());
        return true;
    }
    return false;
}

// From src/Data/0x006EB100_SmartData_Attribute_Attribute.cpp
class JournalEntry;

// FUNCTION: 0x006EB100
template <>
SmartData::Attribute<JournalEntry*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(JournalEntry* const& value)
    : InternalStorage<JournalEntry*>(value)
{
}

// From src/Data/0x006EB1A0_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class DragData
{
};
}

// FUNCTION: 0x006EB1A0
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value)
    : InternalStorage<GUI::DragData*>(value)
{
}

// From src/Data/0x006EECA0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006EECA0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<JournalEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<JournalEntry*> > Impl;
    Impl* p = (Impl*)::operator new(0xc);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<JournalEntry*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x006EEE30_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006EEE30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PlotGroup*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotGroup*> > Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PlotGroup*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x006EEFC0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006EEFC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CodexGroup*> > Impl;
    Impl* p = (Impl*)::operator new(sizeof(Impl));
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<CodexGroup*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x006EF1C0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006EF1C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ConversationRecord*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ConversationRecord*> > Impl;
    Impl* p = (Impl*)::operator new(0xc);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ConversationRecord*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x006EF810_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006EF810
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ChanterEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ChanterEntry*> > Impl;
    Impl* p = (Impl*)::operator new(0xc);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ChanterEntry*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x006EF9A0_SmartData_Attribute_CreateMemberIterator.cpp
namespace ECBase
{
class CodexEntry;
}

void* __cdecl operator new(unsigned int size);

// FUNCTION: 0x006EF9A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::CodexEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::CodexEntry*> > Iterator;
    Iterator* result = (Iterator*)::operator new(sizeof(Iterator));
    if (result) {
        result->view = (ECBase::ECDynArray<ECBase::CodexEntry*>*)((char*)this + 0xc);
        Iterator* constructed = new (result) Iterator;
        constructed->index = 0;
        return constructed;
    }
    return 0;
}

// From src/Data/0x006EFB30_SmartData_Attribute_CreateMemberIterator.cpp
namespace ECBase
{
class ConversationLine;
}

// FUNCTION: 0x006EFB30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::ConversationLine*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::ConversationLine*> > Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<ECBase::ConversationLine*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x006EFCC0_SmartData_Attribute_CreateMemberIterator.cpp
inline void* operator new(size_t size, ECBase::ECDynArray<CCObject*>* view)
{
    void* storage = ::operator new(size);
    if (storage)
        static_cast<SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject*> >*>(storage)->view = view;
    return storage;
}

// FUNCTION: 0x006EFCC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCObject*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject*> >* p
        = new ((ECBase::ECDynArray<CCObject*>*)((char*)this + 0xc))
            SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject*> >;
    if (p)
        p->index = 0;
    return p;
}

// From src/Data/0x006EFE50_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006EFE50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PlotTip*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PlotTip*> > Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<PlotTip*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x006F0C40_SmartData_Attribute_operator.cpp
// FUNCTION: 0x006F0C40
bool operator==(const SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                    SmartData::ObserverNotification>& a,
    void* b)
{
    return ((LocString*)((Stub*)(void*)&a)->GetAddress_0xC())
        ->operator==(*(const LocString*)((Stub*)b)->GetAddress_0xC());
}

// From src/Data/0x006F0D50_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x006F0D50
template <>
void* SmartData::Attribute<SmartData::TlkArray, SmartData::IndexedMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = ::operator new(12);
    if (p != 0) {
        ((ArrayMemberIteratorImpl<TlkArray>*)p)->container = (TlkArray*)((char*)this + 0x0c);
        ArrayMemberIteratorImpl<TlkArray>* iterator = new (p) ArrayMemberIteratorImpl<TlkArray>;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}
