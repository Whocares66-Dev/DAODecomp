#include <intrin.h>
#include "SmartData/MapMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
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
    typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > Map;
    typedef MapMemberIteratorImpl<Map> Iter;
    Iter* it = (Iter*)operator_new(0x14);
    if (it != 0)
    {
        it->MapMemberIteratorImpl<Map>::MapMemberIteratorImpl();
        _ReadWriteBarrier();
        it->map = (Map*)((char*)this + 0xc);
        it->it.owner = 0;
        it->it.node = 0;
        it->valid = false;
        _ReadWriteBarrier();
        char* m = *(char* volatile*)&it->map;
        if (*(int*)(m + 0xc) == 0)
        {
            it->valid = false;
            return it;
        }
        MapMemberNode* first = **(MapMemberNode***)(m + 8);
        it->it.owner = (MapMemberTable*)(m + 4);
        it->it.node = first;
        it->valid = true;
        return it;
    }
    return 0;
}

