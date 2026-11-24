#pragma once
#include <ItemIteratorImpl.h>
#include "ECBase/ECDynArray.h"
class ArrayItemIteratorImpl : public ItemIteratorImpl {
public:
    ArrayItemIteratorImpl(void* itemArray);
    virtual ~ArrayItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual int IsValid();
    virtual CCItem* Current();
    virtual int CurrentId();
    virtual ItemLocation CurrentLocation();
protected:
    ECBase::ECDynArray<CCItem*> items;
    union { unsigned int index; int unk14; };
};

