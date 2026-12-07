#pragma once

#include "ArrayItemIteratorImpl.h"

class ListItemIteratorImpl : public ArrayItemIteratorImpl
{
  public:
    ListItemIteratorImpl(ECBase::ECDynArray<CCItem *> *itemVector);
    virtual ItemLocationKey CurrentLocation();
};
