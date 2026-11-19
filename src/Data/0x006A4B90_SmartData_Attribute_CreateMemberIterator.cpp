class Inventory;

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(T* owner) : unk04(owner), unk08(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    T* unk04;
    int unk08;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04;
    int unk08;
    Inventory* value0C;
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006A4B90
template <>
void* SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    Inventory* owner = value0C;
    if (owner != 0)
    {
        return new SmartData::PointerArrayMemberIteratorImpl<Inventory>(owner);
    }
    return 0;
}
