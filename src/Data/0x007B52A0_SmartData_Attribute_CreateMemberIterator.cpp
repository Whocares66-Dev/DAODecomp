namespace GUI {
namespace GUIPaperdoll {
class CharData {};
}
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    T* first;
    T* last;
};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* owner) : owner_(owner), index_(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* owner_;
    int index_;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x007B52A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* m = operator_new(0xc);
    if (m != 0) {
        return new (m) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*> >((char*)this + 0xc);
    }
    return 0;
}
