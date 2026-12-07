#pragma once
// Equipment: a creature's worn items (vftable 0x00B1FB8C; operator new(0x58) at
// 0x006B441E, constructor 0x00798C60). RTTI bases ItemLocation (+0) and
// DirtyFlaggable (+8, vftable 0x00B1FB7C).
#include "ItemLocation.h"
#include "DirtyFlaggable.h"
#include "EquipmentSet.h"
#include "SlotItemLocation.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include <vector>
#include <stddef.h>
namespace Gff4 { class RootedFile; }

class CCCreature;
class EquipmentItemIteratorImpl;
namespace Gff4
{
class BlockRef;
class Template;
} // namespace Gff4

class Equipment : public ItemLocation, public DirtyFlaggable
{
  public:
    Equipment(CCCreature *ownerObj); // 0x00798C60
    virtual ~Equipment();            // slot 0, 0x00798170 (body 0x007980B0)
    virtual bool vf1C();             // slot 7 (Stub::ReturnTrue)
    virtual bool SameKey(const ItemLocationKey &current,
                         const ItemLocationKey &requested) const; // slot 8, 0x007973A0
    virtual CCItem *GetItemByIndex(unsigned int index);           // slot 9, 0x00798150
    virtual bool CanAdd(CCItem *item,
                        const ItemLocationKey &location); // slot 12, 0x007970D0
    virtual void AddAt(CCItem *item,
                       const ItemLocationKey &location);                // slot 14, AddAt 0x00797AA0
    virtual void RemoveItem(CCItem *item);                              // slot 15, 0x00797660
    virtual int GetItemCount();                                         // slot 16, 0x00797100
    virtual unsigned char ContainsItem(CCItem *item);                     // slot 17, 0x00797B80
    virtual CCItem *GetItemAtLocation(const ItemLocationKey &location); // slot 18, 0x00797C00 (named GetItemAt)
    virtual ItemLocationKey *FindItemLocation(ItemLocationKey *out, CCItem *item); // slot 19, 0x00797C80
    virtual ItemLocationKey FindLocationFor(CCItem *item);                         // slot 20, 0x00797EC0
    virtual void OnItemAdded(ItemMove *event);                                          // slot 21, 0x00797D10
    virtual void OnItemRemoved(ItemMove *event);                                        // slot 22, 0x00797E20
    virtual ItemIteratorImpl *CreateIterator();                                                // slot 23, 0x00797740
    virtual ItemLocationKey PositionToLocation(const Math::Vector4f *position); // slot 24, 0x00797420 (SlotItemLocation's body)
    virtual Math::Vector4f *LocationToPosition(Math::Vector4f *outVector,
                                      const ItemLocationKey *location); // slot 25, 0x00797490
    virtual void Save(Gff4::BlockRef *saveStruct);    // new slot 26, 0x00797700
    virtual void Load(Gff4::BlockRef *saveStruct);    // new slot 27, 0x00797F70

    unsigned int GetActiveWeaponSet();                        // 0x00797410
    int GetSetCount();                                        // 0x007977B0
    void GetStoredItemIds(std::vector<unsigned int> &ids);    // 0x00798190
    void SwitchToSet(unsigned int setIndex);                  // 0x007977D0
    static void SaveSchema(Gff4::Template *builder, Gff4::RootedFile * itemListField); // 0x007982C0

    SmartData::Attribute<unsigned int> activeWeaponSet; // +0x10
    CCCreature *owner;                                  // +0x20: the creature that wears it (the ItemLocation
                                                        // owner id is its object id)
    SlotItemLocation slots;                             // +0x24: the live slot location (invalid slot 0xFF)
    ECBase::ECDynArray<EquipmentSet> weaponSets;        // +0x44: resized to 2, elements 0x20 bytes
    bool switching;                                     // +0x54: set for the duration of SwitchToSet
};

typedef char Equipment_activeWeaponSet_at_0x10[offsetof(Equipment, activeWeaponSet) == 0x10 ? 1 : -1];
typedef char Equipment_owner_at_0x20[offsetof(Equipment, owner) == 0x20 ? 1 : -1];
typedef char Equipment_slots_at_0x24[offsetof(Equipment, slots) == 0x24 ? 1 : -1];
typedef char Equipment_weaponSets_at_0x44[offsetof(Equipment, weaponSets) == 0x44 ? 1 : -1];
typedef char Equipment_switching_at_0x54[offsetof(Equipment, switching) == 0x54 ? 1 : -1];
typedef char Equipment_size_0x58[sizeof(Equipment) == 0x58 ? 1 : -1];
