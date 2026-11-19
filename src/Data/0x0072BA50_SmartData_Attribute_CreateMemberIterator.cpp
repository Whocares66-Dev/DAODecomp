void* __cdecl operator_new(unsigned int size);

namespace GUI {
class TournamentScoreboardEntry {};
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
    __forceinline static void* operator new(unsigned int, void* p) { return p; }
    PointerArrayMemberIteratorImpl() : index(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* owner;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x0072BA50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*> > Impl;
    Impl* it = (Impl*)operator_new(12);
    if (it != 0) {
        it->owner = (char*)this + 0xc;
        new (it) Impl();
        return it;
    }
    return 0;
}
