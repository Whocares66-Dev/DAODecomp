#pragma once
// Inventory: a creature's item container, made of a backpack, plot items and
// money (vftable 0x00B1B974; operator new(0x54) at 0x006A29C5 and 0x006B4460,
// constructor 0x007405E0). RTTI base ItemLocation.
#include "ItemLocation.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
#include "Backpack.h"
#include "Money.h"
#include "PlotItems.h"

class Backpack;
class PlotItems;
class Money;
namespace Gff4
{
class BlockRef;
class Template;
class RootedFile;
} // namespace Gff4

class Inventory : public ItemLocation
{
  public:
    Inventory(unsigned int ownerId, int arg2, int arg3); // 0x007405E0
    virtual ~Inventory();                                // slot 0, 0x007402E0 (body 0x00740200)
    virtual ItemMove Add(CCItem *item,
                         const ItemLocationKey &location); // slot 1, 0x00740950
    virtual ItemMove Remove(CCItem *item, int count);      // slot 2, 0x00740300
    virtual ItemMove RemoveByTag(const ECBase::ECString &tag,
                                 int count); // slot 3, 0x00740430
    virtual bool vf1C();                     // slot 7
    virtual bool SameKey(const ItemLocationKey &current,
                         const ItemLocationKey &requested) const; // slot 8, 0x0073F5C0
    virtual CCItem *GetItemByIndex(unsigned int index);           // slot 9, 0x0073F5E0
    virtual bool CanAdd(CCItem *item,
                        const ItemLocationKey &location);               // slot 12, 0x0073F600
    virtual bool CanRemove(CCItem *item);                               // slot 13, 0x0073F640
    virtual void AddAt(CCItem *item, const ItemLocationKey &location);  // slot 14
    virtual void RemoveItem(CCItem *item);                              // slot 15
    virtual int GetItemCount();                                         // slot 16, 0x0073F670
    virtual unsigned char ContainsItem(CCItem *item);                     // slot 17, 0x0073F680
    virtual CCItem *GetItemAtLocation(const ItemLocationKey &location); // slot 18, 0x0073F6D0 (named GetItemAt)
    virtual ItemLocationKey *FindItemLocation(ItemLocationKey *out, CCItem *item); // slot 19, 0x0073F6F0
    virtual ItemLocationKey FindLocationFor(CCItem *item);                         // slot 20, 0x0073F710
    virtual ItemIteratorImpl *CreateIterator();                                                // slot 23, 0x00740530
    virtual void Save(Gff4::BlockRef *saveStruct);                                 // new slot 26, 0x0073FC70
    virtual void SaveEmpty(Gff4::BlockRef *saveStruct);                            // new slot 27, 0x0073F7A0
    virtual void Load(Gff4::BlockRef *saveStruct);                                 // new slot 28, 0x00740790

    CCItem *CraftRecipe(int recipe);                             // 0x0073FE00
    void LearnRecipe(int recipe);                                // 0x007408B0
    static void SaveSchema(Gff4::Template *schema, Gff4::RootedFile *file);  // 0x00740750
    static void __cdecl DeclarePlotItemsField(Gff4::Template *schema, Gff4::RootedFile *file); // 0x0080CFB0

    SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>
        backpack; // +0x8: the Backpack (allocated 0x50)
    SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>
        plotItems;                                                       // +0x18: the PlotItems (allocated 0x50)
    SmartData::Attribute<Money *, SmartData::PointerMemberLookup> money; // +0x28: the Money (allocated 0xA4)
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int> >,
                         SmartData::IndexedMemberLookup>
        craftingRecipes; // +0x38: field 16227
};

typedef char Inventory_backpack_at_0x8[offsetof(Inventory, backpack) == 0x8 ? 1 : -1];
typedef char Inventory_plotItems_at_0x18[offsetof(Inventory, plotItems) == 0x18 ? 1 : -1];
typedef char Inventory_money_at_0x28[offsetof(Inventory, money) == 0x28 ? 1 : -1];
typedef char Inventory_craftingRecipes_at_0x38[offsetof(Inventory, craftingRecipes) == 0x38 ? 1 : -1];
typedef char Inventory_size_0x54[sizeof(Inventory) == 0x54 ? 1 : -1];
