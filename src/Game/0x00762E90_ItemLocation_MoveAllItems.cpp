namespace std {
template<class T> class vector {
public:
    explicit vector(unsigned int count);
    void ReserveIfAboveSize(unsigned int n);
    void push_back(T const& value);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk[4];
};
}

class ItemMove {
public:
    char pad[96];
    ItemMove();
    ItemMove(const ItemMove& other);
    ~ItemMove();
};

class ItemLocation;

class ItemIterator {
public:
    virtual ~ItemIterator();
    virtual void Advance();
    virtual void Slot8();
    virtual bool IsValid();
    virtual void* Current();
};

class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemLocation* container);
    ~ItemIteratorHandle();
    __forceinline bool Valid() { return handle != 0 && handle->IsValid(); }
    __forceinline void* Cur() { return handle ? handle->Current() : 0; }
    __forceinline void Next() { if (handle) handle->Advance(); }
    ItemIterator* handle;
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual int GetItemCount() = 0;

    static ItemMove MoveAllItems(ItemLocation* src, int count);
    static ItemMove MoveItemList(std::vector<void*>& items, int count);
};


// FUNCTION: 0x00762E90
ItemMove ItemLocation::MoveAllItems(ItemLocation* src, int count)
{
    void* item;
    if (src == 0 || count == 0)
        return ItemMove();
    std::vector<void*> items(0);
    items.ReserveIfAboveSize(src->ItemLocation::GetItemCount());
    {
        ItemIteratorHandle it(src);
        for (; it.Valid(); it.Next()) {
            item = it.Cur();
            items.push_back(item);
        }
    }
    return MoveItemList(items, count);
}
