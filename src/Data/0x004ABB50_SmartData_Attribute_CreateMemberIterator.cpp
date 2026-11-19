// Candidate for 0x004ABB50 SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator. Check: python tools/daocheck.py <this file>

#include <new>

void* __cdecl operator_new(unsigned int size);

class PRCDownloadingContent {};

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
    PointerArrayMemberIteratorImpl(void* p) : pos(p), index(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* pos;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    char pad0[0xc];
};
}

// FUNCTION: 0x004ABB50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCDownloadingContent*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<PRCDownloadingContent*> > Impl;
    Impl* p = (Impl*)operator_new(0xc);
    if (p != 0) {
        return new (p) Impl((char*)this + 0xc);
    }
    return 0;
}
