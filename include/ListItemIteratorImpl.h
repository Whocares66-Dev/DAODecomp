#pragma once

#include "ItemIteratorImpl.h"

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
    int pad4[4];
    unsigned int index;
};

class ListItemIteratorImpl : public ArrayItemIteratorImpl {
public:
    ListItemIteratorImpl(void* itemVector);
    virtual ItemLocation CurrentLocation();
};
