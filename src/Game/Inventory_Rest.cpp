#include "Inventory.h"
#include "ItemLocation.h"
#include "SmartData/Attribute.h"
#include "Backpack.h"
#include "ECBase/ECDynArray.h"
#include "Money.h"
#include "PlotItems.h"
#include "CCItem.h"
#include "ListItemIteratorImpl.h"
#include "Gff4/BlockRef.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/PointerMemberLookup.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CResRef.h"
#include "CRules.h"
#include "ItemMove.h"
#include <vector>
#include "Gff4/Template.h"
#include "Gff4/FieldIds.h"

typedef SmartData::Attribute<int> RecipeAttr;
typedef ECBase::ECDynArray<RecipeAttr> RecipeArray;

extern CRules *g_rules;

// out of line in the exe
template <> __declspec(noalias) RecipeAttr::Attribute(const int &value) throw();
template <> __declspec(nothrow) bool RecipeArray::Contains(const RecipeAttr &value);
template <>
inline __declspec(noinline) RecipeArray *SmartData::Attribute<RecipeArray,
                                                              SmartData::IndexedMemberLookup>::GetValueAddress()
{
    return &GetRef();
}

template <>
inline __declspec(noinline) Backpack **SmartData::Attribute<Backpack *,
                                                            SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &GetRef();
}

template <>
inline __declspec(noinline) PlotItems **SmartData::Attribute<PlotItems *,
                                                             SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &GetRef();
}

template <>
inline __declspec(noinline) Money **SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::GetValueAddress()
{
    return &GetRef();
}

template <> std::vector<void *>::vector(size_type);
template <> __declspec(nothrow) void std::vector<void *>::_Tidy();

static __forceinline bool IsPartyInventory(unsigned int owner)
{
    CCParty *party = g_clientExoApp->GetParty();
    return owner == party->CGameObject_data.Get();
}

// FUNCTION: 0x0080CFB0
void __cdecl Inventory::DeclarePlotItemsField(void *a, void *b)
{
    ItemLocation::AddItemListToSchema((Gff4::Template *)a, (Gff4::RootedFile *)b, Gff4::FieldId::SavegamePlotItems);
}
