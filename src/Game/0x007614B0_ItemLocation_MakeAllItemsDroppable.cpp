class ItemLocation;
class Item;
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
    ItemIterator* handle;
    __forceinline bool Valid() { return handle && handle->IsValid(); }
    __forceinline Item* Cur() { return handle ? handle->Current() : 0; }
    __forceinline void Next() { if (handle) handle->Advance(); }
};
class Item {
public:
    char pad0[0x4b0];
    bool unk4B0;
};
class ItemLocation {
public:
    void MakeAllItemsDroppable(int unused);
};
// FUNCTION: 0x007614B0
void ItemLocation::MakeAllItemsDroppable(int unused)
{
    ItemIteratorHandle it(this);
    for (; it.Valid(); it.Next()) {
        if (it.Cur())
            it.Cur()->unk4B0 = true;
    }
}
