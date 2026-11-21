#pragma once

class CCItem;
struct ItemLocation;

class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl();
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual bool IsValid() = 0;
    virtual CCItem* Current() = 0;
    virtual int CurrentId() = 0;
    virtual ItemLocation CurrentLocation() = 0;
};
