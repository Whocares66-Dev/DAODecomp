#pragma once
// FilteredGroupedItemView: the inventory/store item list GUIStore (0x00729570) and GUIInventory (0x007310F0) hold. A
// SmartData::SmartObject (RTTI base, +0); vftable 0x00B24A90, 5 slots (GetClassInfo 0x007FB1A0, Clone 0x007FBB20,
// RegisterClass 0x007FB1B0, slot 3 Stub::NoOp, scalar deleting destructor 0x007FBB90); sizeof 0x88 (every `new` of it,
// 0x007296EF, 0x007297B4, 0x00731346, 0x007313B8, pushes 0x88 before the constructor 0x007FAEB0).
// Replaces the stand-in that include/SmartData/PointerArrayMemberIteratorImpl.h carried.
#include "NoWinClassMacros.h"
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObjectIDMemberLookup.h"
#include "SmartData/PointerMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include <vector>
#include <stddef.h>
#ifdef GetClassInfo
#undef GetClassInfo
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif

class AbilityInstance;

class FilteredGroupedItemView : public SmartData::SmartObject {
public:
    // One row of the list: a SmartObject of its own, sizeof 0x88 (the entries vector strides 0x88: GetEntry 0x007F85C0
    // `imul esi, 0x88`, GetEntryCount divides by it, vector::erase 0x007F9910 `add esi, 0x88`); vftable 0x00B249D8 with
    // slot 4 = its own scalar deleting destructor 0x007F8620, slots 0-2 SmartObject's. The destructor 0x007F8540 stores
    // none of Entry's vftables (only the constructors do), so it is the implicit one: no user-declared destructor.
    class Entry : public SmartData::SmartObject {
    public:
        Entry();                                      // 0x007F84A0: item 0xFFFFFFFF, groupSize 0, ability 0
        Entry(unsigned int item, int groupSize);      // 0x007F8800, ret 8
        Entry(const Entry& other);                    // 0x007F8640, ret 4
        Entry& operator=(const Entry& other);         // 0x007F89E0, ret 4, returns this
        // (implicit) virtual ~Entry();  // override slot 4, scalar deleting destructor 0x007F8620; ~Entry 0x007F8540

        // Names from the library's constructor signature (item, groupSize); +0x58 is looked up by item id (GetItemById, EntryNameLess).
        SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> item;  // +0x58
        SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> groupSize;  // +0x68
        SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> unk78;  // +0x78
    };

    // The two sort predicates over Entry (empty function objects, `this` in ecx, two Entry pointers pushed, ret 8).
    class EntryOrder {
    public:
        bool operator()(const Entry& a, const Entry& b);  // 0x007F8410: by the items' +0x5BC, then +0x5A8
    };
    class EntryNameLess {
    public:
        bool operator()(const Entry& a, const Entry& b);  // 0x007F8DD0: the items' display names; true when either item is missing
    };

    FilteredGroupedItemView(void* itemSource);                    // 0x007FAEB0, ret 4: eight tab filters (ItemFilterAll ... ItemFilterCrafting)
    FilteredGroupedItemView(const FilteredGroupedItemView& other);  // 0x007FB400, ret 4

    virtual Messages::ClassInfo* GetClassInfo();   // slot 0, 0x007FB1A0
    virtual SmartData::SmartObject* Clone();       // slot 1, 0x007FBB20
    virtual int RegisterClass();                   // slot 2, 0x007FB1B0
    virtual ~FilteredGroupedItemView();            // slot 4, 0x007FBB90 (scalar deleting), body 0x007FB4B0

    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE()           // StaticClassInfo 0x007FB140

    int GetEntryCount();                           // 0x007F89C0
    void* GetEntry(unsigned int index);            // 0x007F85C0, ret 4: &entries[index] + 0x1C, null when out of range
    void Refresh(void* location);                  // 0x007FB570, ret 4: null means this+0x58
    void SetFilter(int filter);                    // 0x007FBBB0
    void SetFilterByKey(int key);                  // 0x007FBBD0
    void SetCreatureId(unsigned int creatureId);   // 0x007FBBF0 (tail-jumps to Refresh with this+0x58)

    unsigned int unk58;                            // +0x58: the source (constructor argument), also what Refresh's null location means
    unsigned int unk5C;                            // +0x5C: zeroed by the constructor
    std::vector<Entry> entries;                    // +0x60: first +0x64, last +0x68 (GetEntryCount/GetEntry)
    unsigned int unk70;                            // +0x70: 0xFFFFFFFF in the constructor
    char pad74[0x14];                              // +0x74..+0x88: the filter map the constructor fills (8 filters, key -> filter object); layout not settled here
};
typedef char FilteredGroupedItemView_off_entries[offsetof(FilteredGroupedItemView, entries) == 0x60 ? 1 : -1];
typedef char FilteredGroupedItemView_size[sizeof(FilteredGroupedItemView) == 0x88 ? 1 : -1];
typedef char FilteredGroupedItemView_Entry_size[sizeof(FilteredGroupedItemView::Entry) == 0x88 ? 1 : -1];
