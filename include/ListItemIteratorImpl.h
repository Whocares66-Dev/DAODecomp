#pragma once

#include "ArrayItemIteratorImpl.h"

class ListItemIteratorImpl : public ArrayItemIteratorImpl
{
  public:
    ListItemIteratorImpl(void *itemVector);
    virtual ItemLocationKey CurrentLocation();
};
