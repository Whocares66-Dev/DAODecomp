// Candidate for 0x007F4DA0 SlotItemIteratorImpl::SlotItemIteratorImpl. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl();
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual void IsValid() = 0;
    virtual void Current() = 0;
    virtual void CurrentId() = 0;
    virtual void * CurrentLocation(void* outRecord) = 0;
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
    int* map;
    void* treeIteratorOwner;
    void* node;
    unsigned char valid;
};

class SlotItemIteratorImpl : public MapItemIteratorImpl {
public:
    SlotItemIteratorImpl(void* map);
    virtual ~SlotItemIteratorImpl();
    virtual void * CurrentLocation(void* outRecord);
};

// FUNCTION: 0x007F4DA0
SlotItemIteratorImpl::SlotItemIteratorImpl(void* map)
    : MapItemIteratorImpl(map)
{
}
