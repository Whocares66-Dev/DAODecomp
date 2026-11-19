#include <intrin.h>
void* operator_new(unsigned int size);

namespace ECBase {
template <class K, class V, class P>
class ECHashMap {
public:
    int pad[4];
};
template <class K>
class ECHashParams {};
}

namespace SmartData {
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class M>
class MapMemberIteratorImpl {
public:
    MapMemberIteratorImpl() {}
    virtual ~MapMemberIteratorImpl();
    void* map;
    void* cur;
    unsigned int value;
    bool valid;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x00407290
template <>
void* SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::Attribute<int, int, int, int>*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef MapMemberIteratorImpl<int> Iter;
    Iter* it = (Iter*)operator_new(0x14);
    if (it != 0)
    {
        it->MapMemberIteratorImpl<int>::MapMemberIteratorImpl();
        _ReadWriteBarrier();
        it->map = (char*)this + 0xc;
        it->cur = 0;
        it->value = 0;
        it->valid = false;
        _ReadWriteBarrier();
        char* m = *(char* volatile*)&it->map;
        if (*(int*)(m + 0xc) == 0)
        {
            it->valid = false;
            return it;
        }
        unsigned int first = **(unsigned int**)(m + 8);
        it->cur = m + 4;
        it->value = first;
        it->valid = true;
        return it;
    }
    return 0;
}
