class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl();
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual void IsValid() = 0;
    virtual void Current() = 0;
    virtual void CurrentId() = 0;
    virtual void* CurrentLocation(void* outLocation) = 0;
};

class ArrayItemIteratorImpl : public ItemIteratorImpl {
public:
    ArrayItemIteratorImpl(void* itemArray);
    virtual ~ArrayItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual void IsValid();
    virtual void Current();
    virtual void CurrentId();
    virtual void* CurrentLocation(void* outLocation);
    int pad4[4];
    unsigned int index;
};

class ListItemIteratorImpl : public ArrayItemIteratorImpl {
public:
    ListItemIteratorImpl(void* itemVector);
    virtual void* CurrentLocation(void* outLocation);
};

// FUNCTION: 0x007CA4D0
ListItemIteratorImpl::ListItemIteratorImpl(void* itemVector) : ArrayItemIteratorImpl(itemVector) {
}
