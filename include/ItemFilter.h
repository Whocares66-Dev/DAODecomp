#pragma once

class ItemFilter
{
  public:
    ItemFilter()
    {
    }
    virtual ~ItemFilter()
    {
    }
    virtual bool Accept(void *item) = 0;
    bool IsCraftingItem(void *item);
};
