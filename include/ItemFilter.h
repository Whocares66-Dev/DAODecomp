#pragma once
class CCItem;

class ItemFilter
{
  public:
    ItemFilter()
    {
    }
    virtual ~ItemFilter()
    {
    }
    virtual bool Accept(CCItem *item) = 0;
    bool IsCraftingItem(CCItem *item);
};
