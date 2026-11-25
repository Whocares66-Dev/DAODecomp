#pragma once

struct SlotLocation;

#include "MapItemIteratorImpl.h"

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
    virtual ItemLocationKey CurrentLocation();
};
