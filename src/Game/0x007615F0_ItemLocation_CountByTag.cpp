namespace ECBase { class ECString { public: bool operator==(const ECString& other); }; }
namespace SmartData { class Attribute { public: int Get(); }; }
class CCItem {
public:
    bool IsStackable();
    char pad0[0xb8];
    ECBase::ECString name;
    char pad1[0x5f0 - 0xb9];
    SmartData::Attribute stackSize;
};
class ItemLocation;
class ItemContainer;
class ItemIterator {
public:
    virtual ~ItemIterator();
    virtual void Advance();
    virtual void vf08();
    virtual bool HasCurrent();
    virtual CCItem* Current();
};
class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemContainer* container);
    ~ItemIteratorHandle();
    ItemIterator* iterator;
    __forceinline bool Valid() { return iterator && iterator->HasCurrent(); }
    __forceinline CCItem* Current() { return iterator ? iterator->Current() : 0; }
    __forceinline void Next() { if (iterator) iterator->Advance(); }
};
class ItemLocation {
public:
    int CountByTag(const ECBase::ECString& tag);
};
// FUNCTION: 0x007615F0
int ItemLocation::CountByTag(const ECBase::ECString& tag)
{
    int count = 0;
    ItemIteratorHandle it((ItemContainer*)this);
    while (it.Valid()) {
        CCItem* item = it.Current();
        if (item && item->name == tag) {
            if (item->IsStackable())
                count += item->stackSize.Get();
            else
                count++;
        }
        it.Next();
    }
    return count;
}

