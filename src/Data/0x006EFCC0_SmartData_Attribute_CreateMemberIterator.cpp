class CCObject {};

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* o) { owner = o; unk8 = 0; }
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* owner;
    int unk8;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    int pad0[3];
};
}

// FUNCTION: 0x006EFCC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCObject*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject*> >* p = new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCObject*> >((char*)this + 0xc);
    return p;
}
