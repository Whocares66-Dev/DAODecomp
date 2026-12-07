#pragma once

#include "ItemFilter.h"
class CCObject;

class ItemFilterWeapons : public ItemFilter
{
  public:
    virtual bool Accept(CCObject *item); // override slot 1, matched, 0x0080E010
};
