namespace ECBase {
template <class T> class ECDynArray {};
}
namespace GUI {
namespace GUICommunityFeatures {
class tagFilterData {};
}
}
namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* c) : container(c), pos(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* container;
    int pos;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* where) { return where; }

// FUNCTION: 0x00624C40
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = operator_new(0xc);
    if (p != 0) {
        return new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> >((char*)this + 0xc);
    }
    return 0;
}
