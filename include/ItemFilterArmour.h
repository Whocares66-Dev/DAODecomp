#pragma once

#include "ItemFilter.h"
class CCObject;

class ItemFilterArmour : public ItemFilter
{
  public:
    virtual bool Accept(CCObject *item); // override slot 1, matched, 0x0080E030
};
