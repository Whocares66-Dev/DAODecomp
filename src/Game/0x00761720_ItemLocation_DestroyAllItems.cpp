class ItemLocation;

class ItemMove {
public:
    char success;
    int pad[23];
    ~ItemMove();
};

class Item {
public:
    virtual ~Item();
};

class ItemIterator {
public:
    virtual ~ItemIterator();
    virtual void Advance();
    virtual void vf08();
    virtual bool IsValid();
    virtual Item* Current();
};

class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemLocation* container);
    ~ItemIteratorHandle();
    __forceinline bool Valid() { return handle != 0 && handle->IsValid(); }
    __forceinline Item* Cur() { return handle ? handle->Current() : 0; }
    __forceinline void Next() { if (handle) handle->Advance(); }
    ItemIterator* handle;
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add(void* a, void* b);
    virtual ItemMove Remove(Item* item, int count);
    unsigned int ownerId;

    void DestroyAllItems();
};

// FUNCTION: 0x00761720
void ItemLocation::DestroyAllItems()
{
    ItemIteratorHandle it(this);
    for (; it.Valid(); it.Next()) {
        Item* item = it.Cur();
        if (item != 0) {
            if (Remove(item, -1).success)
                delete item;
        }
    }
}
