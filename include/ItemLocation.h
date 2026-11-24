#pragma once
// ItemLocation: the abstract base of Inventory (vftable 0x00B1B974), ListItemLocation (0x00B2308C), Equipment's slot
// locations (0x00B1FB8C) and Backpack. sizeof 0x8 (structs.csv: the constructor 0x00761170 writes the vptr and the
// owner id); the base table 0x00B1CE74 has 26 slots, the pure ones filled by the subclasses.
#include "ItemLocationKey.h"
// only named here: a file that calls these members includes ItemMove.h (and ECString.h / ECDynArray.h as it needs them)
namespace ECBase { class ECString; template<class T> class ECDynArray; }
class ItemMove;
class CCItem;
namespace Gff4 { class Template; class RootedFile; }

class ItemLocation {
public:
    ItemLocation(unsigned int ownerId);                                      // 0x00761170
    virtual ~ItemLocation();                                                 // slot 0, 0x00761190 (scalar deleting 0x007612C0)
    virtual ItemMove Add(CCItem* item, const ItemLocationKey& location);     // slot 1, 0x00762240
    virtual ItemMove Remove(CCItem* item, int count);                        // slot 2, 0x007619E0
    virtual ItemMove RemoveByTag(const ECBase::ECString& tag, int count);    // slot 3, 0x00761B30
    virtual void SaveItemList(void* structBuilder, unsigned int listId);     // slot 4, 0x00761D10
    virtual void SaveEmptyItemList(void* saveStruct, unsigned int fieldId);  // slot 5, 0x00761470
    virtual void LoadItemList(void* structReader, unsigned int listId);      // slot 6, 0x007626C0
    virtual bool vf1C() = 0;                                                 // slot 7 (ReturnFalse in Inventory and ListItemLocation, ReturnTrue in Equipment)
    virtual bool SameKey(const ItemLocationKey& current, const ItemLocationKey& requested) const = 0;  // slot 8
    virtual CCItem* GetItemByIndex(unsigned int index) = 0;                  // slot 9
    virtual void ReAddItem(void* item);                                      // slot 10 (NoOp_4 here; 0x007CA770 in ListItemLocation)
    virtual int GetSortMode();                                               // slot 11 (ReturnZero here; 0x007CAB80 in ListItemLocation)
    virtual bool CanAdd(CCItem* item, const ItemLocationKey& location);                       // slot 12, 0x007612A0
    virtual bool CanRemove(CCItem* item);                                   // slot 13, 0x007612B0
    virtual void InsertItem(CCItem* item, const ItemLocationKey& location) = 0;                 // slot 14 (Equipment: AddAt 0x00797AA0)
    virtual void RemoveItem(CCItem* item) = 0;                                // slot 15
    virtual int GetItemCount() = 0;                                          // slot 16 (a body at 0x00761220 too)
    virtual unsigned char ContainsItem(void* item) = 0;                      // slot 17 (0x00761230 is ContainsItemOrFalse)
    virtual CCItem* GetItemAtLocation(const ItemLocationKey& location) = 0;  // slot 18 (the subclasses call theirs GetItemAt; 0x00761260 is the base wrapper)
    virtual ItemLocationKey* FindItemLocation(ItemLocationKey* out, CCItem* item) = 0;               // slot 19
    virtual ItemLocationKey FindLocationFor(CCItem* item) = 0;                 // slot 20
    virtual void OnItemAdded(void* item);                                    // slot 21 (NoOp_4 here; Equipment 0x00797D10)
    virtual void OnItemRemoved(void* item);                                  // slot 22 (NoOp_4 here; Equipment 0x00797E20)
    virtual void* CreateIterator() = 0;                                      // slot 23
    virtual ItemLocationKey PositionToLocation(void* position);              // slot 24, 0x00761560
    virtual void* LocationToPosition(void* outVector, void* location);       // slot 25, 0x007615A0

    bool CanAddChecked(CCItem* item, const ItemLocationKey& location);                          // 0x007611A0
    bool CanRemoveChecked(CCItem* item);                                      // 0x007611E0
    CCItem* GetItemAt(const ItemLocationKey& location);                      // 0x00761260: slot 18
    int ContainsItemOrFalse(void* item);                                     // 0x00761230
    void* GetItemAttributeByIndex(int index);                                // 0x00761280
    ItemLocationKey FindItemLocationOrInvalid(CCItem* item);                   // 0x007612E0
    ItemLocationKey FindLocationForOrInvalid(CCItem* item);                    // 0x00761340
    CCItem* FindByTag(const ECBase::ECString& tag);                          // 0x007613A0
    void MakeAllItemsDroppable(int unused);                                  // 0x007614B0
    int CountByTag(const ECBase::ECString& tag);                             // 0x007615F0
    void AppendItemsTo(void* outVector);                                     // 0x00761870
    void DestroyAllItems();                                                  // 0x00761720
    ItemMove AddItemFindingPlace(CCItem* item);                              // 0x00761940
    void LoadItemsFromTemplate(void* gffStruct, int templateIndex);          // 0x00761EC0
    static ItemMove __cdecl TryAddItem(CCItem* item, ItemLocation* dest, const ItemLocationKey& location);  // 0x00762010
    static ItemMove RemoveItemFromItsLocation(CCItem* item, int count);      // 0x00762100
    static void AddItemListToSchema(Gff4::Template* schema, Gff4::RootedFile* file, unsigned int id);  // 0x00762610
    static ItemMove MoveItemTo(CCItem* item, ItemLocation* location, const ItemLocationKey* requestedKey);  // 0x00762990
    static ItemMove MoveItemFindingPlace(void* item, ItemLocation* dest);    // 0x00762C40
    static ItemMove MoveItemList(ECBase::ECDynArray<CCItem*>& items, ItemLocation* loc);  // 0x00762D60
    static ItemMove MoveAllItems(ItemLocation* src, ItemLocation* dst);      // 0x00762E90
    // 0x00763040: the library has it as a static __stdcall (out, item, count); the exe's callers pass an ItemPossessor in
    // ecx (Store::SellItem 0x007EC378: lea ecx,[edi+0x440]; CSSubActionHandler::DropItem; CCItem::EventHandler), which the
    // body ignores, and take the record through the out pointer or by value
    void* RemoveItemFromItsLocation_stdcall(void* out, void* item, int count);
    // the same function with the record returned by value (the address library's class, ItemLocation, is kept)
    ItemMove RemoveItemFromItsLocation_stdcall(void* item, int count) throw();

    static ItemLocationKey s_invalidLocation;   // 0x00C1CEF8
    unsigned int ownerId;                       // +0x4: the id of the object that owns the location
};
typedef char ItemLocation_size_0x8[sizeof(ItemLocation) == 0x8 ? 1 : -1];
