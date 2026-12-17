#pragma once
#include "ItemFilter.h"
class CCItem;

class ItemFilterPlot : public ItemFilter
{
  public:
    virtual bool Accept(CCItem *item); // override slot 1, matched, 0x0080E100
                                       // No members: the allocation 0x007FB053 pushes 4 and 0x007FB061 stores only
                                       // the vftable 0xB24930. Accept 0x0080E100 reads byte +0x2C4 of the ITEM
                                       // argument, not of this.
};
