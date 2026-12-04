#pragma once

class CCItem;
struct ItemLocation;
struct ItemLocationKey;

class ItemIteratorImpl
{
  public:
    virtual ~ItemIteratorImpl()
    {
    }
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual bool IsValid() = 0;
    __forceinline bool IsValidBool()
    {
        return IsValid();
    }
    virtual CCItem *Current() = 0;
    virtual int CurrentId() = 0;
    virtual ItemLocationKey CurrentLocation() = 0;
};
