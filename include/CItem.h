#pragma once

// CItem: the item data CCItem carries at +0x440 (sizeof 0x68; structs.csv:
// built in place by CItem::CItem 0x00A66270 at 0x00756A8E). Its vftable
// 0x00B59728 has two slots; in a CCItem the word holds the CCItem's own table
// 0x00B1C4E4.

#ifndef CITEM_EXTERNAL_TYPES
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"
#include "ItemLocationKey.h"
#include "ItemLocation.h"
typedef ItemLocationKey CItemLocationKey;
typedef ECBase::ECString CItemString;
#endif
// A unit that still carries private copies of CCObject/CCItem and their string
// and location types defines CITEM_EXTERNAL_TYPES and supplies CItemLocationKey
// and CItemString itself (they go with the unit's private copies).

class CItem
{
  public:
    virtual ~CItem();                                    // slot 0, 0x00A66550
    virtual void SetBaseItem(unsigned short baseItemId); // slot 1, 0x00A66770
    CItem();
    CItem(const CItem &other);
    unsigned int GetEquippableSlots();
    bool IsTwoHanded();
    bool IsHeavyOneHanded();
    int *GetInventorySize(int *out);
    void SetVariation(unsigned char variation);
    void SetOwnerId(unsigned int id); // folded setter of +0x8 (0x0041CD70)
    __forceinline unsigned short GetBaseItem() const
    {
        return baseItemRow;
    } // inline in the exe's callers (movzx, then the compare)
    unsigned char flag4;        // +0x4: zeroed by the constructor (0x00A662A1)
    char pad_0005[0x3];         // +0x5 unproven
    unsigned int ownerId;       // +0x8: the possessor's id (ItemPossessor::OnItemAdded
                                // sets it, OnItemRemoved sets -1)
    CItemLocationKey location;  // +0xC: where the item sits in its holder; the constructor
                                // copies ItemLocation::s_invalidLocation
    unsigned short baseItemRow; // +0x24
    unsigned char variation;    // +0x26
    char pad_0027[0x1];         // +0x27 unproven
    unsigned int tintOverride;  // +0x28
    unsigned char heraldry;     // +0x2C
    char pad_002D[0x3];         // +0x2D unproven
    CItemString modelName;      // +0x30
    CItemString iconName;       // +0x4C
};

#ifndef CITEM_EXTERNAL_TYPES
#include <stddef.h>
typedef char CItem_modelName_at_0x30[offsetof(CItem, modelName) == 0x30 ? 1 : -1];
typedef char CItem_iconName_at_0x4C[offsetof(CItem, iconName) == 0x4C ? 1 : -1];
typedef char CItem_size_is_0x68[sizeof(CItem) == 0x68 ? 1 : -1];
#endif

// Free functions defined in CItem.cpp, declared here once for all users.
namespace ECBase
{
class ECString;
} // namespace ECBase

namespace Items
{
::ECBase::ECString GetVariationModelName(int, int);
} // namespace Items

namespace Items
{
unsigned int MaskToSlot(unsigned int);
} // namespace Items
