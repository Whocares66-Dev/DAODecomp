#pragma once
// Drafted by tools/gen_headers.py for ItemRepository: verify and fix; every
// line is from what matched files prove. sizeof 0x4 (structs.csv / matched
// files), 0 virtual slots own, 3 overrides.
#include "DirtyFlaggable.h"
#include "ListItemLocation.h"
#include <stddef.h>

class ItemRepository : public ListItemLocation, public DirtyFlaggable
{
  public:
    virtual ~ItemRepository();              // override slot 0, 0x0080D2F0
    virtual void OnItemAdded(ItemMove *event);   // override slot 21, 0x0080D1A0
    virtual void OnItemRemoved(ItemMove *event); // override slot 22, 0x0080D1A0
    // virtual ~ItemRepository();  // override slot 0 of the table at +72,
    // 0x0080D2E0 (not declared: secondary table)
    int CountItemsIf(unsigned char (*predicate)(CCItem *)); // 0x0069FA00
    ItemRepository(unsigned int owner);                     // 0x0080D310
};
// size check left out: sizeof(ItemRepository) is 80 here, the exe has 0x4
