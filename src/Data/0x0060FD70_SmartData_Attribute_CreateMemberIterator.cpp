namespace SmartData {
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* p) : ptr(p), unk8(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* ptr;
    int unk8;
};

class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookup {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    int pad0[3];
};
}

namespace ECBase {
template <class T> class ECDynArray {};
}

namespace GUI {
class HighlightInfo {};
}

// FUNCTION: 0x0060FD70
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl((unsigned char*)this + 0xc);
}
