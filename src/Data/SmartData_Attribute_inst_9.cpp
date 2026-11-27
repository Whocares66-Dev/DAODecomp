#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "GUI/TournamentScoreboardEntry.h"
#include <new>
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h" // verified class header (tools/adopt.py)
#include <vector>
#include "Messages/Observable.h" // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h" // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include "SmartData/ObserverNotification.h"
#include "Stub.h"
#include <string>
#include "Money.h"

// From src/Data/0x0072ACD0_SmartData_Attribute_Attribute.cpp
class CCCreature;

// FUNCTION: 0x0072ACD0
template <>
SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<CCCreature*> >(other.value)
{
}

// From src/Data/0x0072BA50_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0072BA50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*> > Impl;
    Impl* it = (Impl*)::operator new(12);
    if (it != 0) {
        it->view = (ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>*)((char*)this + 0xc);
        new (it) Impl;
        it->index = 0;
        return it;
    }
    return 0;
}

// From src/Data/0x0072BFF0_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class TournamentScoreboardEntry;
}

// FUNCTION: 0x0072BFF0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*> >(other.value)
{
}

// From src/Data/0x0072C6A0_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0072C6A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*> > Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        p->Impl::PointerArrayMemberIteratorImpl();
        p->view = (ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x0072C810_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class ChampionshipScoreboardEntry;
}

// FUNCTION: 0x0072C810
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*> const& value)
    : InternalStorage<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*> >(value)
{
}

// From src/Data/0x0072CBB0_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class ChampionshipScoreboardEntry;
}

// FUNCTION: 0x0072CBB0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*> >(other.value)
{
}

// From src/Data/0x0072D210_SmartData_Attribute_Attribute.cpp
template <> void std::vector<void*>::_Tidy() throw();

inline SmartData::IAttribute::~IAttribute() { }

namespace GUI
{
class GeneralScoreboardEntry;
}
namespace ECBase
{
template <class T> class ECDynArray;
}

// FUNCTION: 0x0072D210
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x0072D330_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x0072D330
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef ECBase::ECDynArray<GUI::GeneralScoreboardEntry*> Array;
    typedef PointerArrayMemberIteratorImpl<Array> Iter;
    Iter* it = (Iter*)::operator new(0xc);
    if (it != 0) {
        it->view = (Array*)((char*)this + 0xc);
        _ReadWriteBarrier();
        it->PointerArrayMemberIteratorImpl<Array>::PointerArrayMemberIteratorImpl();
        it->index = 0;
        return it;
    }
    return 0;
}

// From src/Data/0x0072D3C0_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class GeneralScoreboardEntry;
}

// FUNCTION: 0x0072D3C0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUI::GeneralScoreboardEntry*> const& value)
    : InternalStorage<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*> >(value)
{
}

// From src/Data/0x0072D6B0_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class GeneralScoreboardEntry;
}

// FUNCTION: 0x0072D6B0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*> >(other.value)
{
}

// From src/Data/0x00735820_SmartData_Attribute_Attribute.cpp
// IAttribute does not use hash_map; its transitive STL include conflicts with

// FUNCTION: 0x00735820
template <>
SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(unsigned char const& value)
    : InternalStorage<unsigned char>(value)
{
}

// From src/Data/0x00735AD0_SmartData_Attribute_GetMemberName.cpp
extern int g_emptyString;

// FUNCTION: 0x00735AD0
template <>
void* SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
    SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    Get();
    return &g_emptyString;
}

// From src/Data/0x00738D40_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00738D40
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSliderGroup*> > Impl;
    Impl* p = (Impl*)operator new(sizeof(Impl));
    if (p != 0) {
        p->view = (ECBase::ECDynArray<GUI::AppearanceSliderGroup*>*)((char*)this + 0xc);
        new (p) Impl;
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x00738FC0_SmartData_Attribute_CreateMemberIterator.cpp
// Candidate for 0x00738FC0
// SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator.
// Check: python tools/daocheck.py <this file>

// FUNCTION: 0x00738FC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSlider<float>*> > Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<GUI::AppearanceSlider<float>*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}

// From src/Data/0x007395C0_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class AppearanceSliderGroup;
}

// FUNCTION: 0x007395C0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUI::AppearanceSliderGroup*> const& value)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSliderGroup*> >(value)
{
}

// From src/Data/0x007398D0_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class AppearanceSliderGroup;
}

// FUNCTION: 0x007398D0
template <>
SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup,
    SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other)
    : InternalStorage<ECBase::ECDynArray<GUI::AppearanceSliderGroup*> >(other.value)
{
}

// From src/Data/0x0073B200_SmartData_Attribute_SetFromText.cpp
namespace SmartData
{

void ConvertBoolFromString(void* string, unsigned char* out);

}

// FUNCTION: 0x0073B200
template <>
void SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetFromText(void* text)
{
    int v;
    *(unsigned char*)&v = ((Stub*)this)->GetByte_0xC();
    SmartData::ConvertBoolFromString(text, (unsigned char*)&v);
    this->Set(v);
}

// From src/Data/0x0073B240_SmartData_Attribute_GetTextInto.cpp
namespace SmartData
{

void __cdecl ConvertBoolToString(const unsigned char* value, void* outString);

}

// FUNCTION: 0x0073B240
template <>
void* SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::GetTextInto(void* out)
{
    unsigned char b = ((Stub*)this)->GetByte_0xC();
    SmartData::ConvertBoolToString(&b, out);
    return out;
}

// From src/Data/0x0073B340_SmartData_Attribute_GetTextInto.cpp
namespace String
{
void __cdecl FromFloat(float* value, void* textOut);
}

// FUNCTION: 0x0073B340
template <>
void* SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage,
    SmartData::ObserverNotification>::GetTextInto(void* out)
{
    float v = Get();
    String::FromFloat(&v, out);
    return out;
}

// From src/Data/0x0073F7F0_SmartData_Attribute_Attribute.cpp
class Backpack;

// FUNCTION: 0x0073F7F0
template <>
SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(Backpack* const& value)
    : InternalStorage<Backpack*>(value)
{
}

// From src/Data/0x0073F820_SmartData_Attribute_SetFromText.cpp
class AbilityInstance;

// FUNCTION: 0x0073F820
template <>
void SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::SetFromText(void* text)
{
    Set(Get());
}

// From src/Data/0x0073F920_SmartData_Attribute_Attribute.cpp
namespace GUI
{
class DragData
{
};
}

// FUNCTION: 0x0073F920
template <>
SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(GUI::DragData* const& value)
    : InternalStorage<GUI::DragData*>(value)
{
}

// From src/Data/0x0073F9E0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0073F9E0
template <>
SmartData::Attribute<Money*, SmartData::PointerMemberLookup, SmartData::InternalStorage,
    SmartData::ObserverNotification>::Attribute(Money* const& value)
    : InternalStorage<Money*>(value)
{
}
