#include <windows.h>

void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace ECBase {
class TlkString {};
template <class T>
class ECDynArray {};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class ArrayMemberIteratorImpl {
public:
    ArrayMemberIteratorImpl(void* owner) : pos(owner), index(0) {}
    virtual ~ArrayMemberIteratorImpl();
    void* pos;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    char pad0[0x0c];
};
}

// FUNCTION: 0x006F0D50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = operator_new(12);
    if (p != 0) {
        return new (p) ArrayMemberIteratorImpl<ECBase::ECDynArray<SmartData::Attribute<ECBase::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > > ((char*)this + 0x0c);
    }
    return 0;
}
