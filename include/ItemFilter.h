#pragma once
class CCObject;

class ItemFilter
{
  public:
    ItemFilter()
    {
    }
    virtual ~ItemFilter()
    {
    }
    virtual bool Accept(CCObject *item) = 0;
    bool IsCraftingItem(CCObject *item);
};
