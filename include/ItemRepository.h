#pragma once
// Store and CCPlaceable allocate 0x50 bytes at 0x007ED92E and 0x0074EF1B.
// ListItemLocation starts at +0x00 and DirtyFlaggable at +0x48 (0x0080D310).
#include "DirtyFlaggable.h"
#include "ListItemLocation.h"

class ItemRepository : public ListItemLocation, public DirtyFlaggable
{
  public:
    virtual ~ItemRepository();                   // override slot 0, 0x0080D2F0
    virtual void OnItemAdded(ItemMove *event);   // override slot 21, 0x0080D1A0
    virtual void OnItemRemoved(ItemMove *event); // override slot 22, 0x0080D1A0
    // The DirtyFlaggable destructor thunk at 0x0080D2E0 adjusts this by -0x48.
    ItemRepository(unsigned int owner); // 0x0080D310
};
