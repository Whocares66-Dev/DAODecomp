#pragma once
// ListItemLocation: an ItemLocation holding its items in an array (vftable
// 0x00B2308C; Backpack derives from it at 0x00B26464). sizeof 0x48
// (structs.csv; Backpack's second base starts at 0x48).
#include "ItemLocation.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"

class ListItemLocation : public ItemLocation
{
  public:
    ListItemLocation(unsigned int owner); // 0x007CAAE0
    virtual ~ListItemLocation();          // 0x007CAB90 (scalar deleting 0x007CACC0)
    virtual void SaveItemList(Gff4::BlockRef *blockRef,
                              unsigned int arg); // slot 4, 0x007CA810
    virtual void LoadItemList(Gff4::BlockRef *blockRef,
                              unsigned int arg); // slot 6, 0x007CA990
    virtual bool vf1C();                         // slot 7 (Stub::ReturnFalse)
    virtual bool SameKey(const ItemLocationKey &current,
                         const ItemLocationKey &requested) const; // slot 8, 0x007CA5C0
    virtual CCItem *GetItemByIndex(unsigned int index);           // slot 9, 0x007CA850
    virtual void ReAddItem(CCItem *item);                           // slot 10, 0x007CA770
    virtual int GetSortMode();                                    // slot 11, 0x007CAB80
    virtual bool CanAdd(CCItem *item,
                        const ItemLocationKey &location); // slot 12, 0x007CA890
    virtual bool CanRemove(CCItem *item);                 // slot 13 (Stub::ReturnTrue_4)
    virtual void AddAt(CCItem *item,
                       const ItemLocationKey &location);                // slot 14, 0x007CAC30
    virtual void RemoveItem(CCItem *item);                              // slot 15, 0x007CAAA0
    virtual int GetItemCount();                                         // slot 16, 0x007CA920
    virtual unsigned char ContainsItem(CCItem *item);                     // slot 17, 0x007CA9E0
    virtual CCItem *GetItemAtLocation(const ItemLocationKey &location); // slot 18, 0x007CA940 (named GetItemAt)
    virtual ItemLocationKey *FindItemLocation(ItemLocationKey *out, CCItem *item); // slot 19, 0x007CAA00
    virtual ItemLocationKey FindLocationFor(CCItem *item);                         // slot 20, 0x007CA5E0
    virtual ItemIteratorImpl *CreateIterator();                                                // slot 23, 0x007CA500
    virtual ItemLocationKey PositionToLocation(const Math::Vector4f *position);                    // slot 24, 0x007CA6C0
    virtual Math::Vector4f *LocationToPosition(Math::Vector4f *outVector,
                                      const ItemLocationKey *location); // slot 25, 0x007CA730

    void SetMaxInventorySize(int maxSize); // 0x007CA4F0
    static void __cdecl AddSaveFieldsToSchema(Gff4::Template *tmpl, Gff4::RootedFile *file,
                                              unsigned int listId); // 0x007CAC90

    ECBase::ECDynArray<CCItem *> items;  // +0x8: the items; owned, deleted through their vftable
    SmartData::Attribute<int> itemCount; // +0x18
    SmartData::Attribute<int> maxItems;  // +0x28: constructed 0x60
    SmartData::Attribute<int> sortMode;  // +0x38
};
typedef char ListItemLocation_size_0x48[sizeof(ListItemLocation) == 0x48 ? 1 : -1];
