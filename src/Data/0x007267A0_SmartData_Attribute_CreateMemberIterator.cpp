#include <stddef.h>

void* operator_new(unsigned int size);

namespace GUI {
class Ingredient {};
}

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
    PointerArrayMemberIteratorImpl(void* owner) : unk04(owner), unk08(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    void* unk04;
    int unk08;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x007267A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::Ingredient*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::Ingredient*> >((char*)this + 0xc);
}
