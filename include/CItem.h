#pragma once

// CItem: the item data CCItem carries at +0x440 (sizeof 0x68; structs.csv: built in place by CItem::CItem 0x00A66270
// at 0x00756A8E). Its vftable 0x00B59728 has two slots; in a CCItem the word holds the CCItem's own table 0x00B1C4E4.
//
// Units on the real header chain (SmartData/Attribute.h, e.g. through CCObject.h) get the real ECBase::ECString and
// ItemLocationKey. The matched files written against the old layout (their own fake std::wstring and a key struct
// named ItemLocation) still get that declaration until they move onto the real headers.
#ifndef DAO_SMARTDATA_ATTRIBUTE_REAL
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
wstring(const wstring& other);
};
}
class ItemLocation {
public:
    int index;
    int group;
    int slot;
    int set;
    int field4;
    int field5;
    static ItemLocation s_invalidLocation;
};
typedef ItemLocation CItemLocationKey;
typedef std::wstring CItemString;
#else
#include "ECBase/ECString.h"
#include "ItemLocationKey.h"
#include "ItemLocation.h"
typedef ItemLocationKey CItemLocationKey;
typedef ECBase::ECString CItemString;
#endif

class CItem {
public:
    virtual ~CItem();  // slot 0, 0x00A66550
    virtual void SetBaseItem(unsigned short baseItemId);  // slot 1, 0x00A66770
    CItem();
    CItem(const CItem& other);
    unsigned int GetEquippableSlots();
    bool IsTwoHanded();
    bool IsHeavyOneHanded();
    int* GetInventorySize(int* out);
    void SetVariation(unsigned char variation);
    __forceinline unsigned short GetBaseItem() const { return baseItemRow; }  // inline in the exe's callers (movzx, then the compare)
    unsigned char flag4;  // +0x4: zeroed by the constructor (0x00A662A1)
    char pad_0005[0x3];  // +0x5 unproven
    unsigned int ownerId;  // +0x8: the possessor's id (ItemPossessor::OnItemAdded sets it, OnItemRemoved sets -1)
    CItemLocationKey location;  // +0xC: where the item sits in its holder; the constructor copies ItemLocation::s_invalidLocation
    unsigned short baseItemRow;  // +0x24
    unsigned char variation;  // +0x26
    char pad_0027[0x1];  // +0x27 unproven
    unsigned int tintOverride;  // +0x28
    unsigned char heraldry;  // +0x2C
    char pad_002D[0x3];  // +0x2D unproven
    CItemString modelName;  // +0x30
    CItemString iconName;  // +0x4C
};
