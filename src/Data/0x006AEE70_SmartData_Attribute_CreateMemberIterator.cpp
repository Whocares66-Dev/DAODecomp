class CCreatureAttribute {};

namespace ECBase {
template <class T> class ECDynArray {};
}

void* __cdecl operator_new(unsigned int size);

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* p) : unk4(p), unk8(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* unk4;
    int unk8;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006AEE70
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<CCreatureAttribute*> >((char*)this + 0xc);
}
