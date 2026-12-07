#pragma once
// ItemFilterAll: accepts every item. Base ItemFilter (RTTI). No members.
// sizeof 4: the constructor site in FilteredGroupedItemView's constructor
// pushes 4 for the allocator 0x00413660 (0x007FAF49) and stores the vftable
// 0x00B248F4 into the result (0x007FAF5C). vftable 0x00B248F4 (2 slots, through
// RTTI): 0 ItemFilter's scalar deleting destructor 0x007F8330 (inherited), 1
// Accept = Stub::ReturnTrue_4 0x00722AE0 (its own: it accepts everything).
#include "ItemFilter.h"
class CCObject;

class ItemFilterAll : public ItemFilter
{
  public:
    virtual bool Accept(CCObject *item)
    {
        return true;
    } // slot 1, 0x00722AE0 (folded with every other ReturnTrue_4)
};
typedef char ItemFilterAll_size[sizeof(ItemFilterAll) == 4 ? 1 : -1];
