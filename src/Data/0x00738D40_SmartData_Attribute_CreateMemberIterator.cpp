namespace GUI {
class AppearanceSliderGroup {};
}

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class MemberIteratorImpl {
public:
    MemberIteratorImpl(void* o) : owner(o) {}
    virtual ~MemberIteratorImpl() {}
    void* owner;
};

template <class T>
class PointerArrayMemberIteratorImpl : public MemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* o) : MemberIteratorImpl(o), index(0) {}
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x00738D40
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSliderGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSliderGroup*> > Impl;
    Impl* p = new Impl((char*)this + 0xc);
    if (p != 0) {
        return p;
    }
    return 0;
}
