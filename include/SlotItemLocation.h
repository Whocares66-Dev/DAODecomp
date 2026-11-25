#pragma once
// sizeof 0x20 (structs.csv / matched files), 0 virtual slots own, 16 overrides.
#include "ItemLocation.h"
#include "Map.h"
#include <stddef.h>
class CCItem; class ItemKey; class ItemLocationKey; class SlotItemLocationOut;

class SlotItemLocation : public ItemLocation {
public:
    virtual ~SlotItemLocation();  // override slot 0, 0x007984A0
    virtual bool vf1C();  // override slot 7, 0x004137C0
    virtual bool SameKey(const ItemLocationKey& current, const ItemLocationKey& requested) const;  // override slot 8, 0x007F4DC0
    virtual CCItem* GetItemByIndex(unsigned int index);  // override slot 9, 0x007F4F30
    virtual bool CanAdd(CCItem* item, const ItemLocationKey& location);  // override slot 12, 0x00821560
    virtual bool CanRemove(CCItem* item);  // override slot 13, 0x00722AE0
    virtual void SetItemAt(unsigned int itemId, void* position);  // override slot 14, 0x007F5200
    virtual void RemoveItem(CCItem* item);  // override slot 15, 0x007F5250
    virtual int GetItemCount();  // override slot 16, 0x0041F050
    virtual unsigned char ContainsItem(void* item);  // override slot 17, 0x007F4FD0
    virtual void* GetItemAt(ItemKey* location);  // override slot 18, 0x007F5170
    virtual ItemLocationKey* FindItemLocation(ItemLocationKey* out, CCItem* item);  // override slot 19, 0x007F5080
    virtual SlotItemLocationOut* FindLocationFor(SlotItemLocationOut* out, int arg2);  // override slot 20, 0x007F4F00
    virtual void* CreateIterator();  // override slot 23, 0x007F4DE0
    virtual void * PositionToLocation(void* outRecord, void* position);  // override slot 24, 0x00797420
    virtual void* LocationToPosition(void* outVector, void* location);  // override slot 25, 0x00797490
    int AddSlot(unsigned int slot);  // 0x007F51A0
    unsigned int GetItemIdAt(int slot);  // 0x007F4F40
    int GetSlotOfItem(unsigned int itemId);  // 0x007F4EE0
    CCItem* ItemIn(int slot);  // 0x007F4EA0
    SlotItemLocation(const SlotItemLocation& source);  // 0x00798410
    SlotItemLocation(void* owner, unsigned int invalidSlot);  // 0x007F5290

    Map<unsigned int,CCItem*> slots;  // +0x8 structs.csv
    unsigned int noSlot;  // +0x1C
};
typedef char SlotItemLocation_off_slots[offsetof(SlotItemLocation, slots) == 0x8 ? 1 : -1];
typedef char SlotItemLocation_off_noSlot[offsetof(SlotItemLocation, noSlot) == 0x1C ? 1 : -1];
typedef char SlotItemLocation_size[sizeof(SlotItemLocation) == 0x20 ? 1 : -1];
