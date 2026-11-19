namespace std {
struct _Tree {
    _Tree(const _Tree& right);
    char pad0[0xc];
};
template <class K, class V> struct map : public _Tree {
    map(const map& right) : _Tree(right), unkC(right.unkC), unk10(right.unk10) {}
    ~map();
    int unkC;
    int unk10;
};
}

class SlotItemIteratorImpl {
public:
    int pad0[5];
    SlotItemIteratorImpl(void* map);
};

class ItemLocation {
public:
    ItemLocation(const ItemLocation& o) : ownerId(o.ownerId) {}
    virtual ~ItemLocation();
    unsigned int ownerId;
};

class SlotItemLocation : public ItemLocation {
public:
    SlotItemLocation(const SlotItemLocation& source);
    virtual ~SlotItemLocation();
    virtual void* CreateIterator();
    std::map<unsigned int, void*> slots;
    unsigned int noSlot;
};

// FUNCTION: 0x007F4DE0
void* SlotItemLocation::CreateIterator()
{
    return new SlotItemIteratorImpl(&slots);
}
