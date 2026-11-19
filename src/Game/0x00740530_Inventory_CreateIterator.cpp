void* operator_new(unsigned int size);

namespace std {
template<class T>
struct vector {
    int pad0[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class ItemLocation {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool SameKey(const int& a, const int& b);
    void AppendItemsTo(void* outVector);
};

namespace SmartData {
class Attribute {
public:
    int pad0[4];
    ItemLocation* Get();
};
}

class ListItemIteratorImpl {
public:
    int pad0[6];
    ListItemIteratorImpl(void* itemVector);
};

class Inventory {
public:
    int pad0[2];
    SmartData::Attribute ItemLocation_data;
    SmartData::Attribute plotItems;
    void* CreateIterator();
};

// FUNCTION: 0x00740530
void* Inventory::CreateIterator()
{
    std::vector<void*> items(0);
    ItemLocation_data.Get()->AppendItemsTo(&items);
    plotItems.Get()->AppendItemsTo(&items);
    return new ListItemIteratorImpl(&items);
}
