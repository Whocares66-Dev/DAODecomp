void* operator_new(unsigned int size);
class Backpack;
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberIteratorImpl {
public:
    virtual ~MemberIteratorImpl() {}
};

template <class T>
class PointerArrayMemberIteratorImpl : public MemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* c) : container(c), unk08(0) {}
    void* container;
    int unk08;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* container0C;
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x0073FC10
template <>
void* SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* c = this->container0C;
    if (c != 0)
    {
        void* p = operator_new(0xc);
        if (p != 0)
        {
            return new (p) PointerArrayMemberIteratorImpl<Backpack>(c);
        }
    }
    return 0;
}
