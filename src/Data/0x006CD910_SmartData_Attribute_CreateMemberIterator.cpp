class SaveFileInfo {};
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
    PointerArrayMemberIteratorImpl(void* owner) : owner(owner), index(0) {}
    virtual ~PointerArrayMemberIteratorImpl() {}
    virtual void IncrementDword_0x8();
    void* owner;
    int index;
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
}

void* operator_new(unsigned int size);

// FUNCTION: 0x006CD910
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SaveFileInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    return new SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<SaveFileInfo*> >((char*)this + 0xc);
}
