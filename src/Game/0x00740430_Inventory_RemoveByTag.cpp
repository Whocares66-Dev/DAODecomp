namespace std {
template<class T> struct vector {
    void* storage[4];
    void append(const vector& other);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
struct wstring {
    int pad[7];
    ~wstring();
};
}

class ItemMove {
public:
    bool success;
    char pad1[3];
    int pad4[6];
    void* item;
    std::vector<unsigned int> displaced;  // +0x20
    int pad30[4];
    std::wstring wtext;
    int pad5C;
    ~ItemMove();
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add();
    virtual ItemMove Remove(void* item, int count);
    virtual ItemMove RemoveByTag(void* tag, int count);
    int ownerId;  // +0x4
};

class Backpack : public ItemLocation {};
class PlotItems : public ItemLocation {};

namespace SmartData {
template<class T> class Attribute {
public:
    int raw[3];
    T value;
    __declspec(noinline) T* GetAddress() { return &value; }
    T operator->() { return *GetAddress(); }
};
}

class Inventory : public ItemLocation {
public:
    SmartData::Attribute<Backpack*> backpack;     // +0x8
    SmartData::Attribute<PlotItems*> plotItems;   // +0x18
    ItemMove RemoveByTag(void* tag, int count);
};

// FUNCTION: 0x00740430
ItemMove Inventory::RemoveByTag(void* tag, int count)
{
    ItemMove result = backpack->RemoveByTag(tag, count);
    if (!result.success || count == -1) {
        ItemMove more = plotItems->RemoveByTag(tag, count);
        result.displaced.append(more.displaced);
        result.success |= more.success;
    }
    return result;
}
