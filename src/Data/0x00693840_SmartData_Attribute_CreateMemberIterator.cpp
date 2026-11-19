class Tutorial;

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
    PointerArrayMemberIteratorImpl(void* t) : target(t), unk8(0) {}
    virtual ~PointerArrayMemberIteratorImpl();
    void* target;
    int unk8;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x00693840
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Tutorial*> >* p = new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Tutorial*> >((char*)this + 0xc);
    if (p != 0) {
        return p;
    }
    return 0;
}
