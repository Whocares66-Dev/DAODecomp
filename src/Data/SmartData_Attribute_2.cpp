#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
#include "SmartData/Attribute.h"
#include <intrin.h>
#include "SmartData/MapMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
#include "Stub.h"

typedef ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> > AttributeMembers;
class PRCDownloadingContent;
class PRCOffer;
class CodexGroup;
class PlotGroup;
class CCObject;
class ConversationRecord;
class ArmyInfo;
class MapObject;
class PartyTacticEntry;

inline SmartData::IAttribute::~IAttribute() {}
// IAttribute does not use hash_map. Its legacy dependency conflicts with

namespace GUI {
namespace GUICommunityFeatures {
class GUIAchievementInfo {};
}
}

void __cdecl _invalid_parameter_noinfo();



namespace SmartData {
extern int g_nullAttribute;

}

namespace GUI { class Recipe; }

class FilteredGroupedItemView {
public:
    int GetEntryCount();
};

extern int g_emptyString;

class AbilityInstance;

namespace SmartData {

class MemberNameSource {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void* GetMemberName(unsigned int index);
};

class AbilityInstanceStub {
public:
    char pad0[0x1c];
    MemberNameSource source;
};

}

// IAttribute does not use hash_map; avoid its conflicting STL vector declaration.

namespace GUI { namespace GUIPaperdoll { class CharData; } }

namespace GUI { namespace GUIPaperdoll { class CharData; } }

// From src/Data/0x004039F0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x004039F0
template<>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x00407290_SmartData_Attribute_CreateMemberIterator.cpp
// FUNCTION: 0x00407290
void* SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > Map;
    typedef MapMemberIteratorImpl<Map> Iter;
    Iter* it = (Iter*)::operator new(0x14);
    if (it != 0)
    {
        it->MapMemberIteratorImpl<Map>::MapMemberIteratorImpl();
        _ReadWriteBarrier();
        it->map = (Map*)((char*)this + 0xc);
        it->it.owner = 0;
        it->it.node = 0;
        it->valid = false;
        _ReadWriteBarrier();
        char* m = *(char* volatile*)&it->map;
        if (*(int*)(m + 0xc) == 0)
        {
            it->valid = false;
            return it;
        }
        MapMemberNode* first = **(MapMemberNode***)(m + 8);
        it->it.owner = (MapMemberTable*)(m + 4);
        it->it.node = first;
        it->valid = true;
        return it;
    }
    return 0;
}

// From src/Data/0x00413590_SmartData_Attribute_SetFromText.cpp
// FUNCTION: 0x00413590
void SmartData::Attribute<AttributeMembers, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    AttributeMembers members(*GetValueAddress());
    MembersFromString(text, &members);
    Set(&members);
}

// From src/Data/0x004A9770_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x004A9770
template<>
SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x004AF620_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x004AF620
template<>
SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<PRCDownloadingContent*>>(other.value) {}

// From src/Data/0x004AF6A0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x004AF6A0
template<>
SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<PRCOffer*>>(other.value) {}

// From src/Data/0x005C5C20_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x005C5C20
SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >& value)
    : InternalStorage<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > >(value)
{
}

// From src/Data/0x005D62F0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x005D62F0
template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(GUI::GUICommunityFeatures::GUIAchievementInfo* const& value) : InternalStorage<GUI::GUICommunityFeatures::GUIAchievementInfo*>(value) {}

// From src/Data/0x005D8530_SmartData_Attribute_FindMember.cpp
// FUNCTION: 0x005D8530
template <>
void* SmartData::Attribute<ECBase::ECDynArray<void*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::FindMember(unsigned int index)
{
    ECBase::ECDynArray<void*>* arr = (ECBase::ECDynArray<void*>*)((Stub*)this)->GetAddress_0xC();
    if (index < arr->size())
    {
        void*& element = (*arr)[index];
        if (element != 0)
        {
            return (void*)((char*)element + 0x1c);
        }
        return (void*)0;
    }
    return (void*)&SmartData::g_nullAttribute;
}

// From src/Data/0x006F1990_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006F1990
template<>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<CodexGroup*> const& value) : InternalStorage<ECBase::ECDynArray<CodexGroup*>>(value) {}

// From src/Data/0x006F6C20_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006F6C20
template<>
SmartData::Attribute<ECBase::ECDynArray<PlotGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<PlotGroup*>>(other.value) {}

// From src/Data/0x006F6CA0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006F6CA0
template<>
SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<CodexGroup*>>(other.value) {}

// From src/Data/0x006F6D20_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006F6D20
template<>
SmartData::Attribute<ECBase::ECDynArray<CCObject*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<CCObject*>>(other.value) {}

// From src/Data/0x006F6E20_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006F6E20
template<>
SmartData::Attribute<ECBase::ECDynArray<ConversationRecord*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<ConversationRecord*>>(other.value) {}

// From src/Data/0x006FD500_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006FD500
template<>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<ArmyInfo*> const& value) : InternalStorage<ECBase::ECDynArray<ArmyInfo*>>(value) {}

// From src/Data/0x006FD8E0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x006FD8E0
template<>
SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<ArmyInfo*>>(other.value) {}

// From src/Data/0x007218C0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x007218C0
template<>
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >>(other.value) {}

// From src/Data/0x007275C0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x007275C0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<GUI::Recipe*>>(other.value) {}

// From src/Data/0x00729440_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x00729440
template<>
SmartData::Attribute<unsigned int, SmartData::ExplicitObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}

// From src/Data/0x007294A0_SmartData_Attribute_HasMember.cpp
// FUNCTION: 0x007294A0
template <>
int SmartData::Attribute<FilteredGroupedItemView*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int key)
{
    FilteredGroupedItemView* p = Get();
    if (p != 0) {
        return key < (unsigned int)p->GetEntryCount();
    }
    return 0;
}

// From src/Data/0x0072ABB0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x0072ABB0
template <>
SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<MapObject*>(other.value) {}

// From src/Data/0x0075A0A0_SmartData_Attribute_GetMemberName.cpp
// FUNCTION: 0x0075A0A0
template <>
void* SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    SmartData::AbilityInstanceStub* p = (SmartData::AbilityInstanceStub *)(Get());
    if (p != 0) {
        return p->source.GetMemberName(index);
    }
    return &g_emptyString;
}

// From src/Data/0x007B0A00_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x007B0A00
template<>
SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<PartyTacticEntry*>>(other.value) {}

// From src/Data/0x007B7860_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x007B7860
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*> const& value) : InternalStorage<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>>(value) {}

// From src/Data/0x007BCFB0_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x007BCFB0
template<>
SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& other) : InternalStorage<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>>(other.value) {}
