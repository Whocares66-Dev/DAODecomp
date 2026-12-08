#pragma once
// FilteredGroupedItemView: the inventory/store item list GUIStore (0x00729570)
// and GUIInventory (0x007310F0) hold. A SmartData::SmartObject (RTTI base, +0);
// vftable 0x00B24A90, 5 slots (GetClassInfo 0x007FB1A0, Clone 0x007FBB20,
// RegisterClass 0x007FB1B0, slot 3 Stub::NoOp, scalar deleting destructor
// 0x007FBB90); sizeof 0x88 (every `new` of it, 0x007296EF, 0x007297B4,
// 0x00731346, 0x007313B8, pushes 0x88 before the constructor 0x007FAEB0).
// Replaces the stand-in that include/SmartData/PointerArrayMemberIteratorImpl.h
// carried.
#include "NoWinClassMacros.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "Map.h"
#include <stddef.h>
#include "AbilityInstance.h"
#ifdef GetClassInfo
#undef GetClassInfo
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif

class AbilityInstance;
class ItemFilter;
class ItemLocation;

class FilteredGroupedItemView : public SmartData::SmartObject
{
  public:
    typedef SmartData::Attribute<
        ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> >,
        SmartData::NamedMemberLookup>
        MemberTable;

    // One row of the list: a SmartObject of its own, sizeof 0x88 (the entries
    // vector strides 0x88: GetEntry 0x007F85C0 `imul esi, 0x88`, GetEntryCount
    // divides by it, vector::erase 0x007F9910 `add esi, 0x88`); vftable
    // 0x00B249D8 with slot 4 = its own scalar deleting destructor 0x007F8620,
    // slots 0-2 SmartObject's. The destructor 0x007F8540 stores none of Entry's
    // vftables (only the constructors do), so it is the implicit one: no
    // user-declared destructor.
    struct Entry : public SmartData::SmartObject
    {
        Entry();                                 // 0x007F84A0: item 0xFFFFFFFF, groupSize 0, ability 0
        Entry(unsigned int item, int groupSize); // 0x007F8800, ret 8
        Entry(const Entry &other);               // 0x007F8640, ret 4
        Entry &operator=(const Entry &other);    // 0x007F89E0, ret 4, returns this
        // (implicit) virtual ~Entry();  // override slot 4, scalar deleting
        // destructor 0x007F8620; ~Entry 0x007F8540

        // Names from the library's constructor signature (item, groupSize); +0x58
        // is looked up by item id (GetItemById, EntryNameLess).
        SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            item; // +0x58
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            groupSize; // +0x68
        SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
            abilityInstance; // +0x78
    };

    // The two sort predicates over Entry (empty function objects, `this` in ecx,
    // two Entry pointers pushed, ret 8).
    class EntryOrder
    {
      public:
        bool operator()(Entry &a,
                        Entry &b) const; // 0x007F8410: by inventory subgroup, then cost
    };
    class EntryNameLess
    {
      public:
        bool operator()(const Entry &a,
                        const Entry &b); // 0x007F8DD0: the items' display names;
                                         // true when either item is missing
    };

    FilteredGroupedItemView(ItemLocation *itemSource);                     // 0x007FAEB0
    FilteredGroupedItemView(const FilteredGroupedItemView &other); // 0x007FB400, ret 4

    virtual Messages::ClassInfo *GetClassInfo(); // slot 0, 0x007FB1A0
    virtual SmartData::SmartObject *Clone();     // slot 1, 0x007FBB20
    virtual void RegisterClass();                // slot 2, 0x007FB1B0
    virtual ~FilteredGroupedItemView();          // slot 4, 0x007FBB90 (scalar deleting),
                                                 // body 0x007FB4B0

    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE() // StaticClassInfo 0x007FB140

    int GetEntryCount();                         // 0x007F89C0
    MemberTable *GetEntry(unsigned int index);   // 0x007F85C0: uses the default
                                                 // entry for an out-of-range index
    void Refresh(ItemLocation *location);        // 0x007FB570: null uses itemSource
    void SetFilter(ItemFilter *filter);          // 0x007FBBB0
    void SetFilterByKey(unsigned int key);       // 0x007FBBD0
    void SetCreatureId(unsigned int creatureId); // 0x007FBBF0

    ItemLocation *itemSource;                // +0x58
    ItemFilter *activeFilter;                // +0x5C
    ECBase::ECDynArray<Entry> entries;       // +0x60
    unsigned int creatureId;                 // +0x70
    Map<unsigned int, ItemFilter *> filters; // +0x74
};
typedef char FilteredGroupedItemView_off_entries[offsetof(FilteredGroupedItemView, entries) == 0x60 ? 1 : -1];
typedef char FilteredGroupedItemView_size[sizeof(FilteredGroupedItemView) == 0x88 ? 1 : -1];
typedef char FilteredGroupedItemView_Entry_size[sizeof(FilteredGroupedItemView::Entry) == 0x88 ? 1 : -1];

namespace SmartData
{
template <> struct IndexedPointerObjectTraits<FilteredGroupedItemView>
{
    static int Count(FilteredGroupedItemView *obj)
    {
        return obj->GetEntryCount();
    }
    static SmartData::IAttribute *GetAt(FilteredGroupedItemView *obj, unsigned int index)
    {
        return obj->GetEntry(index);
    }
};
} // namespace SmartData

// The text of the item-list attribute is the pointer as a number (folds with 0x006BFB00).
template <>
inline ECBase::ECString SmartData::Attribute<FilteredGroupedItemView *, SmartData::IndexedPointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}
