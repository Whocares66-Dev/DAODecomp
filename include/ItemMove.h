#pragma once
// ItemMove: the record of an item move or add (sizeof 0x60, structs.csv: the
// copy constructor 0x006B23B0 ends with the LocString's last bytes at +0x5E).
// Returned by value from ItemPossessor's and ItemLocation's movers.
#include "ECBase/ECDynArray.h"
#include "LocString.h"
#include "ItemLocationKey.h"
class CCItem;
class ItemLocation;
class ItemMove
{
  public:
    bool success;                               // +0x0
    ItemLocationKey key;                        // +0x4
    CCItem *item;                               // +0x1C
    ECBase::ECDynArray<CCItem *> displaced;     // +0x20: items pushed out, deleted through slot 102
                                                // (ForScript_DestroyObject)
    unsigned char itemChanged;                  // +0x30
    int count;                                  // +0x34
    LocString message;                          // +0x38
    ItemMove &operator=(const ItemMove &other); // 0x006B2320
    ItemMove(const ItemMove &other);            // 0x006B23B0
    ~ItemMove();                                // 0x007616C0
    ItemMove();                                 // 0x007617F0
    void DestroyDisplacedItems();               // 0x007621E0
    void MoveItemsTo(ItemLocation *holder);     // 0x00762FB0
};
typedef char ItemMove_size_0x60[sizeof(ItemMove) == 0x60 ? 1 : -1];
#include "ItemLocation.h"
