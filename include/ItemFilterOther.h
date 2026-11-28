#pragma once
#include "ItemFilter.h"

// Keep the empty base constructor available to callers that construct this
// filter. This also preserves the base vftable and RTTI emitted by those
// callers.
inline ItemFilter::ItemFilter()
{
}

class ItemFilterOther : public ItemFilter
{
  public:
    virtual bool Accept(void *item); // override slot 1, matched, 0x0080E0C0
};
