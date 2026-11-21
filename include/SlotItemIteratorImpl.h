#pragma once

struct SlotLocation;

class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl();
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual void IsValid() = 0;
    virtual void Current() = 0;
    virtual void CurrentId() = 0;
    virtual SlotLocation* CurrentLocation(SlotLocation* out) = 0;
};

class MapItemIteratorImpl : public ItemIteratorImpl {
public:
    MapItemIteratorImpl(void* map);
    virtual ~MapItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual void IsValid();
    virtual void Current();
    virtual void CurrentId();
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
    virtual SlotLocation* CurrentLocation(SlotLocation* out);
};
