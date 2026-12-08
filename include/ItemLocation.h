#pragma once
// ItemLocation: the abstract base of Inventory (vftable 0x00B1B974),
// ListItemLocation (0x00B2308C), Equipment's slot locations (0x00B1FB8C) and
// Backpack. sizeof 0x8 (structs.csv: the constructor 0x00761170 writes the vptr
// and the owner id); the base table 0x00B1CE74 has 26 slots, the pure ones
// filled by the subclasses.
#include "ItemLocationKey.h"
namespace SmartData
{
class IAttribute;
}
// only named here: a file that calls these members includes ItemMove.h (and
// ECString.h / ECDynArray.h as it needs them)
namespace ECBase
{
class ECString;
template <class T> class ECDynArray;
} // namespace ECBase
class ItemMove;
class ItemIteratorImpl;
class CCItem;
class CResGFF;
namespace Math
{
class Vector4f;
}
namespace Gff4
{
class BlockRef;
class Template;
class RootedFile;
} // namespace Gff4

class ItemLocation
{
  public:
    ItemLocation(unsigned int ownerId); // 0x00761170
    virtual ~ItemLocation();            // slot 0, 0x00761190 (scalar deleting 0x007612C0)
    virtual ItemMove Add(CCItem *item,
                         const ItemLocationKey &location); // slot 1, 0x00762240
    virtual ItemMove Remove(CCItem *item, int count);      // slot 2, 0x007619E0
    virtual ItemMove RemoveByTag(const ECBase::ECString &tag,
                                 int count); // slot 3, 0x00761B30
    virtual void SaveItemList(Gff4::BlockRef *structBuilder,
                              unsigned int listId); // slot 4, 0x00761D10
    virtual void SaveEmptyItemList(Gff4::BlockRef *saveStruct,
                                   unsigned int fieldId); // slot 5, 0x00761470
    virtual void LoadItemList(Gff4::BlockRef *structReader,
                              unsigned int listId); // slot 6, 0x007626C0
    virtual bool vf1C() = 0;                        // slot 7 (ReturnFalse in Inventory and
                                                    // ListItemLocation, ReturnTrue in Equipment)
    virtual bool SameKey(const ItemLocationKey &current,
                         const ItemLocationKey &requested) const = 0; // slot 8
    virtual CCItem *GetItemByIndex(unsigned int index) = 0;           // slot 9
    virtual void ReAddItem(CCItem *item); // slot 10 (NoOp_4 here; 0x007CA770 in ListItemLocation)
    virtual int GetSortMode();          // slot 11 (ReturnZero here; 0x007CAB80 in ListItemLocation)
    virtual bool CanAdd(CCItem *item,
                        const ItemLocationKey &location); // slot 12, 0x007612A0
    virtual bool CanRemove(CCItem *item);                 // slot 13, 0x007612B0
    virtual void AddAt(CCItem *item,
                       const ItemLocationKey &location) = 0; // slot 14 (Equipment: AddAt 0x00797AA0)
    virtual void RemoveItem(CCItem *item) = 0;               // slot 15
    virtual int GetItemCount() = 0;                          // slot 16 (a body at 0x00761220 too)
    int CountItems();                                        // 0x00761270: ItemLocation::GetItemCount, called directly
    int CountItemsIf(unsigned char (*predicate)(CCItem *));  // 0x0069FA00 (Equipment and Inventory call it)
    virtual unsigned char ContainsItem(CCItem *item) = 0;      // slot 17 (ContainsItemOrFalse is the
                                                             // non-virtual wrapper)
    virtual CCItem *GetItemAtLocation(
        const ItemLocationKey &location) = 0; // slot 18 (the subclasses call theirs GetItemAt;
                                              // GetItemAt below is the base wrapper)
    virtual ItemLocationKey *FindItemLocation(ItemLocationKey *out,
                                              CCItem *item) = 0; // slot 19
    virtual ItemLocationKey FindLocationFor(CCItem *item) = 0;   // slot 20
    virtual void OnItemAdded(ItemMove *event);                        // slot 21 (NoOp_4 here; Equipment 0x00797D10)
    virtual void OnItemRemoved(ItemMove *event);                      // slot 22 (NoOp_4 here; Equipment 0x00797E20)
    virtual ItemIteratorImpl *CreateIterator() = 0;                          // slot 23
    virtual ItemLocationKey PositionToLocation(const Math::Vector4f *position);  // slot 24, 0x00761560
    virtual Math::Vector4f *LocationToPosition(Math::Vector4f *outVector,
                                      const ItemLocationKey *location); // slot 25, 0x007615A0

    bool CanAddChecked(CCItem *item,
                       const ItemLocationKey &location);            // 0x007611A0
    bool CanRemoveChecked(CCItem *item);                            // 0x007611E0
    CCItem *GetItemAt(const ItemLocationKey &location);             // 0x00761260: slot 18
    int ContainsItemOrFalse(CCItem *item);                            // 0x00761230
    SmartData::IAttribute *GetItemAttributeByIndex(int index); // 0x00761280
    ItemLocationKey FindItemLocationOrInvalid(CCItem *item);        // 0x007612E0
    ItemLocationKey FindLocationForOrInvalid(CCItem *item);         // 0x00761340
    CCItem *FindByTag(const ECBase::ECString &tag);                 // 0x007613A0
    void MakeAllItemsDroppable(int unused);                         // 0x007614B0
    int CountByTag(const ECBase::ECString &tag);                    // 0x007615F0
    void AppendItemsTo(void *outVector);                            // 0x00761870
    void DestroyAllItems();                                         // 0x00761720
    ItemMove AddItemFindingPlace(CCItem *item);                     // 0x00761940
    void LoadItemsFromTemplate(CResGFF *gff, unsigned int *structHandle); // 0x00761EC0
    static ItemMove __cdecl TryAddItem(CCItem *item, ItemLocation *dest,
                                       const ItemLocationKey &location); // 0x00762010
    static ItemMove RemoveItemFromItsLocation(CCItem *item,
                                              int count); // 0x00762100
    static void AddItemListToSchema(Gff4::Template *schema, Gff4::RootedFile *file,
                                    unsigned int id); // 0x00762610
    static ItemMove MoveItemTo(CCItem *item, ItemLocation *location,
                               const ItemLocationKey *requestedKey); // 0x00762990
    static ItemMove __cdecl AddItemTo(CCItem *item,
                                      ItemLocation *dest); // 0x00762B90
    static ItemMove MoveItemFindingPlace(CCItem *item,
                                         ItemLocation *dest); // 0x00762C40
    static ItemMove MoveItemList(ECBase::ECDynArray<CCItem *> &items,
                                 ItemLocation *loc); // 0x00762D60
    static ItemMove MoveAllItems(ItemLocation *src,
                                 ItemLocation *dst); // 0x00762E90
    void SetOwnerId(unsigned int id);                // 0x00837BF0 (folded Stub::SetDword_0x4)

    static ItemLocationKey s_invalidLocation; // 0x00C1CEF8
    unsigned int ownerId;                     // +0x4: the id of the object that owns the location
};
typedef char ItemLocation_size_0x8[sizeof(ItemLocation) == 0x8 ? 1 : -1];
