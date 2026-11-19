namespace std {
class wstring {
public:
    int pad[7];
};
}

namespace GUI {
class GeneralScoreboardEntry {};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    int pad[4];
};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class C>
class PointerArrayMemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(void* owner) : m_owner(owner), m_index(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* m_owner;
    int m_index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x0072D330
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*> >((char*)this + 0xc);
}
