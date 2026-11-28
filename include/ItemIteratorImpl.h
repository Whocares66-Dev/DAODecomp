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
    virtual int IsValid() = 0;
    // Callers of the original interface consume the normalized low byte.
    __forceinline bool IsValidBool()
    {
        int valid = IsValid();
        return *reinterpret_cast<const bool *>(&valid);
    }
    virtual CCItem *Current() = 0;
    virtual int CurrentId() = 0;
    virtual ItemLocationKey CurrentLocation() = 0;
};
