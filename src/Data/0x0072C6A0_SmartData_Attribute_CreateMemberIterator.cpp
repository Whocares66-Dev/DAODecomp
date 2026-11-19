void* operator_new(unsigned int size);

namespace GUI {
class ChampionshipScoreboardEntry {};
}

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class C>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* c) : container(c), index(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* container;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    int pad0[3];
};
}

// FUNCTION: 0x0072C6A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*> > Impl;
    Impl* p = (Impl*)operator_new(12);
    if (p != 0) {
        p->Impl::PointerArrayMemberIteratorImpl((char*)this + 0xc);
        return p;
    }
    return 0;
}
