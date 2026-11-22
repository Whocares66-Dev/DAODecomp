#include "SmartData/PointerArrayMemberIteratorImpl.h"
#include <new>

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookup {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    int pad0[3];
};
}

inline void* operator new(size_t size, ECBase::ECDynArray<GUI::HighlightInfo*>* view) throw()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo*> > Iterator;
    Iterator* result = (Iterator*)::operator new(size);
    if (result) {
        result->view = view;
    }
    return result;
}

static __forceinline void* MakeIterator(void* view)
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo*> >* result = new ((ECBase::ECDynArray<GUI::HighlightInfo*>*)view) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::HighlightInfo*> >;
    if (result) result->index = 0;
    return result;
}

// FUNCTION: 0x0060FD70
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return MakeIterator((unsigned char*)this + 0xc);
}
