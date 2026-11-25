#pragma once
// SlotItemLocation: an ItemLocation holding at most one item per slot number (vftable of EquipmentSet 0x00B1FB8C is
// its derived form; its own destructor 0x007984A0 is slot 0). sizeof 0x20 (structs.csv; EquipmentSet adds nothing:
// 0x0079785D shl eax,5 indexes the Equipment's EquipmentSet vector).
#include "ItemLocation.h"
#include "Map.h"
#include <stddef.h>

class SlotItemLocation : public ItemLocation {
public:
    SlotItemLocation(void* owner, unsigned int invalidSlot);                 // 0x007F5290
    SlotItemLocation(const SlotItemLocation& source);                        // 0x00798410
    virtual ~SlotItemLocation();                                             // slot 0, 0x007984A0 (body 0x007F5320)
    virtual bool vf1C();                                                     // slot 7
    virtual bool SameKey(const ItemLocationKey& current, const ItemLocationKey& requested) const;  // slot 8, 0x007F4DC0
    virtual CCItem* GetItemByIndex(unsigned int index);                      // slot 9, 0x007F4F30
    virtual bool CanAdd(CCItem* item, const ItemLocationKey& location);      // slot 12
    virtual bool CanRemove(CCItem* item);                                    // slot 13
    virtual void InsertItem(CCItem* item, const ItemLocationKey& location);  // slot 14, 0x007F5200
    virtual void RemoveItem(CCItem* item);                                   // slot 15, 0x007F5250
    virtual int GetItemCount();                                              // slot 16
    virtual unsigned char ContainsItem(void* item);                          // slot 17, 0x007F4FD0
    virtual CCItem* GetItemAtLocation(const ItemLocationKey& location);      // slot 18, 0x007F5170 (named GetItemAt)
    virtual ItemLocationKey* FindItemLocation(ItemLocationKey* out, CCItem* item);  // slot 19, 0x007F5080
    virtual ItemLocationKey FindLocationFor(CCItem* item);                   // slot 20, 0x007F4F00
    virtual void* CreateIterator();                                          // slot 23, 0x007F4DE0
    virtual ItemLocationKey PositionToLocation(void* position);              // slot 24, 0x00797420
    virtual void* LocationToPosition(void* outVector, void* location);       // slot 25, 0x00797490

    int AddSlot(unsigned int slot);                                          // 0x007F51A0
    unsigned int GetItemIdAt(int slot);                                      // 0x007F4F40
    int GetSlotOfItem(unsigned int itemId);                                  // 0x007F4EE0
    CCItem* ItemIn(int slot);                                                // 0x007F4EA0

    Map<unsigned int, CCItem*> slots;  // +0x8: slot number -> item (tree head at +0xC, size at +0x10)
    unsigned int noSlot;               // +0x1C: the constructor's second argument (0xFF), the slot of an item not held
};

typedef char SlotItemLocation_noSlot_at_0x1C[offsetof(SlotItemLocation, noSlot) == 0x1C ? 1 : -1];
typedef char SlotItemLocation_size_0x20[sizeof(SlotItemLocation) == 0x20 ? 1 : -1];
