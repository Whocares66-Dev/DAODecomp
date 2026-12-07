#pragma once
#include <ItemIteratorImpl.h>
#include "ECBase/ECDynArray.h"
class ArrayItemIteratorImpl : public ItemIteratorImpl
{
  public:
    ArrayItemIteratorImpl(ECBase::ECDynArray<CCItem *> *itemArray);
    virtual ~ArrayItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual bool IsValid();
    virtual CCItem *Current();
    virtual int CurrentId();
    virtual ItemLocationKey CurrentLocation() = 0;

  protected:
    ECBase::ECDynArray<CCItem *> items;
    union {
        unsigned int index;
        int unk14;
    };
};
