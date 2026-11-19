class Equipment;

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
    PointerArrayMemberIteratorImpl(T* owner) : owner_(owner), index_(0) {}
    T* owner_;
    int index_;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04;
    int unk08;
    T value0C;
    void* CreateMemberIterator();
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x006A4AE0
template <>
void* SmartData::Attribute<Equipment*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    Equipment* v = this->value0C;
    if (v != 0)
    {
        void* p = operator_new(0xc);
        if (p != 0)
        {
            PointerArrayMemberIteratorImpl<Equipment>* it = (PointerArrayMemberIteratorImpl<Equipment>*)p;
            it->PointerArrayMemberIteratorImpl<Equipment>::PointerArrayMemberIteratorImpl(v);
            return it;
        }
    }
    return 0;
}
