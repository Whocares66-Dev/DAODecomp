namespace ECBase {
template <class T> class ECDynArray {};
}

class ModuleInfo;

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

inline void* operator new(unsigned int, void* where) { return where; }

// FUNCTION: 0x005D84C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ModuleInfo*> > Impl;
    Impl* p = (Impl*)operator new(12);
    if (p != 0) {
        new (p) Impl((char*)this + 0xc);
        return p;
    }
    return 0;
}
