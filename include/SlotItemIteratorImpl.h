#pragma once

struct SlotLocation;

#include "ItemIteratorImpl.h"

class MapItemIteratorImpl : public ItemIteratorImpl {
public:
    MapItemIteratorImpl(void* map);
    virtual ~MapItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual int IsValid();
    virtual CCItem* Current();
    virtual int CurrentId();
    int Key();
    int* map;
    void* treeIteratorOwner;
    void* node;
    unsigned char valid;
};

struct Pair64 {
    unsigned int lo;
    unsigned int hi;
};

struct SlotLocation {
    Pair64 a;
    Pair64 b;
    Pair64 c;
};

class SlotItemIteratorImpl : public MapItemIteratorImpl {
public:
    SlotItemIteratorImpl(void* map);
    virtual ~SlotItemIteratorImpl();
    virtual ItemLocation CurrentLocation();
};
