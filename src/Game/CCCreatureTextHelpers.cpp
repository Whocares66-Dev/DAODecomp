// Functions between CCCreature::GetKillerDeathAnimation (0x006BF8A0) and
// CCCreature::RegisterHandler_EquipItemMessage (0x006BFB80): the same original
// unit as src/Game/CCCreature.cpp, kept apart because that file's headers
// declare std::wstring's destructor out of line (NameRegistry.h), which
// AssignInt's inline string teardown contradicts.
#include "PCH/GamePCH.h"
#include <sstream>
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "GUI/DragData.h"
#include "GUI/GUICommunityFeatures.h"
#include "CCCreature.h"
#include "Ability.h"
#include "Backpack.h"
#include "CCCreatureStats.h"
#include "ChanterBoard.h"
#include "Equipment.h"
#include "FilteredGroupedItemView.h"
#include "Inventory.h"
#include "ItemRepository.h"
#include "JournalEntry.h"
#include "MapLocation.h"
#include "MapObject.h"
#include "Money.h"
#include "PartyTactics.h"
#include "PlotItems.h"
#include "PortraitProperties.h"

// Defined in src/Data/SmartDataConversions.cpp.
template <> ECBase::ECString SmartData::Attribute<short, SmartData::NoMemberLookup>::GetText();

// From src/Core/0x006BF9F0_ECBase_ECString_AssignInt.cpp (moved from
// src/Core/ECString.cpp: GetText below needs its body in the same unit)
// FUNCTION: 0x006BF9F0
void __cdecl ECBase::ECString::AssignInt(int value, ECString *out)
{
    std::wstringstream stream;
    stream << (unsigned __int64)(__int64)value;
    out->Assign(stream.str().c_str());
}

// The value getter is the shared out-of-line 0x0053CC40; its body in this unit
// shapes GetText's register use.
template <>
inline __declspec(noinline) GUI::DragData *SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::Get()
    const throw()
{
    return this->value;
}

// From src/Data/0x006BFB00_SmartData_Attribute_GetText.cpp
// FUNCTION: 0x006BFB00
template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<GUI::DragData *,
                                                                  SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}

void EmitAttributeDragDataGetText(SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup> *a)
{
    a->SmartData::Attribute<GUI::DragData *, SmartData::PointerMemberLookup>::GetText();
}

template <>
inline __declspec(noinline) CCCreature *SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::Get() const
    throw()
{
    return this->value;
}

template <>
inline __declspec(noinline) ECBase::ECString SmartData::Attribute<CCCreature *,
                                                                  SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt((int)Get(), &result);
    return result;
}

void EmitAttributeCreatureGetText(SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> *a)
{
    a->SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup>::GetText();
}

#define DEFINE_PTR_ATTR_GETTEXT(Type, Lookup, HelperName)                                                              \
    template <> inline __declspec(noinline) Type *SmartData::Attribute<Type *, SmartData::Lookup>::Get() const throw() \
    {                                                                                                                  \
        return this->value;                                                                                            \
    }                                                                                                                  \
    template <>                                                                                                        \
    inline __declspec(noinline) ECBase::ECString SmartData::Attribute<Type *, SmartData::Lookup>::GetText()            \
    {                                                                                                                  \
        ECBase::ECString result;                                                                                       \
        ECBase::ECString::AssignInt((int)Get(), &result);                                                              \
        return result;                                                                                                 \
    }                                                                                                                  \
    void HelperName(SmartData::Attribute<Type *, SmartData::Lookup> *a)                                                \
    {                                                                                                                  \
        a->SmartData::Attribute<Type *, SmartData::Lookup>::GetText();                                                 \
    }

DEFINE_PTR_ATTR_GETTEXT(MapLocation, PointerMemberLookup, EmitAttributeMapLocationGetText)
DEFINE_PTR_ATTR_GETTEXT(GUI::GUICommunityFeatures::GUIAchievementInfo, PointerMemberLookup,
                        EmitAttributeGUIAchievementInfoGetText)
DEFINE_PTR_ATTR_GETTEXT(CCCreatureStats, PointerMemberLookup, EmitAttributeCCCreatureStatsGetText)
DEFINE_PTR_ATTR_GETTEXT(PartyTactics, PointerMemberLookup, EmitAttributePartyTacticsGetText)
DEFINE_PTR_ATTR_GETTEXT(PortraitProperties, PointerMemberLookup, EmitAttributePortraitPropertiesGetText)
DEFINE_PTR_ATTR_GETTEXT(Equipment, IndexedPointerMemberLookup, EmitAttributeEquipmentGetText)
DEFINE_PTR_ATTR_GETTEXT(Inventory, IndexedPointerMemberLookup, EmitAttributeInventoryGetText)
DEFINE_PTR_ATTR_GETTEXT(ChanterBoard, PointerMemberLookup, EmitAttributeChanterBoardGetText)
DEFINE_PTR_ATTR_GETTEXT(JournalEntry, PointerMemberLookup, EmitAttributeJournalEntryGetText)
DEFINE_PTR_ATTR_GETTEXT(Backpack, IndexedPointerMemberLookup, EmitAttributeBackpackGetText)
DEFINE_PTR_ATTR_GETTEXT(Money, PointerMemberLookup, EmitAttributeMoneyGetText)
DEFINE_PTR_ATTR_GETTEXT(PlotItems, IndexedPointerMemberLookup, EmitAttributePlotItemsGetText)
DEFINE_PTR_ATTR_GETTEXT(MapObject, PointerMemberLookup, EmitAttributeMapObjectGetText)
DEFINE_PTR_ATTR_GETTEXT(Ability, PointerMemberLookup, EmitAttributeAbilityGetText)
DEFINE_PTR_ATTR_GETTEXT(FilteredGroupedItemView, IndexedPointerMemberLookup,
                        EmitAttributeFilteredGroupedItemViewGetText)
DEFINE_PTR_ATTR_GETTEXT(ItemRepository, IndexedPointerMemberLookup, EmitAttributeItemRepositoryGetText)
DEFINE_PTR_ATTR_GETTEXT(CCCreature, NoMemberLookup, EmitAttributeCreatureNoMemberGetText)

#undef DEFINE_PTR_ATTR_GETTEXT
